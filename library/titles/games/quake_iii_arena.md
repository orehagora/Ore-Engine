# Breakdown: Quake III Arena (1999, deathmatch and capture-the-flag against bots; the base game, not the Team Arena add-on)

Facts came from the game's own released source code on GitHub (weapon damage, missile speeds and blasts, item quantities, movement constants, health decay, powerup effects, drowning, weapon and gametype order) and from Wikipedia (modes, bot tiers, weapon list). Fandom, GameFAQs and similar refuse automated reads, so facts only found there (refire times, respawn times, map count, jump height) are marked "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`. Units: the game's units (1 unit about 2.5 cm; memory); our block is 1 m, so a 56-unit-tall player hull becomes about 1.8 m and 320 units a second becomes about 8 m/s (memory).

## 1. Core idea

A fast arena shooter with no story: you and a crowd of opponents spawn in sealed arenas, grab weapons, armour and health from fixed spots on timers, and shoot each other until a frag or time limit. The feel is speed and precision: high ground speed, strafing, jumping, rocket-jumping, weapons that favour aim (a pinpoint rail shot, a short-range lightning beam, splash rockets). Single-player is a ladder of tiers against bots of rising skill (verified); multiplayer is free-for-all, one-on-one, team play and capture-the-flag (verified). What cannot be removed: the item loop on timers, nine weapons with distinct ranges, instant respawn, armour and health that decay above 100, powerups with timers, and AI opponents that move, aim and pick up items like players.

## 2. Mechanics

Numbers from the released source unless marked.

**Camera and view**
1. **First person**: weapon at lower middle; view height 26 units above the hull centre, 12 when crouched (verified); third-person view is an option (memory).
2. **HUD**: health, armour, ammo, weapon bar, frag score, powerup timers, a scoreboard on a key (memory).

**Movement**
3. **Hull**: 30 wide, 56 tall (verified); crouch top drops to 16 (verified).
4. **Run speed**: default 320 units/s (memory); crouch is 25% of wishspeed (verified), swim 50% (verified).
5. **Ground control**: acceleration 10, friction 6, stop speed 100 (verified).
6. **Air control**: air acceleration 1 (verified); strafe-jumping adds speed by holding strafe and turning (verified as a technique name).
7. **Gravity**: 800 units/s2 (verified); jump velocity 270 (memory).
8. **Fall damage**: medium fall 5, far fall 10 (verified); landing too fast also blocks a jump for 250 ms (verified).
9. **Water**: swimming; air lasts 12 s, then 2 damage rising 2 a second to 15, ignoring armour (verified); lava does 30 a tick per depth, slime 10 (verified); a battle suit stops both.
10. **Jump pads and teleporters**: map pads fling you or move you; a teleporter kills anything at the exit (memory).
11. **Rocket jump**: your own splash pushes you and hurts you (verified as a technique name).
12. **Grappling hook**: exists in the code as an item (verified) and was used in team games with a server rule (memory).

**Weapons** (damage per shot unless noted)
13. **Gauntlet**: 50 damage, reach 32 units, no ammo (verified); 400 ms between hits (memory).
14. **Machine gun**: 7 a bullet (5 in team games), spread 200, pickup 40 bullets, start with 100 (memory) (verified 7, 5, 200, 40).
15. **Shotgun**: 11 pellets of 10, spread 700 (verified); refire 1 s (memory).
16. **Grenade launcher**: grenades bounce, 100 direct and 100 splash, blast radius 150, speed 700, explode after 2.5 s (verified).
17. **Rocket launcher**: 100 direct and 100 splash, blast radius 120, speed 900 (verified); refire 0.8 s (memory).
18. **Lightning gun**: 8 per tick, range 768 (verified); 20 ticks a second (memory).
19. **Railgun**: 100, hits up to 4 targets in a line (verified); refire 1.5 s (memory).
20. **Plasma gun**: 20 direct, 15 splash radius 20, speed 2000 (verified); refire 0.1 s (memory).
21. **BFG**: 100 direct and 100 splash radius 120, speed 2000 (verified); 0.2 s refire (memory).
22. **Weapon order and switching**: gauntlet, machine gun, shotgun, grenade, rocket, lightning, rail, plasma, BFG (verified); number keys and wheel.

