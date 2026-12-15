# Breakdown: Quake (1996, single-player campaign plus deathmatch against bots; the first game)

Facts come from the QuakeC source on GitHub (weapon damage, ammo use, refire times, item values, respawn times, caps), a level-design metrics page (player size, speeds, monster health and damage, weapon table), and an encyclopedia page (episodes, powerups, modes). Fandom and StrategyWiki refused automated reads, so facts only found there are marked "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`. Quake units: 1 unit is about 1/32 m in the level-design convention (memory); our block is 1 m, so the player's 56-unit hull becomes about 1.8 m.

## 1. Core idea

A fast first-person shooter in full 3D, with rooms you can look up and down in and jump through. You run (a very high ground speed), strafe and rocket-jump through moody stone-and-metal levels, find a coloured key or button, and kill gruesome monsters with a ladder of eight weapons. Monsters have distinct attacks (shotgun, melee, lobbed grenades, homing shots, lightning, leaping), chase you from sight or sound and fight each other when one hits another. Online, it is deathmatch: grab items on a timer, control the best weapon and armour, and respawn instantly. What cannot be removed: the eight weapons and four ammo pools, high speed with strafing, jumping, 3D vertical levels, the four-door hub and per-episode end boss structure, powerups with timers, and the deathmatch item loop.

## 2. Mechanics

Numbers are from the QuakeC source and the metrics page unless marked.

**Camera and view**
1. **First person with full look and aim**: eye 46 units up in a hull of 32 x 32 x 56 (verified); mouse look up and down; a held weapon at the lower right.
2. **Status bar**: health, armour, ammo, weapon icons, key and powerup icons, a face that shows damage (memory).
3. **Underwater tint and damage flashes** (memory).

**Movement**
4. **Run and strafe**: 320 units/s maximum run speed (verified), air control while jumping, no sprint (memory).
5. **Jump**: standing jump 43 units high, running jump 244 units far, gravity 800 units/s2 (verified); step up 18 units, slopes up to about 45 degrees (verified).
6. **Rocket and grenade jumps**: blast pushes you; used to reach high places (verified as a trick in the metrics page).
7. **Swimming and drowning**: water gives swimming; underwater too long hurts (memory); lava, slime and water kinds with damage (memory).
8. **Fall damage**: 5 health when landing faster than 650 units/s (verified).
9. **Buttons and doors**: no use key; doors open by touch or shooting a button (verified by the encyclopedia page); platforms and lifts run on a trigger.
10. **Teleporters and jump pads**: floor pads send you to a pad; telefrag kills whatever stands there (memory).

**Combat**
11. **Axe**: 20 damage a swing, 0.5 s a swing, reach 64 units (verified).
12. **Shotgun**: 6 pellets of 4 each (24 max), hitscan 2048 units, 1 shell, 0.5 s refire (verified).
13. **Super shotgun**: 14 pellets of 4 each (56 max), 2 shells, 0.7 s (verified).
14. **Nailgun**: 9 per nail, 1 nail, 0.2 s refire, nail speed 1000 (verified).
15. **Super nailgun**: 18 per nail, 2 nails, 0.2 s (verified).
16. **Grenade launcher**: bounces, explodes after 2.5 s or on a monster, blast 120 radius, 1 rocket, 0.6 s (verified; speed 600 forward and 200 up).
17. **Rocket launcher**: speed 1000, 100 to 120 direct, blast radius 120, 1 rocket, 0.8 s, rocket lifetime 5 s (verified); hurts the shooter.
18. **Thunderbolt (lightning)**: 30 per hit, 3 traces, 1 cell, 0.1 s refire, range 600 units; fired underwater it discharges into everyone nearby (35 per cell) and usually kills the shooter (verified).
19. **Ammo pools and caps**: shells 100, nails 200, rockets 100, cells 100 (verified); small pickups give shells 20, nails 25, rockets 5, cells 6; big ones 40, 50, 10, 12 (verified). Weapon pickups add ammo: nailguns 30, super shotgun 5, rocket and grenade launcher 5, thunderbolt 15 (verified).
20. **Health pickups**: standard box +25, rotten box +15, megahealth +100 up to 250 that then decays 1 a second back to 100 (verified).
21. **Armour**: three tiers: green absorbs 30% of damage, 100 points; yellow 60%, 150 points; red 80%, 200 points; a lower tier cannot replace a higher one (verified).
22. **Powerups (30 s each, verified)**: quad damage (x4 damage), pentagram (invulnerable), ring of shadows (invisible), biosuit (immune to slime and lava, no drowning).
23. **Pain and flinch, gibs**: bodies burst into gibs when killed hard; zombies get back up until gibbed (verified: zombie health 60 and revive).
24. **Monster waking**: by sight, and by noise from firing, with ambush flags on some (memory).
25. **Infighting**: a monster hit by another kind turns on it, except its own kind (memory).
26. **Secret doors and areas**: counted at the end of the map (memory).
27. **Level end and exit**: a trigger takes you to the next map; the stats are shown (kills, secrets, time) (memory).
28. **Skill**: four levels: easy, medium, hard and a hidden nightmare (verified by the encyclopedia page); each placed monster is tagged with the levels it appears on; harder levels remove ammo and add monsters (memory).
29. **Saving**: save and load in the single-player game anywhere (memory).
30. **Keys**: two keys per door type (silver and gold in the base game); a key opens its door and is spent when the player leaves the map (memory).

