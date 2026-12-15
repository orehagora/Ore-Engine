# Breakdown: Starsiege: Tribes (1998, team multiplayer; here every other player is AI)

Facts came from Wikipedia, the Tribes Depot wiki (game, base-mod and weapons pages), the game's own manual text on Internet Archive, and search summaries of the Tribes strategy guides; our own side comes from `library/titles/WHAT_WE_HAVE.md`.
Only the 1998 game with its stock rules is covered. The sequels (Tribes 2 and later) have a cloak pack, a missile launcher, more vehicles and a different sprint and ski rule; none of those is counted here. Unconfirmed numbers carry "(memory)" and are listed in section 10.

## 1. Core idea

Fast team combat across huge open hills, with a rocket pack on every back. Two teams each hold a base with generators,
turrets and stations. You pick one of three suits (light, medium, heavy), spend team energy at an inventory station for
a loadout, and then fight for an objective, most often carrying the other team's flag home. Jetting up a slope and
sliding down it keeps your speed, so good players cross a map in seconds. One shared energy pool pays for jetting,
the blaster, the laser and the shield, so every burst of movement costs firepower. A real team needs roles: a runner,
defenders, repairers, snipers and pilots. Without jets, sliding down slopes and the energy pool the game stops being this game.

## 2. Mechanics

### Camera and view
- **First person**: the default view; a key toggles third person (manual). (memory: field of view)
- **Zoom**: a key cycles four zoom levels, 2x, 5x, 10x, 20x (manual).
- **Commander view (top down)**: a top-down map view for ordering a team and placing items (manual).
- **Target beacon view (new mechanic)**: marked targets show on screen for the team (manual: up to 3 beacons carried).
- **Objectives and inventory screens**: `O` lists objectives, `I` opens the inventory (manual).

### Movement
- **Run and jump (jumping)**: ordinary ground speed; crouch is a key (manual). (memory: speeds per suit)
- **Jetpack**: hold the jet button to climb until the suit's energy is spent; energy recharges when not jetting. Short zig-zag hops make you harder to hit; an upward thrust dodges close enemies (Wikipedia).
- **Skiing**: slopes are slippery; timing jumps and jets as you descend keeps and builds speed. It comes from the physics, not a menu option (Wikipedia). (memory: friction values)
- **Light, medium, heavy movement difference (new mechanic)**: light is fastest with the best jump range; heavy is slowest and jets lift only a few metres (manual).
- **Falling damage (new mechanic)**: a hard landing hurts. (memory)
- **Vehicle flying**: vertical take-off craft are flown with the same controls plus altitude (manual).

### Combat
- **Weapon slots (weapon switching)**: light carries up to 3 weapons, medium and heavy up to 4 (manual).
- **Blaster (shooting)**: weak pistol with unlimited ammo, drawn from the energy cell (manual, Tribes Depot).
- **Plasma gun (projectiles)**: slow burst with splash; one-shot kill potential at close and medium range (manual, Tribes Depot).
- **Chaingun (shooting)**: fast flechettes, spread widens as it fires, brief spin-up; strong up close, weak far (manual, Tribes Depot).
- **Disc launcher (rockets)**: long-range straight-line disc, explodes on impact, the signature weapon (manual, Tribes Depot).
- **Grenade launcher**: lobbed round that bounces and explodes after a short delay with a wide blast (manual, Tribes Depot).
- **Laser rifle (scope)**: hitscan sniper weapon; damage scales with stored energy; only light armour; energy drain; extra damage to the head (manual, Tribes Depot).
- **ELF gun (new mechanic)**: short range; drains enemy energy and base shields; little damage (manual).
- **Heavy mortar (grenade launcher)**: biggest blast, very long range, long reload, heavy armour only, bad indoors (manual, Tribes Depot).
- **Targeting laser (new mechanic)**: marks a target so team weapons and turrets can use it (manual).
- **Hand grenades (throwing)**: 5 for light, 6 for medium, 8 for heavy (manual); up to 3 mines (manual).
- **Splash and push (knockback)**: explosions push players; a disc or grenade at your feet can launch you (memory: the numbers).
- **Armour as health**: damage lowers the suit's armour value; heavier suits have more armour, energy and ammo (manual, Wikipedia). (memory: exact values)
- **Shield pack (energy shield)**: a barrier that absorbs damage as long as energy lasts (manual).
- **Death and respawn (new mechanic)**: a dead player respawns at a base station after a short wait. (memory: wait time)