**Items**
23. **Ammo boxes**: shells 10, bullets 50, grenades 5, cells 30, lightning 60, rockets 5, slugs 10, BFG 15 (verified quantities). Weapon pickups give: shotgun 10, machine gun 40, grenade 10, rocket 10, lightning 100, rail 10, plasma 50, BFG 20 (verified).
24. **Armour**: shard +5, combat +50, body +100 (verified); armour absorbs two thirds of damage (0.66, verified).
25. **Health**: +5, +25, +50, mega +100 (verified); the small ones and mega can push health up to twice the max (verified); above max, health and armour drop 1 a second (verified).
26. **Powerups (30 s each)**: quad damage (damage multiplier, normally x4, memory), battle suit (half damage, no splash, no hazard; memory), haste (speed x1.3, verified), invisibility, regeneration (+15 a second below max, +5 above to 2x; verified); flight 60 s (verified quantity); personal teleporter and medkit as holdables (verified).
27. **Respawn times**: weapons about 5 s, ammo 40 s, health 35 s, armour 25 s, powerups 120 s (memory).

**Deathmatch rules**
28. **Gametypes**: free-for-all, tournament (one-on-one), team deathmatch, capture the flag (verified); single-player is a gametype that is a tier ladder (verified).
29. **Win**: frag limit (default 20, memory), time limit (default 20 min, memory), or capture limit for CTF.
30. **Kill rules**: death below -40 health bursts the body into gibs (verified); instant respawn on button, forced after a delay (verified as a variable).
31. **Capture the flag**: grab the enemy flag, carry it to your own base while your flag is home; dropped flags return after a timeout (memory).
32. **Bots**: five skill levels (verified) from easy to nightmare (names memory); characters have personalities, chat lines, weapon preferences and tier assignments, tier 0 to 7 (verified); the bot code was adapted from earlier bots (verified, Wikipedia).
33. **Mod and map tools**: console, demos, a map editor (memory); out of scope here.

Out of scope: the Team Arena gametypes and weapons (nailgun, chaingun, proximity launcher), network code, mods.

## 3. Themes and features

- **Tone**: gothic and techno arena, glowing trim, stone halls, metal bridges, lava and void drops; no story; announcer voice calls frags and powerups (memory).
- **Modes**: free-for-all, one-on-one, team and capture-the-flag; a single-player tier ladder (verified).
- **Look**: bright coloured models and heavy texture work; our version uses the PS1 look.
- **Sound**: loud, punchy weapon sounds and a taunting announcer; our version uses our sound ids.

## 4. Level layout and count

- **Style**: self-contained arenas with several floors, loops and a clear item layout: a heavy weapon and body armour in a risky spot, a mega health on a ledge, a powerup in a sealed room (memory). Players move constantly; no dead ends.
- **Size classes**: small duel maps and larger maps for up to 16 players (verified: "up to 16 players, duel maps for two").
- **Count**: the base game ships about 25-30 maps (memory); the single-player ladder uses about 8 tiers (verified 0-7 tiers) with 3-4 maps each (memory).
- **Flow**: every arena is a loop; vertical routes by stairs, jump pads and teleporters; items placed to pull players across the map.
- **Capture the flag maps**: two mirrored bases linked by mid-field routes (verified: symmetrical).
- **Run length**: a match is 10-20 minutes.
- Not recorded: any specific map's layout, item positions or name.

## 5. Everything with AI

In this game every opponent and every teammate is another player, so they are all bots. Bot tiers (verified: 8 tiers, 5 skill levels) set accuracy, reaction and how many items the bot tracks. Our replacements are different bodies. Because the roster is large (about 35 bot characters, memory), it is grouped by behaviour pattern.