**Deathmatch**
31. **Modes**: free-for-all, one-on-one and team play (verified by the encyclopedia page); a frag limit and time limit (memory).
32. **Respawn rules**: dying respawns at once at a random start, dropping a backpack with your weapon and ammo that is removed after 120 s (verified).
33. **Item respawn times**: health 20 s, armour 20 s, weapons 30 s, ammo 30 s (15 in two modes), ordinary powerups 60 s, invulnerability and invisibility 300 s, megahealth 20 s after it rots (verified).
34. **Weapon stay and other server rules** (memory): rules that keep weapons in place, make ammo free, and drop powerups.
35. **Bots**: the original has no built-in bots (the encyclopedia page does not mention them); fan bots exist (memory). Our bots replace every other player (section 5).

Out of scope: network protocol and QuakeWorld, mission packs, the capture-the-flag mode in the add-on, mods.

## 3. Themes and features

- **Tone**: dark, grimy gothic-industrial horror with metal ambience; a lone soldier in a series of enemy-held places; no dialogue or story beyond a few text lines.
- **Four visual themes**: a military base, a medieval castle and dungeon, a lava-and-metal Hell, and an ancient stone and cult place; plus a start hub with four doors (verified shape: four episodes plus a hub).
- **Look**: real 3D polygons and low-resolution textures with coloured lighting, dark palette; our PS1 renderer is close.
- **Modes**: single-player on four skill levels, and deathmatch (free-for-all, duel, teams) against bots for us.
- **Secret levels**: one hidden extra map per episode (verified), the first episode's has low gravity.

## 4. Level layout and count

**Count**: four episodes of seven to eight levels each, plus a hub level (verified by the encyclopedia page); one secret level per episode (verified). Counts differ in listings (30 and 38 are both cited, depending on whether hub and final maps are counted; see section 10). Only the first episode has a classic boss (verified); the end of the other episodes is a different kind of finale; the true final boss needs all four runes (verified).

**Layout style and rules (style only, no copy of any map):**
- **Hub**: a start room with four doors, each opened by finishing the episode before it or the player's own choice (memory).
- **3D loops**: vertical rooms, shafts, bridges over pits, secret jumps; routes that loop back to the start; monsters wait in side closets that open on a trigger (memory).
- **Keys and buttons**: a key found at the far end opens a heavy door near the start; a button across a gap raises a platform.
- **Hazards**: lava, slime, falls, crushers, spike traps, wall shooters (memory).
- **Secrets**: a hidden room behind a wall or a hard jump, with ammo, armour or a powerup.
- **Pacing**: the first map gives a shotgun and soldiers; the double-barrel in map 2; the nail guns by map 3-4; the rocket launcher early; each episode ends on a big fight; skill changes the monster count.
- **Deathmatch maps**: small to mid-size, open vertical arenas with weapons in the middle and armour at the edges, 4-8 spawn points, with teleporters and loops (memory).
- **Run length**: 5-15 minutes a map, 4-6 hours the whole game (memory).

**Scaled for our TV game (suggestion)**: a hub plus 3 themed sets of 4 short maps (12 maps), one boss map at the end of each set, plus 1 secret map per set; 3 deathmatch arenas.

