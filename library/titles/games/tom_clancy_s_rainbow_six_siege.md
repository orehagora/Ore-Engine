# Breakdown: Tom Clancy's Rainbow Six Siege (2015, the 5 v 5 team round-based multiplayer; solo and co-op modes left out)

Facts looked up on Wikipedia (release, modes, operator and map counts, prep phase, destruction, drones) and in web-search summaries of
Ubisoft and siege-news pages (round format, timers). Fandom and the Siege wikis refuse automated reads; their facts are marked (memory).
Edition: the live game as of late 2026 (about 78 operators); where launch (2015) differed it is said. Ranked rules changed in May 2026.

## 1. Core idea

Two teams of five fight over one building for one short round at a time. Defenders have a prep phase to reinforce walls,
barricade doors and set traps; attackers send drones to find the defenders and the objective, then breach in. Everyone dies
in a few bullets and a dead player stays dead until the round ends, so the fight is information, angles and gadgets, not
reflexes alone. Destructible walls, floors and ceilings turn every room into a set of shooting lanes that change during
the round. What cannot be removed: five-versus-five, one life per round, the prep-then-action rhythm, drone scouting,
reinforced-versus-breakable walls, and gadget kits that give each player one clear job.

## 2. Mechanics

**Camera and view**
- **First person with free lean**: eye view, lean left/right to peek round corners without moving (Wikipedia). Third-person is not used in play (memory).
- **Spectating**: a dead player watches teammates' drones and cameras (Wikipedia, "Support mode").
- **Drone view**: attackers steer a small wheeled drone in the prep phase (Wikipedia).

**Movement**
- **Walk, sprint, crouch, prone**: slow, quiet and low movement trade off against speed and noise (memory). Footsteps are heard through walls and floors (memory).
- **Vault and mantle**: climb through windows and over low cover (memory).
- **Rappel**: hang from a roof anchor and drop past windows; kick through or shoot into rooms (Wikipedia).
- **Doors and hatches**: open, close, barricade (memory).

**Combat**
- **Firearms**: each operator picks a primary, a secondary and a gadget; fast shots, little health; recoil patterns; head hits very damaging (memory). Round counts and damage numbers not looked up.
- **Downed and dead**: a hit can leave a player down (one more hit kills; can be revived by a teammate) in the live game (memory). A dead player cannot return until the round ends (Wikipedia).
- **Friendly fire**: reduced or off in casual, full in some modes (memory).

**Rounds and objectives**
- **Modes (multiplayer)**: Bomb (attackers find and defuse one of two bombs; the competitive mode), Hostage (extract a hostage), Secure Area (secure a container) (Wikipedia).
- **Prep phase**: 45 s in ranked, 30 s in quick match; attackers drone, defenders fortify (Wikipedia, search summaries). Ranked 3.0 (May 2026) shortens prep; new figure not found.
- **Action phase**: about 3 minutes in ranked, 2 min 45 s in quick match (search summaries; one source says up to 4 min; Wikipedia says casual 3:30 and ranked 3:00. Sources disagree).
- **Match format (ranked, older)**: six rounds, first to four wins, overtime at 3-3 (PC Gamer and Ubisoft-linked summaries; one source says nine rounds first to five. Unsure, current value not found).
- **Side swap**: teams swap attack and defense between rounds (search summaries; tournament rules swap after 3).
- **Round win**: kill all enemies, or complete the objective, or time runs out with the objective undone (defenders win) (memory).

**World rules**
- **Destruction**: walls, floors and ceilings break by explosives, shotgun fire and breach charges; reinforced walls need a special tool (Wikipedia, memory).
- **Reinforcement**: defenders turn a breakable wall solid in prep; only some gadgets open it (memory).
- **Barricades**: defenders block doors and windows with planks that can be shot through or ripped (memory).
- **Bullet penetration**: some walls and materials let bullets through (memory).