Health class: players have 100 health and 100 armour cap (memory), die in about 2 rail shots through armour.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Skill level easy | Slow reaction (about 1 s), poor aim, runs the shortest route to items, rarely strafes, does not dodge splash (memory) | **Rust trooper** [`robot_guard`] |
| B2 | Skill level medium | Strafes while shooting, uses mid weapons, picks items nearby, retreats at low health (memory) | **Brass trooper** [`haunted_armour`] |
| B3 | Skill level hard | Good aim, tracks item timers, leads shots with projectiles, rocket-jumps for height (memory) | **Plate trooper** [`knight_enemy`] |
| B4 | Skill level nightmare | Near-perfect aim and reaction under 0.2 s, dodges projectiles, chains jumps (memory) | **Grid trooper** [`mech_walker`] |
| B5 | Offence role (team) | Heads for the enemy base or the flag carrier; takes the shortest risky path | **Raider** [`orc_brute`] |
| B6 | Defence role (team) | Stays near own base or flag; attacks only intruders | **Warden** [`stone_golem`] |
| B7 | Roamer role (team) | Collects items across the map and picks fights | **Prowler** [`goblin`] |
| B8 | Flag carrier | Takes the safest route home; asks for escort; drops flag if killed | **Carrier** [`imp`] |
| B9 | Flag escort | Follows carrier, shoots threats | **Shieldbearer** [`giant_beetle`] |
| B10 | Flag chaser | Hunts the enemy carrier; uses fast weapon | **Hound bot** [`shadow_hound`] |
| B11 | Rail specialist | Prefers the railgun, keeps distance, snaps shots | **Sniper bot** [`skeleton_warrior`] |
| B12 | Rocket specialist | Fires at the feet, uses splash, jumps | **Cannoneer** [`yeti`] |
| B13 | Lightning/close-range specialist | Rushes and holds the beam | **Sparker** [`fire_sprite`] |
| B14 | Plasma/BFG specialist | Suppressing fire, walls of plasma | **Pulse drone** [`security_drone`] |
| B15 | Shotgun/gauntlet rusher | Charges at melee range | **Smasher** [`armoured_ogre`] |
| B16 | Item controller | Remembers respawn timers and arrives early to armour, mega health and powerups (verified as the idea; numbers memory) | **Hoarder** (new model): pack-mule robot with panniers |
| B17 | Powerup holder (quad, haste, regen) | Uses the powerup aggressively for its 30 s then retreats | any of above |
| B18 | Wounded bot | Below about 30 health looks for health and armour and avoids fights (memory) | any |
| B19 | Team chatter bot | Calls out items and plans in chat; has per-character lines (verified: scripted chat) | text lines |
| B20 | Strafe-jumping movers | High-speed arc movement between items (memory) | movement style, any |
| B21 | Teleport and jump-pad users | Knows pad targets and uses them to cross the map (memory) | any |
| B22 | Drowning and hazard avoidance | Avoids lava and slime; leaves water for air (memory) | any |
| B23 | Quick death-response (respawn) | On respawn takes the start weapon and goes for the nearest weapon | any |
| B24 | Tournament duellist | Watches item timers, denies the enemy items (memory) | **Duellist** [`knight_enemy`] retinted |

Do not make any bot resemble the original characters or their names.

## 6. Goals and achievements

- **Goals**: more frags than anyone at the limit, or more captures for your team; climb the tier ladder in single-player; (verified for the modes).
- **Win**: highest score at the end. **Lose**: lower score; in tournament being behind at time out.