picture wanted: a hub-and-four-doors diagram with a vertical shaft sketch, for the level-building agent.

## 5. Everything with AI

Health and damage are from the metrics page (verified) unless marked. Our health scale: the sandbox player has 20 health and the monsters here keep the original's ratios (original health / 5 as a starting rule; row mentions the original number).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Grunt (soldier with a shotgun) | 30 health; hitscan shotgun 1-16; chases by sight and sound; drops a backpack with shells (memory) | **Pebble goblin** [`goblin`, green tint]: a small goblin with a spring-sling, hitscan stone |
| E2 | Enforcer (soldier with a laser) | 80 health; laser bolt 15; ranged; backs off (memory); drops cells | **Beam drone** [`security_drone`, rust tint]: a floating drone with a light bolt |
| E3 | Knight | 75 health; sword 12-18 melee and a charge 20-30; runs at you | **Moss warden** [`stone_golem`, moss tint, half size]: a rough-cut stone walker with a short charge (not a sword knight, so it does not copy the original) |
| E4 | Death knight | 250 health; sword 20-36 melee and 9 x 6 bolts (a volley of six); fires at range | **Slag warden** [`orc_brute`, orange]: heavy brute with a six-slug volley |
| E5 | Ogre | 200 health; chainsaw 4-12 melee and a 40-damage lobbed grenade; slow | **Bog hurler** [`armoured_ogre`, brown]: a huge fat giant lobbing grenade-shells |
| E6 | Fiend | 300 health; leaps for 40-50 and claws for 10-15; fast runner | **Dusk leaper** [`wyrm`, small, low]: a low reptile that leaps at the player |
| E7 | Shambler | 600 health (+50% resistance to explosions); lightning 10-30 at range, claw 80-120 melee; huge and slow | **Quarry giant** [`yeti`, large, grey]: a shaggy giant with a spark attack; resistant to blasts |
| E8 | Vore (three-legged spider with homing shots) | 400 health; fires a homing 40-damage shot (verified); stays at range; leaps? (memory) | **Needle crawler** [`spider_queen`, scaled, brass]: a big spider that fires a seeking spike |
| E9 | Scrag (flying wizard) | 80 health; flies; projectile 9; strafes at range (memory) | **Wisp fisher** [`jellyfish`]: a floating bell firing glob shots; flying |
| E10 | Spawn (bouncing ball monster) | 80 health; leaps for 10-20; explodes for 120 when it dies (verified) | **Bounce puffball** [`spore_puff`]: a puffball that bounces and bursts |
| E11 | Rottweiler | 25 health; bite 1-24 and a jump 10-20; fast pack animal | **Kiln hound** [`wolf`, dark]: a quick biter in a pack |
| E12 | Rotfish | 25 health; bite 3-6; swims in water only | **Pond biter** [`fish`]: a water-only fish with a snap |
| E13 | Zombie | 60 health, revives until gibbed (verified); throws a 10-damage chunk; slow | **Bandaged shambler** [`wrapped_shambler`]: it falls, then rises again unless blown to pieces |
| E14 | Final boss (a huge ground monster that is killed with a trap, not guns) | The end-of-game boss of the last map; defeated by a switch kill (memory) | **Idol of the deep** [`idol_head`, huge, animated]: a huge head that spits; killed by a mechanic |
| E15 | Episode-one boss (a lava-dwelling being that throws fireballs) | Sits in a lava pool; throws fireballs; killed by activating switches that electrify its pool (memory) | **Magma toad** [`crab`, huge, red]: lava dweller that throws fireballs |
| E16 | Environmental guns and traps (wall shooters, spikes) | Spike shooters fire a 9-damage nail on a trigger; crushers (memory) | **Spike pot** [`turret`]; **spike trap** [`spike_trap`] |
| E17 | Deathmatch players, per bot role (bots stand in for every other player) | Roles: hunter (always moves to the best weapon), item controller (loops armour, megahealth and powerups on their timers), camper (holds the rocket spawn), rocketeer (leads shots, rocket-jumps for height), brawler (strafes close with the super shotgun); aim error 5-15 degrees by skill; retreat to health under 30; respawn at once | **AI duellist** [people bodies `s_rocker`, `s_skater`, `s_biker`, `h_soldier`, `s_ninja`]: a person-model bot with a role; in teams, a team colour |
| E18 | Team deathmatch partners (AI teammates) | Stay within 20 m of the team's flag point or leader, share items, call a target (memory) | Same models, team tint |