**Resources and meta**
- **Operators**: about 78 in total (Wikipedia, Dec 2026 count), each with a unique gadget; each side picks one, no duplicates on a team (memory).
- **Loadout and gadget charges**: a fixed number of each gadget per round; no mid-round pickups (memory).
- **Map pick and ban**: ranked 3.0 has a ban phase: 3 pro-pool and 2 seasonal maps (Ubisoft page).
- **Ranks and rewards**: rank points, 5 placement matches per season (Ubisoft page). Left out.
- **HUD**: health, ammo, gadget count, round score, time, a ping marker, a kill feed (memory).

## 3. Themes and features

- **Tone**: modern counter-terror drill, tense, quiet, realistic gear. The game is a competitive sport, not a story.
- **Settings**: houses, offices, embassies, banks, a plane, a boat, a theme park; each is a hand-made building with rooms (memory).
- **Drone prep**: a short scouting minigame before every round.
- **Gadget variety**: each operator brings a distinct toy; the game is largely about countering those toys.
- **Modes outside this breakdown**: Training Grounds (up to 5 players), 10 solo Situations plus 1 co-op, Outbreak (3-player co-op event), Arcade, Seasonal events (Wikipedia). Not covered.
- **Free-to-play era, seasons and live balancing**: left out.

## 4. Level layout and count

- **Count**: 11 maps at launch; about 26-27 maps now (Wikipedia gives both numbers; it does not reconcile them).
- **Map**: one enclosed building of 2-4 floors plus a small outside area; about 5-10 rooms per floor; windows, doors, hatches and stairs link them (memory).
- **Objective sites**: 2 sites per bomb round on different floors, fixed per map; hostage and container positions fixed (memory).
- **Attacker spawn**: outside, at least 2-3 spawn points around the building so the attack side can choose (memory).
- **Pacing**: a round lasts 4-5 minutes with prep; a match 25-30 minutes (search summary).
- **Layout style (rules)**: many connected small rooms; floors above and below the objective for vertical play; reinforced-wall candidates around each site; open windows for rappel; soft walls to open new lines of fire.
- **Our scale suggestion**: 3 maps of one 2-floor building (6-8 rooms) each; a round of 3 minutes; first to 3 wins.

picture wanted: one floor plan sketch in our own words showing a building with two objective rooms, wall types and window lanes.

## 5. Everything with AI

In our game all nine other players are AI. A bot has a role (entry, support, anchor, roamer), picks a kit from the archetypes
below, and follows the round script: prep, drone, push, hold. Bots aim with a human-like delay (0.25-0.5 s reaction, no wall
tracking, memory), use gadgets on timers or triggers, and speak by pings (a marker the other bots read). Health/damage class:
every body dies in 3-6 bullets (memory). The 78 operators are grouped by gadget archetype (20 groups); each archetype is
a **kit** our contractors can wear. All replacement people are new original contractors; actors are shown in brackets.