Achievement kinds (our words): 1. Win a free-for-all. 2. Win a duel. 3. Win a team match. 4. Capture a flag. 5. Capture five flags in one match. 6. Return your flag. 7. Kill with a pinpoint beam shot. 8. Kill with a rocket that never touched the target (splash). 9. Rocket-jump onto a high ledge. 10. Take armour and mega health in one pass. 11. Win with only the starting weapons. 12. Win without dying. 13. Kill a bot holding a powerup. 14. Kill from above in mid-air. 15. Finish the ladder on an easy level. 16. Finish the ladder on the hardest level. 17. Get ten kills in 30 seconds. 18. Kill the last enemy as time runs out.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Quake III Arena" and "Arena" | Working title "Pit Rush" (record title) |
| Each map and its name; the single-player ladder and its map order | New arenas from building blocks (halls, bridge, pit, ledge, teleport) |
| The bot characters, names, models, voices, chat lines | Our 24 behaviour types above, new names and chat lines |
| Weapon names and looks (gauntlet, railgun, BFG...) | Generic function names: melee, auto gun, scatter gun, bounce launcher, rocket, beam, slug, plasma, big gun |
| The announcer and its voice lines | New voice or text banner |
| Music | New |
| Powerup, armour and item looks and names (quad etc.) | New icons: "damage crystal", "speed boots" |

Not-allowed list for a builder: no original map, layout, item placement or name; no bot character or voice; no original weapon name or model; no announcer lines; no original music; no real brand.

## 8. Match against what we already have

Base: the block sandbox (first person, creature AI, bow, health bars). A walking sim has no combat. Everything is shooting at AI players, which do not exist; the closest creatures are hostile mobs.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 First person | sandbox first person, hand item | 85 | Held weapon model only |
| 2 HUD | hearts, hunger, hotbar, crosshair, boss bar | 40 | New HUD: health, armour, ammo, score |
| 3 Hull and crouch | 0.6 x 1.8 m box, no crouch | 55 | Crouch to 1.1 m |
| 4 Run speed | 4.3 m/s | 35 | Raise speed to about 8 m/s; tune accel |
| 5 Ground friction and accel | accel 40 | 50 | Match values |
| 6 Air control and strafe-jump | none | 10 | Air acceleration and speed cap rule |
| 7 Gravity and jump | gravity 26, jump 1.25 m | 70 | Data tune |
| 8 Fall damage | after 3.5 m, floor(drop - 2.5) | 55 | Replace with speed-based rule |
| 9 Water, drowning and hazards | flowing water, no breath; lava 3 per 0.6 s | 35 | Add an air timer and hazard tick data |
| 10 Jump pads, teleporters | none | 0 | New blocks; teleport code exists for one creature |
| 11 Rocket jump | none | 0 | Push on self from a blast |
| 12 Grappling hook | none | 0 | New |
| 13 Melee weapon | melee 0.45 s, item `dmg` | 70 | Data: 50 damage, 0.4 s |
| 14 Machine gun hitscan | none (bow only) | 15 | Hitscan ray from camera |
| 15 Scatter gun | none | 15 | Many rays with spread |
| 16 Bounce launcher | bow arrows (gravity, no bounce) | 20 | Add a bounce and fuse |
| 17 Rocket | bolts with gravity; burst arrow | 40 | Straight missile with blast |
| 18 Beam weapon | none | 10 | Per-tick ray |
| 19 Pinpoint rail | none | 15 | Ray piercing 4 targets |
| 20 Plasma | creature bolts | 35 | Fast low-damage projectile |
| 21 Big gun | none | 15 | Projectile with blast |
| 22 Weapon switch | hotbar | 65 | Weapon bar and keys |
| 23 Ammo pools | arrows 1 per shot | 25 | Typed ammo pools with caps |
| 24 Armour | one suit slot, 4% per point | 50 | Percentage absorbing armour value (0.66) |
| 25 Health and decay over max | health 20 hearts, no over-max | 30 | Number bar, 100 scale, 1 per second decay |
| 26 Powerups (timed) | none | 10 | Timed status effects |
| 27 Item respawn timers | none (blocks do not respawn) | 5 | Pickup entities with timers |
| 28 Gametypes | none | 0 | Match rules module |
| 29 Frag and time limits | none | 5 | Counter and end screen |
| 30 Gibs and instant respawn | death bundle, wake at bed | 20 | Respawn at a spawn point |
| 31 Capture the flag | none | 0 | Flag items, base, return rule |
| 32 Bot skill ladder | none | 0 | Single-player ladder |
| 33 Scoreboard | none | 0 | Overlay screen |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| B1-B4 Skill levels | hostile creature: walks at player, no aim | 10 | New bot AI with aim, reaction and dodge |
| B5-B10 Team roles and flag play | none | 0 | Role goals on top of bot AI |
| B11-B15 Weapon specialists | none | 5 | Weapon preference table |
| B16-B17 Item control and powerups | none | 0 | Item timers memory |
| B18 Wounded retreat | passive flee when hit | 35 | Health threshold goal |
| B19 Chat | streamer events | 20 | Per-bot text lines |
| B20 Strafe-jump movement | none | 5 | Movement style |
| B21 Pad and teleporter use | none | 0 | Needs pads |
| B22 Hazard avoidance | cliff check, no lava avoidance | 30 | Hazard avoid |
| B23-B24 Duellist and respawn goals | none | 5 | Goal planning |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Arena maps | block editor, hand-built | 35 | Many hand-built arenas |
| F2 Item layout on timers | none | 5 | Spawner placement |
| F3 Several floors and jump routes | voxel, 48 high | 55 | Build only |
| F4 CTF symmetric maps | none | 10 | Two-base template |
| F5 PS1 look | PS1 renderer | 90 | Done |
| F6 Weapon and hit sounds | shoot, hit, explosion | 60 | More variety |
| F7 Announcer | none | 0 | Voice or text banner |
| F8 Achievements | per-game list | 85 | Data |
| F9 Single-player ladder | `next` chain, no use | 25 | Records chain |
| F10 Auto-player play | bot fights creatures | 20 | New deathmatch bot goal |
| F11 Pause and options | pause menu | 85 | Add game options |
| F12 Splitting a match into rounds and restart | menu new game | 15 | Match restart |