**Group look-alikes**: E3-E4 share a melee-then-volley pattern; E5, E7 are slow heavy ranged-then-melee; E8, E9 are ranged seekers; E11, E12 are fast biters. Patterns covered: hitscan, lobbed, homing, leaper, chase-melee, flyer, revive, explode-on-death, lava boss, slow giant, trap boss.

**Players in multiplayer**: the other players are AI, E17-E18. The bot plays a round: spawn, grab the nearest weapon, run the item loop on timers, fight with the best weapon at its preferred range (rocket at range, nail close, shotgun close), retreat on low health and seek armour, rocket-jump to reach powerups, never fire the thunderbolt underwater, and respawn instantly.

## 6. Goals and achievements

- **Goal (single)**: get through each map to its exit, collecting four runes' worth of progress to reach the final boss; complete all four episodes.
- **Goal (deathmatch)**: reach the frag limit before the others, or have the most frags at the time limit.
- **Win**: the last boss dies; or the frag limit is hit. **Lose**: health 0 (reload or respawn).

Achievement kinds (our words):
1. Finish the first map.
2. Finish an episode.
3. Finish all episodes.
4. Finish on the hardest skill.
5. Find every secret on one map.
6. Find a secret map.
7. Kill a heavy giant with only the first gun.
8. Kill ten monsters with one explosion.
9. Make two monsters fight each other.
10. Rocket-jump to a high ledge.
11. Pick up a megahealth.
12. Use every weapon in one map.
13. Win a deathmatch round.
14. Win a duel against a bot on hard.
15. Win a round with only the axe.
16. Get ten kills in a row without dying.
17. Take a quad damage and kill three bots with it.
18. Finish a map in under its par time.
19. Kill a zombie without it getting back up.
20. Gib a monster with a heavy blast.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Quake" and its logo | Our own game name per record (`title`) |
| The nameless soldier, his face on the bar | A nameless person model (`h_soldier`); our own face tile |
| All monster names and looks (grunt, enforcer, knight, ogre, fiend, shambler, vore, scrag, spawn, rottweiler, rotfish, zombie, bosses) | Section 5 replacements |
| Weapon names and looks (axe, shotgun, nailgun, rocket launcher, thunderbolt) | Plain names: "hatchet", "scatter gun", "spike gun", "rocket tube", "arc gun" (held tools) |
| Powerup names and looks (quad damage, pentagram, ring of shadows, biosuit) | "Double force orb", "star ward", "mist ring", "gill suit" |
| Armour colours and names | Plain: "leaf plate", "bronze plate", "dark plate" |
| Every map, episode name and the hub (the four-door start, the named levels) | Our own maps in section 4 style only |
| Runes, the final boss and its story | Our own end goal |
| Music (the ambient score) and the monster sounds | `music_walk`/`music_title` or new original loops |
| The level look: grimy brown, metal runes and carved-faces textures | Our own tint and our own textures |
| The deathmatch map names and layouts | Our own arenas |
| Console commands, cheat codes and the bot add-ons | None |

**Not-allowed list for a building agent**: no brown gothic textures that match the original's rune panels, no pale ogre with a chainsaw, no hunchback grenadier in butcher gear, no tentacled giant with lightning, no skin-eyed spider with a homing shot, no weapon models that match the nail gun or thunderbolt shapes, no original soundtrack, no copy of any named map. Report each one to the owner with the replacement and where it lives.

## 8. Match against what we already have