### Attacker kits

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Hard breachers (carry one-use charges that open reinforced walls) | Walks to an assigned reinforced wall on the attack side, sticks a charge (2-3 s), steps back, then pushes through the hole once opened; takes 1-3 charges per round (memory). | **Crowbar** [`h_builder`]: stocky contractor with a blast box. |
| A2 | Soft breachers (explode or burn through soft walls and hatches) | Breaks floors or hatches, drops grenades or fire through the hole to flush a room. | **Floor popper** [`s_worker`]: hard-hat worker with a charge belt. |
| A3 | Entry fraggers (fast, loud, flash or smoke entry) | Rushes the first opening, throws a flash grenade to blind defenders in the room for a short time (memory), pushes in with a short-range gun. | **Dash runner** [`h_boarder`]: helmeted sprinter with flash tins. |
| A4 | Shield bearers | Carries a bulletproof shield that blocks frontal fire, moves slower, pushes first into a doorway; shot in the legs or side. | **Plank bearer** [`s_knight`]: broad man carrying a doorlike plank shield. |
| A5 | Drone and recon specialists | Two or more drones; pings defenders in the prep phase and keeps spotting through the action phase, with cooldowns. | **Eyes keeper** [`s_robot`]: boxy-headed scout with many small hover eyes. |
| A6 | Heartbeat scanners | A device that shows living bodies through a wall within about 10 m for a few seconds, pings them to team (memory). | **Pulse listener** [`h_hunter`]: sealed-mask tracker with a handheld pulse plate. |
| A7 | Camera/gadget hackers | Disables or turns defender cameras and sometimes gadgets within a range; short cooldown. | **Wire jumper** [`s_gamer`]: hooded tech with a cable bundle. |
| A8 | Anti-trap / EMP clearers | Throws an EMP or a bullet to kill gadgets in an area; clears barbed wire and mines before the push. | **Bin sweeper** [`s_chef`]: big-hatted cook who hurls hot trays that spark. |
| A9 | Medics | Heals a teammate by a dart or a ground pad: restores a share of health, can revive a downed one at range. | **Patch doll** [`h_healer`]: hooded healer with a dart satchel. |
| A10 | Vertical roamers (rappel specialists, high jumpers) | Ignores stairs: climbs outside walls and drops through windows to flank. | **Rooftop climber** [`s_ninja`]: tight-haired climber with a grapple belt. |
| A11 | Trap-setters on the attack side (proximity cutters, flame jets) | Places one trap behind the team to cover the rear; waits for a defender to trigger it. | **Back minder** [`h_survivor`]: wiry gadgeteer with rear tripwires. |
| A12 | Weapon specialists (rifles that see through smoke, special pistols, silent weapons) | Same as entry but one weapon trait; holds a long angle and takes single shots. | **Long watch** [`h_marine`]: helmeted marksman with a long rifle. |

### Defender kits

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| D1 | Trap layers (barbed wire, mines, nail traps) | Places 2-4 traps in doorways during prep; slows or shocks anyone who walks on them; reacts to alarms. | **Thorn weaver** [`s_farmer`]: straw-hatted farmer with a wire reel. |
| D2 | Extra reinforcers (a kit that adds more reinforced walls or an unbreakable hatch) | Places 1-2 extra walls on their site; gives the team a tighter hold. | **Wall mason** [`s_granny`]: stooped old woman with a mortar board. |
| D3 | Mobile shield holders | Defends with a body-sized shield and a weak sidearm; wide, slow, holds a doorway. | **Door guard** [`s_strong`]: shaved-head giant with a plank. |
| D4 | Armour and healing station | Drops a crate that gives teammates extra armour; or a medical kit; 1-2 uses. | **Quilt keeper** [`h_farmer`]: plump quilter with padded vests. |
| D5 | Camera layers (extra cameras and intel) | Places cameras, tracks attackers, pings positions to the team; cameras can be shot. | **Sky mouse** [`s_gremlin`]: bald small figure with ceiling cameras. |
| D6 | Anti-drone and anti-intel tools | Shoots, jams or cuts drones; some pulses jam the heartbeat scanner. | **Hush layer** [`s_balding`]: balding tech with buzzing boxes. |
| D7 | Anti-breach jammers (stops breach charges on one wall) | Places a jammer on one reinforced wall; gets the attacker to open another. | **Stopper** [`s_flat`]: flat-capped site foreman. |
| D8 | Lockdown/auto defenses (turrets, deploy-and-forget guns) | Mounted gun fires at a target in a cone for a few seconds, then reloads. | **Post gunner** [`turret`] (fixed box turret; as is). |
| D9 | Barricade and door specialists | Places a fast, strong door-barricade; leaves one inside rooms for ambush; shoots through gaps. | **Door jammer** [`s_worker`] re-tinted blue. |
| D10 | Roamers and flankers | Leaves the objective, goes round or behind through side walls; kills in the late phase. | **Back stalker** [`s_skater`]: cap-backwards sneaker. |
| D11 | Droppers (gadgets thrown from above, ceiling hits) | Opens hatches and drops grenades down; contests rappels. | **Hatch thrower** [`h_mage`]: tied-back hair with grenade pouches. |
| D12 | Armoured tanks | Takes heavy damage, holds a doorway, pairs with a medic. | **Slab man** [`armoured_ogre`]: huge man in layered mats. |
| D13 | Reinforcement-breaking denial (flammable, electric and gas bursts to deny a door) | Triggers a burst that makes a doorway lethal for 5-8 s. | **Sparker** [`s_punk`]: spiked-crest bomb tinkerer. |