Counts: 33 + 8 (AI groups) + 12 = 53 rows; at 80 or more: M1, F5, F8, F11 = 4 of 53 (8%).

## 9. To build (everything under 80)

**Code**
1. **Deathmatch core** (M27-M33, F2, F4, F9, F12): match rules, spawn points, pickups on timers, scoreboard, frag and time limits, flag logic, ladder.
2. **Shooting weapons** (M14-M21, M23): hitscan and projectile weapons, typed ammo pools, blasts with self-push, splash.
3. **Bot player AI** (B1-B24, F10): aim and reaction by skill, item timer memory, roles, flag play, dodge, route graph over arena.
4. **Fast movement** (M4-M7, M10-M12, M3): speed, air control, pads, teleporters, rocket jump, grapple.
5. **Armour, powerups, health scale** (M24-M26).
6. **HUD** (M2, M33) and **announcer** (F7).

**Model / art**
1. Bot bodies: [`robot_guard`, `knight_enemy`, `mech_walker` and the rest] need clips for strafe, jump, shoot; a pack-mule robot for B16.
2. Weapon models and pickups (nine) and armour, health, powerup icons.
3. picture wanted: one arena with item positions marked, to tune pickup spacing.

## 10. Not verified

- **Looked up**: the game's released source code on GitHub (weapon damage, ammo, missile speeds and radii, item quantities, movement constants, health and armour decay, regen, haste, drowning, fall damage, weapon and gametype order), Wikipedia (modes, bot tiers, movement tricks).
- **Still from memory**: refire times, respawn times, run speed 320, jump velocity 270, frag and time limit defaults, bot skill level names, player start loadout, powerup effects (quad x4, battle suit half damage), map and bot counts, flag return time, unit-to-metre scale.
- **Powerup quantities** (30 s, flight 60) are inferred from item quantities in the source; not confirmed as durations.
- **Edition**: base game only; Team Arena weapons and gametypes were left out.
- **Our project**: scores read from WHAT_WE_HAVE only.
- **For the owner**: the weapon set is archetypal but the names and looks change; "everything is shot by a pinpoint beam" has no single owner-sensitive part.