**Base it would run on**: the block sandbox (`engine/game/sandbox*.cpp`, `creatures.cpp`, `bow.cpp`, `survival.cpp`): first person, a jump, creature AI, arrows, boss attacks, block levels, saving, a HUD and a bot. The sandbox's 48-block height limit and smooth first-person movement are close; the lack of an instant-hit gun, ammo kinds and monster infighting are the gaps.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 First person | `game.cpp look`, hand, pitch +-80 | 85 | Fits; add underwater tint later |
| 2 Status bar | sandbox HUD hearts, hotbar | 45 | Number bar for ammo and weapons |
| 3 Water tint and flashes | hurt flash only | 35 | Tint |
| 4 Run and strafe | sandbox 4.3 m/s | 60 | Raise speed (Quake 320 units is about 10 m/s); no air control |
| 5 Jump, steps, slopes | jump 1.25 m, half-block steps | 60 | Tune jump |
| 6 Rocket and grenade jumps | `knockback` on the player only | 25 | Blast push from own rockets |
| 7 Swimming, drowning | flowing water only; no depth | 20 | Still deep water and breath |
| 8 Fall damage | after 3.5 m | 70 | Threshold from data |
| 9 Buttons and doors | door blocks, levers, `toggle_door` | 55 | Touch and shoot buttons; lifts |
| 10 Teleporters, jump pads | realm gateways, `teleport` for creatures | 35 | Pad to pad |
| 11 Axe | melee 0.45 s, item `dmg` | 85 | Tune to 20 / 0.5 s (hp scale) |
| 12 Shotgun | none (bow only) | 20 | Pellet rays, ammo |
| 13 Super shotgun | none | 20 | Same code |
| 14 Nailgun | bow arrow flight | 40 | Fast projectiles at 0.2 s |
| 15 Super nailgun | same | 40 | Two nails a shot |
| 16 Grenade launcher | burst arrow (3 m blast, 6) | 40 | Bounce and 2.5 s fuse |
| 17 Rocket launcher | burst arrow | 45 | Splash that hurts the user |
| 18 Thunderbolt | none | 10 | Instant beam; underwater discharge |
| 19 Ammo pools and caps | arrows stack to 64 | 30 | Four counters with caps |
| 20 Health pickups | `heart` pickup, 20 hp | 60 | Boxes, megahealth decay |
| 21 Armour tiers | one suit slot, 4% per point | 55 | Fractions 0.3/0.6/0.8 |
| 22 Powerups with 30 s timers | none timed | 15 | Timed buffs |
| 23 Pain, gibs, revive | flinch pose; none for gibs or revive | 25 | Gib on heavy blast; revive timer |
| 24 Wake by sight and noise | notices within 16 m through walls | 40 | Noise propagation, ambush |
| 25 Infighting | none | 5 | Missiles hurt other kinds |
| 26 Secrets | `secret_found` sound; counters | 25 | Secret trigger and counter |
| 27 Level end and stats | `goal` and `next` (walking sim) | 40 | Exit trigger in the block world |
| 28 Skill levels | per-record creature toggles | 15 | Skill flags and counts |
| 29 Saving | sandbox JSON | 65 | Add per-level |
| 30 Keys | key items that open realm gateways | 40 | Key-locked door block |
| 31 Deathmatch modes | none | 5 | A round rule |
| 32 Respawn rules and backpacks | bundle on death, wake at bed | 50 | Instant respawn, backpack of weapons |
| 33 Item respawn timers | none | 10 | Timers on pickups |
| 34 Server rules | none | 5 | Data |
| 35 Bots | sandbox bot (survival goals) | 25 | A frag-seeking bot |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Pebble goblin | `ranged` + `goblin` | 65 | Hitscan version |
| E2 Beam drone | `ranged` + `security_drone` | 60 | Retreat; light bolt |
| E3 Moss warden | `attacks` + `stone_golem` | 70 | Charge attack |
| E4 Slag warden | `ranged`+`attacks` + `orc_brute` | 60 | Six-slug volley |
| E5 Bog hurler | `ranged` + `armoured_ogre` | 60 | Lobbed grenade |
| E6 Dusk leaper | `attacks` + `wyrm` | 50 | Leap attack |
| E7 Quarry giant | `boss` + `yeti` | 55 | Blast resistance |
| E8 Needle crawler | `ranged` + `spider_queen` | 35 | Homing shot |
| E9 Wisp fisher | flyer motion only dragon | 30 | Free flight and strafe |
| E10 Bounce puffball | `blob` hop + `spore_puff` | 55 | Bounce attack and death blast |
| E11 Kiln hound | `hostile` fast + `wolf` | 80 | Data (pack as in `shadow_hound`) |
| E12 Pond biter | `fish` model, no swim | 20 | Water-only creature |
| E13 Bandaged shambler | `hostile` + model | 30 | Revive |
| E14 Idol of the deep | `boss` code | 35 | Trap boss |
| E15 Magma toad | `ranged` + `crab` | 40 | Lava dweller with fireballs |
| E16 Spike pots and traps | `turret`, `spike_trap` props | 25 | Shooting building |
| E17 Duelist bots | sandbox bot | 25 | Frag bot with roles |
| E18 Team AI | pets follow | 30 | Team flag |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Hub-and-doors structure | `next` chain | 30 | A hub scene |
| F2 3D vertical maps | block world 48 high, stairs | 50 | Height shafts and bridges are blocks |
| F3 Hand-built levels | block editor | 60 | Placement tools |
| F4 Keys and buttons | none | 25 | Triggers |
| F5 Hazards (lava, slime) | lava `harms` | 65 | Slime and drowning |
| F6 Secrets | none | 25 | Hidden-wall block |
| F7 Boss maps | boss bar | 40 | Boss rooms |
| F8 Deathmatch arenas | none | 10 | Arena level with spawn points |
| F9 Look and feel | PS1 renderer | 85 | Dark tint |
| F10 Sound and music | 54 sounds, two loops | 55 | A loop per theme |
| F11 Auto-player | sandbox bot | 40 | Weapons, keys, exits |
| F12 Rules and scoreboard | none | 10 | Frag limit and board |