### The bots themselves (every other player)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Teammates and enemy players on a team of 5 | Round script: pick kit, prep (defender: reinforce, trap, sit; attacker: drone, call), action (push, hold, flank), retake. Reaction 0.25-0.5 s, aim error 0.04-0.08 rad shrinking while still. | The same bot with 3 skill tiers: wild, steady, sharp. |
| B2 | Voice and ping communication | Pings enemy sightings and objective; teammates change route when pinged. | Pings are a shared bot memory; a text box line "enemy on the stairs" for the stream. |
| B3 | Spectating dead players | Dead bots watch drones; one can still call out cameras. | A dead bot becomes a camera caller. |
| B4 | Casual and ranked skill spread | Players range from new to pro. | Per-bot tier. |

## 6. Goals and achievements

- **Goal**: win rounds: kill the other team, finish the objective, or time out as defender. Win the match (first to a set number of rounds).
- **Lose**: the other team wins the required round count; time out as attacker; objective done by the other side.
- **Progress**: renown and rank (left out); our version keeps it short: a ladder of 3 maps.

Achievement kinds (our words):
1. Win a first round.
2. Win a match.
3. Win a round with no one lost.
4. Win a round as sole survivor (1 v many).
5. Open a wall with a breach charge.
6. Reinforce a wall.
7. Spot every defender with a drone before the action phase.
8. Kill a defender through a wall.
9. Rappel into a room and kill someone.
10. Down a player without taking damage.
11. Revive a downed teammate.
12. Disable a trap without triggering it.
13. Defuse the bomb in the last 10 s.
14. Hold a round to time as defender.
15. Win with every kit type at least once.
16. Destroy a drone.
17. Cut a floor open and kill through it.
18. Win a match without losing a round.
19. Win a match from 0-3 down.
20. Play ten rounds in one session.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, "Rainbow Six" and "Siege", the brand and the author's name | An original title, genre font (`library.gd font`) |
| The counter-terror team, its real-world units, countries, logos, uniforms | Fictional private "contractors" with plain team colours |
| All operator names, faces, nationalities, backstories, voice lines, and every operator gadget name | Original contractors and gadget names (section 5) |
| Every map (their names, layouts, objects) and set dressing | Our own houses, built from level-piece models; style, counts and rules only (section 4) |
| Weapon names and real gun models (real brand guns) | Our own plain guns; no real brand or maker |
| Battle Pass, renown, alpha packs, charms, headgear, ranks and their names | Plain streak counters (left out) |
| Mode names (Bomb, Hostage, Secure Area) | Generic words are free: bomb, hostage, secure |
| Music and menu look; the intro voice | Our own sounds (`assets/sounds`) |
| Kill feed look, drone icon, HUD font | Our own HUD |

**Not-allowed list for a building agent:** no real gun brand or real unit name, no copy of an original map layout or
operator, no operator gadget name or look (a metal bat that is also the name, a bullet-catching shield, etc.), no
HUD copy. Report each to the owner with its replacement and where it lives.

## 8. Match against what we already have