### Items, packs and economy
- **Armour purchase**: you pay team energy at an inventory station; medium and heavy cost more (manual).
- **Pack, permanent kind (new mechanic)**: ammo, energy, shield, jammer and repair (manual). The repair pack mends from 3 m.
- **Pack, deployable kind (new mechanic)**: remote pulse sensor, remote motion sensor, remote jammer (20 m radius), remote turret (medium and heavy only), camera, remote inventory and ammo stations (medium and heavy only) (manual).
- **Repair patch and repair kit (healing items)**: one-use patch, one carried kit (manual).
- **Team energy (new mechanic)**: the team's shared pool that stations spend on gear (manual); generators feed it.
- **Weapon and ammo stations**: reload and swap gear (manual).
- **Vehicle station (enter vehicle)**: buys a craft for the team (manual).

### Base and world rules
- **Generators (new mechanic)**: two kinds; destroyed generators switch off turrets, stations and doors (manual, Wikipedia).
- **Turrets (base defence)**: five kinds (manual): fusion-bolt, ELF, an indoor motion-sensing kind, a homing-missile kind and a mortar kind used only by hand.
- **Sensors (radar)**: pulse sensors (two ranges, line of sight, jammable) and motion sensors (cannot be jammed) (manual).
- **Jammers (jammer)**: hide nearby players from pulse sensors (manual).
- **Command station (squad command)**: lets a player take over remote turrets (manual).
- **Vehicles (planes)**: a one-person scout flyer with rockets, a light carrier (pilot plus 2), a heavy carrier (pilot plus 4); stealable (manual). Only light armour can pilot (manual).
- **Flag rules (objective modes)**: each team has one flag; a flag must be home to score; a dropped flag can be grabbed or returned by a teammate at once or returns by itself after a time (Tribes Depot). (memory: the return time)
- **Day-length, weather, terrain**: huge outdoor terrains extending kilometres, with hills, valleys, craters, bases (Tribes Depot). (memory: any weather)

### Game types and servers
- **Capture the Flag (objective modes)**: most captures wins; up to eight teams (Wikipedia); the most played type, about 75% of servers (Wikipedia).
- **Capture and Hold (hold the zones)**: hold locations for points over time (manual).
- **Defend and Destroy (base defence)**: guard your own base and destroy the other team's goal items (manual).
- **Find and Retrieve (objective modes)**: gather scattered flags; the team with most when time runs out wins unless one team captures all (manual).
- **Deathmatch (pvp arena)**: single or team; in team mode +1 per enemy kill, -1 per team kill (manual).
- **Training (tutorial)**: single-player lessons (manual).
- **Player counts (bot opponents)**: 32 and more per server, 128 at most; ladder matches use teams of 10 (Tribes Depot).
- **Map count (level select)**: 40 stock levels, mostly outdoor (Wikipedia).
- **Voting (voting round)**: kick, map change and admin votes need a majority (manual).

### Team play and UI
- **Voice taunts and chat (emotes)**: team and global text, canned voice lines (manual).
- **Commands (ping markers)**: acknowledge, confirm and decline order keys (manual).
- **HUD (health bar)**: armour bar, energy bar, weapon list, flag status, compass and a team score (memory).
- **Score board**: kills, captures, per player (memory).

## 3. Themes and features

- A far-future war between warrior tribes on hostile worlds; our replacement is a "frontier guild war", not named.
- Wide empty hillsides with scattered bases, no towns.
- A cold, tactical tone with canned voice commands.
- Heroic scale: flying, sliding, long shots, bombardments.
- Teams of 3 to 10 per side in play; here AI fills each team.
- Modding culture: stock rules are scripts. (not copied)
- Armour as a role choice: scout, soldier, heavy.
- Base as gameplay: power, turrets and repair matter.

## 4. Level layout and count