**Counts**: mechanics 35 + AI 18 + features 12 = 65 rows. At 80 or more: mechanics 2 (rows 1, 11), AI 1 (E11), features 1 (F9) = 4 of 65 (6%).

## 9. To build (everything under 80)

**Code**
1. **The eight-weapon set with four ammo pools** (rows 12-19, 6, 22): hitscan pellets, fast nail projectiles, bouncing grenades, rockets with splash that push the shooter, a beam, caps and pickups.
2. **Deathmatch layer with bots** (rows 31-35, 6; E17, E18; F8, F12): rounds, frags, respawn, item timers, role bots.
3. **Monster additions** (E8, E9, E12-E15; rows 23-25): homing, flyers, water-only, revive, infighting, noise wake, lava boss.
4. **Level logic** (rows 9, 10, 26, 27, 30; F4, F6): buttons, lifts, key doors, secrets, exits, hub and chain.
5. **Movement tuning** (rows 4, 5, 7): speed, jump, still water and breath.
6. **Armour fractions, powerup timers, skill levels** (rows 20-22, 28).
7. **Status bar** (rows 2, 3), **level tools** (F1, F2, F7), **auto-player for new weapons and keys** (F11).

**Model / art**
1. Retints named in section 5 (many reuse `goblin`, `security_drone`, `orc_brute`, `armoured_ogre`, `wyrm`, `yeti`, `spider_queen`, `jellyfish`, `spore_puff`, `wolf`, `fish`, `wrapped_shambler`, `crab`).
2. New: held-tool models for the eight weapons; a dark stone-and-metal texture set; four powerup orbs; a bigger boss body.
picture wanted: a six-room vertical level sketch with a key route and a secret, in our style.

## 10. Not verified

- **Looked up**: QuakeC source on GitHub (weapon damage, ammo use, refire, projectile speeds, grenade fuse, rocket lifetime, health and armour values, powerup durations, ammo pickups, caps, respawn times); a level-design metrics page (hull, speeds, step height, jump height, fall damage, monster health and damage, weapon table); an encyclopedia page (episodes of 7-8 levels plus a hub, one secret level per episode, four skill levels, powerups, deathmatch modes, no keys use button, first-episode boss, final boss with four runes). Fandom and StrategyWiki refused.
- **Conflict**: map count is cited as 30 maps (26 normal + 4 secret) in one listing and 38 in another; we record "four episodes of 7-8 plus hub plus a secret each". The metrics page lists weapon damage for the lightning as 30 and the source file agrees.
- **Still from memory (not verified)**: monster behaviours (wake rules, infighting, flinch rates, retreat habits), boss details (final boss killed by a trap, the first boss's lava switches), swimming and drowning rules, teleport telefrag, key pairs, backpack contents, difficulty details, bot roles, run lengths, deathmatch map sizes, the status bar and face, pain thresholds, the "weapon stay" rule.
- **Read in our project**: `library/titles/WHAT_WE_HAVE.md` and template only; no code opened.
- **Trademark behaviours for the owner to decide**: monsters that revive until gibbed, a lightning gun that discharges underwater, rocket jumping; mechanics kept, look and name changed.
- **Scale rule**: the original's health 100 against our 20; use ratios (damage x 0.2, round up) and 1 block per 32 units.