**Read first:** the base is the **block sandbox** (first person, creatures, health, bow, building); there is **no gun**
(only the bow; WHAT_WE_HAVE section 2), no round script, no teams, no downed state, no teams of AI players and no
spawn control. The sandbox bot (section 9 of WHAT_WE_HAVE) plays alone against creatures. Nothing close to a
5 v 5 round exists; every row here is a new build. The walking sim has no combat at all.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person, lean | first person at 1.6 m eye, no lean (`game.cpp look`) | 50 | Add a lean offset and roll |
| M2 Walk, sprint, crouch, prone | walking 4.3 m/s, no sprint or crouch | 35 | Speed states + hitbox heights |
| M3 Vault and mantle | half-block step up | 25 | Auto-climb window sills |
| M4 Rappel | ladders (`_on_ladder`) | 20 | Roof anchor, rope drop |
| M5 Firearms (hitscan, recoil, ADS) | bow only (`bow.cpp`), no hitscan | 15 | New gun items, hitscan, recoil table |
| M6 Ammo and reload | arrow count | 20 | Magazine and reload time |
| M7 Hit zones and head damage | creatures have one box | 5 | Head/body boxes |
| M8 Downed and revive | death bundle, knocked-out screen | 15 | Downed state, revive by teammate |
| M9 One life per round | death returns you to your bed | 10 | Round-long death + spectate |
| M10 Round script (prep, action, end) | none | 5 | New round manager |
| M11 Match, score, side swap | none | 0 | New |
| M12 Objectives (bomb, hostage, container) | walking-sim goal | 5 | New |
| M13 Destruction of walls and floors | `breaks_blocks` area, mining blocks | 40 | Breach charge as area attack, soft-wall flag |
| M14 Reinforcement | placing blocks, unbreakable `deepstone` | 35 | A hard-block that only a charge opens |
| M15 Barricades | placed doors (`sandbox_world.cpp`) | 45 | Plank block, shootable |
| M16 Drones | none | 5 | A steerable flyer body for the player |
| M17 Cameras | none | 0 | Placed camera + a screen |
| M18 Bullet penetration | none | 0 | Material rules |
| M19 Footsteps heard through walls | footstep sounds, no position | 15 | Positional audio near a bot |
| M20 Operator choice and gadgets | items, hotbar | 15 | Kit data and charges |
| M21 Spectating | none | 0 | Camera on a bot |
| M22 Ping and comms | none | 0 | Marker in the world |
| M23 HUD (ammo, round score, kill feed) | hotbar, hearts, boss bar | 20 | New elements |
| M24 Map choice and ban | none | 0 | Menu |
| M25 Light and smoke grenades | torches, no smoke | 10 | Effect volume |
| M26 Friendly fire rules | creature hits only the player | 5 | Team flag |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Hard breacher | boomer `area` with `breaks_blocks` | 30 | Planted charge, wait, blast |
| A2 Soft breacher | same | 25 | Floor-only break |
| A3 Entry flasher | `hostile` rusher | 20 | Flash blind effect |
| A4 Shield bearer | none (E2 shieldback rule in other games scored 30) | 15 | Front-cone block |
| A5 Drone recon | none | 5 | Flyer plus shared spots |
| A6 Heartbeat scan | none | 5 | Wall-ignoring marker |
| A7 Camera hacker | none | 0 | |
| A8 EMP clearer | none | 5 | Area disable |
| A9 Medic | tamed companion `Mobs::_pet` | 20 | Heal on a timer |
| A10 Vertical roamer | `climb` creature | 30 | Outside-wall route |
| A11 Rear trap | none | 5 | Placed trap |
| A12 Marksman | `ranged` creature | 40 | Hitscan, long range |
| D1 Trap layer | lava `harms` blocks | 20 | Placed trap as hazard block |
| D2 Extra reinforcer | none | 10 | Hard-block placer |
| D3 Shield holder | none | 15 | |
| D4 Armour station | armour item | 20 | Drop crate |
| D5 Camera layer | none | 0 | |
| D6 Anti-drone | none | 0 | |
| D7 Anti-breach jammer | none | 0 | |
| D8 Auto turret | `turret` model, ranged bolts (`Mobs::_shoot`) | 60 | Speed 0 + team flag |
| D9 Door barricader | doors | 30 | |
| D10 Flanker | `hostile` creature with no pathfinding | 15 | Path to side of a room |
| D11 Hatch thrower | `ranged` | 25 | |
| D12 Armoured tank | `hostile` + armour | 40 | |
| D13 Lethal door denial | lava hazard and `area` | 35 | |
| B1 Round-script bot | sandbox bot goal loop | 15 | New team script on the bot's controls |
| B2 Pings and shared memory | none | 0 | |
| B3 Dead-bot camera caller | none | 0 | |
| B4 Skill tiers | none | 10 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Hand-built building map | level editor (models only), fixed levels | 35 | Rooms from `level_edit`, stairs, doors |
| F2 Several floors, vertical play | voxel height | 40 | |
| F3 Breakable and solid walls both | block types, `deepstone` | 40 | |
| F4 Objective rooms placed by rule | none | 5 | |
| F5 Map count (3) | none | 10 | |
| F6 Building art (walls, doors, desks) | `door`, `desk`, `window_frame`, `crate`, `shop_front`, `scifi_door_frame`, textures `plaster`, `concrete`, `wood_planks` | 60 | |
| F7 Gun models | `knife`, `sword`, `bow`; no firearm | 5 | New models |
| F8 Contractor models | people actors (`h_marine`, `h_soldier`, `s_knight`) | 85 | Reuse |
| F9 HUD | partial | 20 | |
| F10 Teams (colour, side) | none | 0 | |
| F11 Pause, menu, loading | exists | 85 | As is |
| F12 Achievements | `achievements.*` | 80 | Data only |
| F13 Streamer reactions | `stream REACTS` died, win | 85 | Add round win/loss events |
| F14 Quiet/tense sound | footsteps, hit, explosion | 45 | Add shot, flash, drone buzz |
| F15 Sandbox bot as a player | `sandbox_bot.cpp` | 30 | |