- **Count**: 40 stock levels (Wikipedia).
- **Size**: outdoor maps stretch several kilometres (Tribes Depot), with a practice map about 2 km tall (Tribes Depot).
- **Style**: open terrain with hills and valleys; each team has a base built into or on a hill, with a flag room, a generator room, turrets on the roof and ground, an inventory station and a vehicle pad; neutral objectives (flags, hold points) for some types; the flag stands inside the base.
- **Connection**: each level is a separate server map; no campaign chain apart from the training lessons.
- **Pacing**: matches are timed rounds. (memory: usual length)
- **Gates**: no progression; modes choose the map; skill grows by play.
**Units in play order** (the original's own units; sources in section 10). Five training lessons first, then the stock maps by mode:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Training lesson 1: open hills and ridges, first base nearby (memory for the land) | one outdoor map, km wide (memory) | about 5-10 minutes (memory) | run, jet, ski down slopes, look and the HUD |
| 2 | Training lessons 2-4 (memory for their topics) | the same kind of hills | 5-10 minutes each (memory) | weapons and packs, inventory stations, base parts: generator, turrets, sensors |
| 3 | Training lesson 5: a capture-the-flag lesson | two bases on hills | about 10 minutes (memory) | grab, carry and score a flag |
| 4 | Stock capture-the-flag maps | 2 bases on hills, km apart | 20-30 minutes a match (memory: server time limit) | full teams of AI, vehicles, base raids |
| 5 | Stock maps of the other modes (hold points, defend and destroy, find and retrieve, deathmatch) | 40 stock maps in all (Wikipedia) | 20-30 minutes a match (memory) | the other win rules |

**Unit 1 for our build**: training lesson 1: one map of open hills and ridges with a single base, about 10 minutes, teaching jet, ski and the HUD.

- **Rules to follow when we generate**: two bases at far ends, a line of sight between them, hills between to ski over, a valley for a fast route, one or two vantage hills for snipers.

## 5. Everything with AI

All other players are bots. Each one has a suit class, a role, and a way to use the energy pool. The enemies are not
monsters, they are teams of players; the replacement is the same behaviour in a different look.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Flag runner / capper (light armour, takes the enemy flag home) | Takes the shortest line to the enemy flag, jets and skis across slopes; grabs it; flees home using hills for speed; cannot use packs while holding it (memory); dies in 3-5 hits; uses terrain to break line of sight. | **Dasher** [`h_boarder`]: helmeted skater in orange. |
| B2 | Base defender (heavy or medium) | Stays within about 30 m of own flag; fires at anything entering the base; chases a flag thief; repairs generator when hit. | **Bulwark** [`h_marine`]: sealed-helmet heavy trooper in steel grey. |
| B3 | Sniper (light with laser) | Finds a hill with a view of the enemy flag or base, lies still, shoots with the laser at 100+ m, keeps energy high; repositions when hit. | **Peeper** [`h_hunter`]: lean hooded scout in sand colour. |
| B4 | Mortar gunner (heavy) | Sets up on own hill, fires at targets marked by a laser or at enemy generators; very slow movement; needs cover. | **Thumper** [`h_builder`] retinted: broad gunner in rust. |
| B5 | Disc-and-chain skirmisher (medium) | Midfield fighter: jets and skis to engage, jumps while firing; retreats to a station when armour is low; grabs health and ammo. | **Bramble** [`h_soldier`]: helmeted trooper in green. |
| B6 | Base raider (medium or heavy, attacks generators) | Slips into the enemy base, shoots generators to kill turrets and stations, lays mines; flees or dies. | **Cracker** [`h_fighter`]: broad fighter in black. |
| B7 | Repair and support (medium with repair pack) | Stays near the base, repairs turrets, generators and teammates in 3 m reach; refills at stations. | **Mender** [`h_healer`]: deep-hooded healer in white. |
| B8 | Scout pilot | Takes the scout flyer, flies low, fires rockets at ground targets, dodges turrets, lands near a flag. | **Wasp-bot** (pilot `s_astro`) with craft [`tiny_ufo`]. |
| B9 | Transport pilot and gunner passengers | The carrier flies two to four teammates to the enemy base; passengers shoot from inside. | Pilot `s_worker`, craft [`security_drone`] enlarged; passengers any bots. |
| B10 | Flag returner | Chases a dropped flag to return it at once or guards it. | Any B2 or B5 bot in a returner state. |
| B11 | Hold-point guard (Capture and Hold) | Stands on a hold point and fires at arrivals; calls help. | **Standard-bearer** [`s_knight`]: plate-armoured guard. |
| B12 | Deathmatch roamer | Hunts the nearest target; no team; fights at any range. | **Wanderer** [`s_punk`]. |
| B13 | Beacon and sensor placer | Drops sensors or remote turrets at a chosen point and returns. | **Setter** [`s_worker`]. |
| B14 | Human-ordered follower | Follows a leader's command: attack, defend, escort, repair; acknowledges and declines (manual). | Any bot with an orders list. |
| T1 | Fusion-bolt turret | Fixed; sees to a range, tracks and shoots while powered; stops when its generator dies. | [`turret`]. |
| T2 | ELF turret | Fixed; drains energy of those in range; little damage. | [`turret`] retinted blue. |
| T3 | Indoor motion turret | Inside buildings; senses motion; cannot be jammed (manual). | [`security_drone`] fixed to a ceiling. |
| T4 | Homing-missile turret | Fires missiles that track targets; long reload. | [`hover_mine`] on a pole, retinted. |
| T5 | Mortar turret | Only fires by hand-control from a station. | [`cannon`] prop (no AI). |
| T6 | Generator and sensors | Not enemies: power the base and spot players; die to damage. | [`reactor_core`] and [`antenna_dish`]. |

Bot rules: a bot keeps three numbers (armour, energy, ammo); uses jets only while energy stays above a floor so it can
still shoot; always holds a role and swaps it when the flag state changes (flag taken, flag dropped, own flag stolen);
orders from the player win over its own role; it buys gear at the station when low; at a hit from out of sight it runs
for cover; it never attacks own team; vehicles are taken only if a free craft is near. (memory: the original's real
bot rules; the original has no bots, so these are a design)

## 6. Goals and achievements

- **Goal**: capture the enemy flag as often as possible (Capture the Flag), or hold points, defend the base and destroy
  theirs, retrieve flags, or have the most kills.
- **Win**: highest score at time limit, or all flags captured in Find and Retrieve.
- **Lose**: lower score at time limit; no permanent death.

**Unit 1 must-complete** (each one a check can tell is done):
- jet up one hill and ski down its far side without landing hurt;
- reach the base's inventory station and change one pack or weapon;
- hit a target or bot with the disc launcher;
- finish training lesson 1.

- **Achievement kinds**:
  1. First flag capture
  2. A capture without being hit
  3. First kill with the disc launcher
  4. A long laser kill
  5. A mid-air kill
  6. A flag returned by a teammate
  7. A generator destroyed by a raider
  8. A turret repaired under fire
  9. A vehicle stolen
  10. First scout flight
  11. A carrier filled with a squad
  12. Sliding down a hill to a flag
  13. A mortar kill at long range
  14. A full match in each armour class
  15. A held point for five minutes
  16. A defence with no loss
  17. A command acknowledged by a bot
  18. First win in each game type
  19. Each of the eight weapons used for a kill
  20. A deployable sensor spotting a raid

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and "Starsiege" brand, tribe names, factions and story | Our own prompt's title; two plain team colours |
| Armour names (Peltast, Hoplite, Myrmidon) | Skiff, Warden, Bulwark |
| Weapon names (blaster, plasma gun, chaingun, disc launcher, grenade launcher, laser rifle, ELF gun, heavy mortar) | Zip pistol, Fizzer, Rattler, Spin-saw, Lobber, Needle ray, Drain probe, Thumper |
| Vehicle names (Gyrfalcon, Wyvern, Dragon) | Wasp-bot, Ferry, Barge |
| Turret and generator names (Helfire, Scorpion, Sentinel, Diogenes, Wrath, Solaris, Tokamak) | Our own: Bolt post, Drain post, Eye post, Seeker post, Lob post; Sun cell and Core cell |
| Sensor names (Horus, Orade) | Far eye, Near eye |
| The 40 map names and layouts | Our maps from section 4 rules |
| Canned voice lines and the music | Our `sounds.json` ids |
| The HUD art and the logo | Our own plain bars |

Not-allowed list for a building agent: no original tribe, faction or story name; no weapon, suit, vehicle, turret or
generator name from the original; no real map or layout; no voice line; no tune; no HUD picture copy.

## 8. Match against what we already have

**Read first:** the block sandbox is the only base with a health bar, hit damage, projectiles, armour, creature AI and a
first-person camera, but its world is a 1 m voxel grid 48 blocks tall, its AI targets only the player, there is no
team, no flag, no vehicle, no jetpack and no ice-slide physics (WHAT_WE_HAVE sections 1-3). The walking sim has smooth
open terrain and fixed levels, but no combat. A game like this needs both bases merged first.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view | First person in sandbox | 80 | Works as is in the voxel base. |
| M2 Third-person toggle | `"fp": false` untested | 20 | Test and fix. |
| M3 Zoom levels | None, no FOV change | 5 | Change field of view. |
| M4 Commander top-down view | `cam.offset` above (unused) | 10 | New map view. |
| M5 Objective and inventory screens | Bag screen | 40 | Reuse list drawing. |
| M6 Running and jumping | Walking 4.3 m/s, jump | 45 | Raise speeds, add crouch. |
| M7 Jetpack | None | 5 | New force on the body with an energy pool. |
| M8 Skiing | None | 0 | New slope-slide physics. |
| M9 Armour classes' speed difference | None | 15 | Per-suit speed data. |
| M10 Fall damage | Fall rule exists sandbox | 55 | Tune. |
| M11 Vehicle flight | None | 0 | New. |
| M12 Weapon slots by suit | Hotbar | 40 | Slot caps by suit. |
| M13 Blaster | Bow with draw | 30 | Replace by energy bolt. |
| M14 Plasma gun | `creature bolts` at 16 m/s, fall 4 m/s2 | 40 | Player-fired. |
| M15 Chaingun | None | 15 | Rapid fire with spread. |
| M16 Disc launcher | Arrow arc | 30 | Explode on impact (`area` attack exists). |
| M17 Grenade launcher and hand grenades | `area` attack | 30 | Bounce and fuse needed. |
| M18 Laser rifle hitscan | `Mobs::pick` ray | 35 | Damage by energy. |
| M19 ELF drain | None | 5 | Energy drain on target. |
| M20 Heavy mortar | Arrow arc, area | 30 | Large blast. |
| M21 Targeting laser | None | 5 | Mark. |
| M22 Mines | None | 10 | Placed trigger. |
| M23 Splash push | Knockback 6 m/s, 5 up | 55 | Apply from explosions. |
| M24 Armour as health | 20 points, armour slot | 45 | New armour bar of larger values. |
| M25 Shield pack | None | 5 | Energy-soaked damage. |
| M26 Respawn at base | Bed and wake | 50 | Spawn at team base. |
| M27 Armour purchase at station | Crafting screens | 25 | Station menu. |
| M28 Permanent packs | None | 10 | Item slot. |
| M29 Deployable packs | Placed blocks | 20 | Placed object. |
| M30 Repair pack and kit | Repair of tools | 25 | Heals blocks or buildings. |
| M31 Team energy | None | 5 | Shared counter. |
| M32 Generators and power links | None | 5 | Powered flag per building. |
| M33 Turrets (5 kinds) | Ranged creature `turret` model | 45 | Fixed shooter with power gate. |
| M34 Sensors and jammers | None | 5 | Detection rules. |
| M35 Vehicles | None | 0 | New. |
| M36 Flag rules | None | 5 | Carry, drop, return, score. |
| M37 Capture the Flag | None | 5 | Mode rules. |
| M38 Capture and Hold | `gates`, goals | 10 | Zones with time. |
| M39 Defend and Destroy | None | 10 | Goal buildings. |
| M40 Find and Retrieve | Pickups | 30 | Flags as pickups. |
| M41 Team deathmatch | None | 10 | Teams and kills. |
| M42 Training lessons | None | 10 | Records. |
| M43 Big terrain | Endless chunks, smooth ground | 60 | Hills; kilometres need drawing range. |
| M44 Voting and servers | None | 0 | Skip; AI only. |
| M45 Voice and orders | Text label only | 5 | Order keys, text. |
| M46 HUD bars | Sandbox HUD hearts and hunger | 40 | New bars for armour and energy. |
| M47 Score board | Stats | 25 | Table screen. |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| B1 Flag runner | `h_boarder` body; no flag | 10 | New role AI. |
| B2 Base defender | `h_marine` body; hostile AI targets only player | 25 | Target other bots. |
| B3 Sniper | `h_hunter`; ranged creature keeps 6-11 m | 20 | Long range, hold still. |
| B4 Mortar gunner | `h_builder` | 10 | New. |
| B5 Skirmisher | `h_soldier` | 20 | Needs jets. |
| B6 Base raider | `h_fighter` | 10 | New. |
| B7 Repair support | `h_healer` | 15 | New. |
| B8 Scout pilot | `tiny_ufo` model | 5 | No flying creature but dragon. |
| B9 Transport pilot | `security_drone` | 5 | New. |
| B10 Flag returner | None | 5 | New. |
| B11 Hold-point guard | `s_knight` | 15 | New. |
| B12 Roamer | `s_punk`; hostile hunts within 16 m | 30 | Target any team. |
| B13 Placer | `s_worker` | 5 | New. |
| B14 Order follower | Pet follows owner | 30 | Add orders. |
| T1-T5 Turrets | `turret` model; ranged creature | 45 | Fixed shooters. |
| T6 Generator and sensors | `reactor_core`, `antenna_dish` models | 25 | Power link missing. |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 40 maps | Generated worlds | 30 | Generator rules in section 4. |
| L2 Base buildings | Village huts | 30 | Larger base from pieces (`gate_tower`, `silo`, `landing_pad`). |
| L3 Flag prop | `checkpoint_flag` | 85 | Use. |
| L4 Hills and valleys | Biomes and ground | 55 | Add steepness. |
| L5 Teams of AI per side | None | 5 | Team assignment. |
| L6 Armour, weapons, pack unlock data | `items.json` | 55 | Data. |
| L7 Achievements | `achievements.cpp` | 55 | Data and new stats. |
| L8 Voice sounds | `boss_roar`, `shoot`, `explosion` | 55 | Reuse. |
| L9 Units in play order (5 lessons, then 40 stock maps by mode) | records chain | 25 | Lesson records, then a map pool by mode |

Counts: mechanics 47 rows, AI 16, features 9 = 72 rows. At 80 or more: 2 of 72 (3%).

## 9. To build (everything under 80)

Code:
1. **Teams, bases and bots**: team ids, two bases, spawn at base, and bots that target the other team. Lifts B1-B14, M26, M41, L5.
2. **Flag and game modes**: flag carry, drop, return, score; hold points; destroy goals; retrieve. Lifts M36-M40.
3. **Jetpack, energy pool and skiing**: a new body mode with energy and slope sliding. Lifts M7-M9, M25, M31 and the whole feel.
4. **Player weapons**: an energy bolt, a spin-saw projectile, chain fire, grenades, hitscan laser, drain, mortar, mines. Lifts M13-M22.
5. **Armour, shield and suits**: three suits with armour, energy, speed and weapon caps. Lifts M9, M12, M24, M27.
6. **Powered base**: generators, turrets, sensors, jammers, stations. Lifts M32-M34, T1-T6, M27-M30.
7. **Vehicles and flying**: scout, ferry, barge. Lifts M11, M35, B8, B9.
8. **Wide hills**: bigger terrain, steep slopes, long sight range. Lifts M43, L1, L4.
9. **HUD and orders**: armour and energy bars, flag status, order keys. Lifts M45-M47.

Model / art:
- **Three suits** as kit actors; **flag** (exists); **base set**: gens, towers, station pads; **craft**: scout, ferry, barge; **turret variants**.
- picture wanted: a base from above with flag room, generator, turrets and pad (to place pieces).
- picture wanted: the three suits side by side for scale.
- picture wanted: the armour and energy bars in our own style.

## 10. Not verified

- Looked up: Wikipedia (40 levels, default types, armour classes, eight weapons, jetpack and skiing, flag rules), the Tribes Depot wiki (player counts of 32+ and 128, ladder teams of 10, weapon behaviours, scoring), the game's manual text on Internet Archive (weapon slots 3/4/4, grenades 5/6/8, three mines, three beacons, zoom steps, packs, vehicles and crews, five turret kinds, two generators, sensors, game types, controls; its last part was not read) and search summaries of strategy guides.
- Still from memory: all armour, energy and speed numbers, weapon damage and rates, respawn wait, fall damage, flag return time, HUD layout, match length, the flag carrier's pack rule, splash numbers, and whether the disc launcher has an armour restriction (a guide hints at one; the manual summary does not).
- Wikipedia lists five default types; Tribes Depot lists seven with Practice and Arena; section 2 uses the manual's six.
- Refused or skipped: Giant Bomb, StrategyWiki, Fandom, Neoseeker, GameFAQs.
- Read in our project: only `library/titles/WHAT_WE_HAVE.md`; one scored guess is that the voxel base cannot hold hills several kilometres wide.
- Deepen pass 30 Nov 2026: one web search (Wikipedia, MobyGames, the user manual and the strategy guide's contents in summaries): five training missions, the fifth a capture-the-flag lesson; no default time limit found. New (memory): land of lesson 1, topics of lessons 2-4, lesson minutes, 20-30 minute matches.
- Owner decision: the jet-and-ski movement is the original's signature mechanic; kept as a mechanic, with new names for everything.