**Counts:** Mechanics 26 rows, AI 29 rows, Features 15 rows = 70 total. At 80 or more: F8, F11, F12, F13 = 4 of 70 (6%).

## 9. To build (everything under 80)

**Code**
1. **Gun and combat model** (lifts M1, M5-M7, M25, A3-A12, D3-D12): hitscan guns, head/body boxes, recoil, lean, ammo, downed.
2. **Round manager and teams** (M9-M12, M21, M24, M26, F4, F10): prep/action phases, sides, win rules, match score, spectate.
3. **Team AI** (B1-B4, all A and D rows): a bot that picks a kit, runs the round script, uses pings and the gadget table; three skill tiers.
4. **Breach and reinforce** (M13-M15, A1, A2, D2, D7, D9): breakable/solid wall pair, charge, barricade block, shoot-through.
5. **Gadget runtime** (M16-M17, M20, A5-A8, D5, D6): drone, camera, scanner, EMP and flash as effects with cooldowns.
6. **Movement set** (M2-M4, A10): sprint/crouch/prone, vault, rappel.
7. Place building maps (F1-F3, F5): three buildings in the level editor.

**Model / art**
- Gun models (pistol, rifle, shotgun, shield), drone, camera, charge box, reinforced-wall look (F7).
- Building art: kit for sealed interior walls, stairs, hatches (F6).
picture wanted: one drone model, one camera model, one hatch.

## 10. Not verified

- Looked up on Wikipedia: release dates, modes, 45 s prep, 11 launch maps and 26/27 now, 78 operators, drones, destruction, rappel, lean.
- From web-search summaries (Ubisoft, PC Gamer, siege-news, VGR, bo3 pages): ranked round format (six rounds, first to four, overtime 3-3, the nine-round claim is contested), action phase 3 min (one source says 4), side swap, Ranked 3.0 map ban format.
- Still from memory: all gadget archetype behaviour, operator group sizes and names, downed state, gadget numbers, bullet penetration, bot reaction values (0.25-0.5 s and aim error), map interior counts, HUD parts, footstep audibility, pings.
- No operator count by side found; none of the 20 archetype groups was counted against the wiki.
- WHAT_WE_HAVE trusted; code not opened.
- Rule conflict: Ranked rules cited may be outdated; owner can pick any format since ours is its own.
- Replacements use existing person actors only for the contractors; hostile creature models are not used.
