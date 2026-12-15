# Breakdown: 20 Minutes Till Dawn (2022 early access, 1.0 in June 2023; single player)

Facts came from the 20minutestilldawn wiki.gg wiki (enemies, map pages, characters, runes, upgrades, tomes, darkness,
experience, stats, weapons pages) and Wikipedia. The Fandom wiki refused reads and was not used except for a search summary.
Our side comes from `library/titles/WHAT_WE_HAVE.md`. Base game only; the phone and Switch ports are not scored.
Numbers marked "(memory)" were not confirmed.

## 1. Core idea

A top-down survival shooter in which you stand in a dark field, aim a gun with the mouse and shoot a crowd that
grows for 20 minutes until "dawn". You see only a small circle round you; monsters farther out show only as eyes.
Killed small monsters drop 1-point orbs that are your experience; each level stops the game and offers one pick from
a random handful of upgrades (more bullets, status effects, summons, defence). Elites drop a chest with an upgrade,
bosses drop a "tome" with a big gain and a big cost and trap you in a fenced box for one minute. Souls collected
across runs buy new characters, weapons and permanent runes. What cannot be removed: manual aim with ammo and reload,
a hit-point pool counted in single hits (a few hearts), a timed run with a rising crowd and timed bosses, the
level-up pick-one-of-several loop, and the limited sight radius.

## 2. Mechanics

### Camera and view
- **Fixed top-down view**: camera follows the player on a flat 2D field; no zoom (memory).
- **Vision radius (darkness)**: you see only a circle round you; beyond it monsters show only their eyes; the Vision stat widens it.
- **Map shapes**: Forest is infinite in both directions; Temple is a finite rectangle with pillars; Pumpkin Patch is a long horizontal corridor with limited height.

### Movement
- **Free eight-direction walk**: WASD, speed set by the Move Speed stat; no jump, dash or sprint button for the base character.
- **Walk Speed**: a separate speed used while shooting, indirectly raised by Move Speed.
- **Character size and hitbox**: the Character Size stat changes both.
- **Pillars and walls**: Temple pillars are obstacles that do not hurt; Temple and Pumpkin Patch edges stop you.

### Combat
- **Mouse aim and fire**: hold to shoot toward the cursor; the player controls aim, nothing is automatic.
- **Ammo and reload**: each weapon has a magazine (2 to 24 shots) and a reload time (0.6 to 2 s); a "last ammo" moment triggers some effects (Aftershock rune, Electro tome).
- **Fire rate, damage, projectiles per shot, spread**: every weapon has these; stats raise them (e.g. revolver 20 damage, 4 rate, 1 projectile, 6 ammo, 1 reload; shotgun 10 damage, 4 projectiles, 2 ammo).
- **Piercing**: bullets pass through at full damage; wins over bounce.
- **Bounce**: bullets rebound off enemies at full damage.
- **Bullet size and speed**: size raises hit area (and blast size for the launcher); speed raises range.
- **Burn**: stackable, damages each second for 3 seconds.
- **Freeze**: stops an enemy for 1.5 s (0.3 s for bosses), stackable.
- **Curse**: after 2 s deals 200% of Bullet Damage.
- **Lightning**: some characters, upgrades and tomes strike nearby enemies (e.g. 22 damage on the last shot with the Electro tome).
- **Dodge**: percent chance to take no damage from a hit, capped at 70% (runes can lift or lower the cap).
- **Knockback**: a level-up pushes every nearby enemy away; some runes knock enemies back after reloading.
- **Summons**: ghosts, dragon, scythe, spear, lens, spirits and clones fight on their own with their own damage and speed stats.
- **Character abilities**: each of 13 characters has one passive or right-click power (see section 5 table A).
- **Weapon evolution**: at level 20 a weapon can evolve and the evolution offers a pick of 3 upgrades.
- **Touch damage from obstacles**: a Mysterious Tree deals 1 damage when touched or walked behind.

### Resources and upgrades
- **Experience orbs**: each small enemy drops one worth 1 XP; walking close collects them; Pickup Range widens it.
- **Level curve**: needed XP rises by level (levels 1-19 follow 10 x level - 5 per the wiki formula, which the wiki table itself contradicts); there is no stated cap.
- **Level-up pick**: game pauses; you choose 1 of 5 random upgrades or synergies (4 from Darkness 9).
- **Upgrade trees**: 25 trees, 100 upgrades in four tiers; one second-tier upgrade opens the third tier. Groups: damage and guns (5), summons (7), status effects (5), defence (4), general (4).
- **Reroll**: Shana can reroll once per level; others only by a perk (memory).
- **Elite chest**: elites drop a chest with one character-specific upgrade plus 36 XP.
- **Tomes**: bosses drop one; you pick 1 of 3 of 12 tomes, each a large gain with a large cost (e.g. +50% damage and bullet size but -1 max HP; Glass doubles damage and kills you on any hit).
- **Max HP**: counted in hits, capped at 20; heart gains from levels, tomes, Soul Hearts.
- **Holy Shield and Soul Heart**: one-hit buffers that regenerate (shield) or are gained (Soul Heart) through upgrades and runes.
- **Souls (meta currency)**: collected during runs; spent in the menu on characters (1350 or 3150), weapons (1350 or 3150) and runes.
- **Runes**: 24 permanent runes, 12 Sword and 12 Shield, four rows opened by 1, 5, 10 and 15 bought ranks; one Sword and one Shield rune per row equipped. Costs 1350 / 3150 / 6300 / 12800 for the first rune of each row.
- **Unlocks by play**: Temple and Pumpkin Patch open by clearing Forest on Standard; two characters open by surviving the Temple or the Pumpkin Patch; Darkness levels open one by one.

### World rules and time
- **Timed run**: Standard 20 minutes, Quickplay 10 (same spawns as the first 10 minutes of Standard), Endless has no limit.
- **Spawn sessions**: each enemy type has a start and end time, health, a cap on how many at once, a check interval and a number per check; every interval, if alive count is under the cap, it adds that many.
- **Darkness (difficulty 0-15)**: each level adds to earlier ones: more small spawns, more health, elites and bosses tougher and harder-hitting, small enemies faster, one fewer upgrade choice, XP -15%, bosses attack 80% more often.
- **Boss fence**: when a boss appears an electric rectangular barrier traps you for 1 minute (Forest and Pumpkin Patch; none in the Temple; the wiki says it does not shrink, an older source said it shrinks).
- **Hidden boss rule**: killing trees decides a secret boss at the very end of the run (one per tree killed).
- **Win and lose**: survive to dawn to win; lose by running out of HP.

### Saving and UI
- **HUD**: heart row, ammo count, XP bar, timer, level; pick screen on level-up.
- **Menus**: loadout (character, weapon, runes), map and mode and Darkness picker, shop of souls.
- **Save**: souls, unlocks, rune ranks and best Darkness kept between runs; no mid-run save (memory).

## 3. Themes and features

- **Night field under a growing swarm**: tone is dark and tense; Lovecraftian monsters in the original; ours must be a different fiction (folk-horror night field with strange fungal and clay creatures).
- **Three maps with their own monster sets**: a forest-like field, a ruin interior, a pumpkin-field corridor; ours use new settings (marsh, stone vault, orchard corridor).
- **Anime-drawn female cast**: the original's characters are drawn in that style; ours are our own `h_*` and `s_*` bodies.
- **Pixel art look**: ours is PS1 low-poly.
- **Three modes**: Standard, Quickplay, Endless.
- **Build variety**: stacking upgrade trees makes each run different.
- **Risk and reward tomes**: every boss reward has a cost.
- **Meta unlocks**: souls buy sideways choices (new characters and guns), runes give small permanent boosts.

## 4. Level layout and count

- **Count**: 3 maps (Forest, Temple, Pumpkin Patch), each one big open area with no rooms, doors or routes; no level chain inside a run.
- **Forest**: infinite field, trees (the Mysterious Tree hazard) scattered through it; default unlocked.
- **Temple**: finite rectangle with a few pillars; unlocked by clearing Forest on Standard.
- **Pumpkin Patch**: a long horizontal corridor, vertical movement limited; unlocked by clearing Forest on Standard.
- **Pacing (Standard, Forest)**: 0:00 small swarm starts (4 per 3 s, cap 20); 1:00 cap 50; 2:00 cap 200, first exploders; 3:00 first elite (the Elder, 1000 HP); 5:00 first boss (2500 HP); 6:00 cap 400 and shooters; 8:00 cap 600; 10:05 flying biters; 11:20 the Spawner elite; 15:00 the big boss (35000 HP); 16:00 the strongest elite (18000 HP); 18:00 to 20:00 the final crowd (up to 600 small ones).
- **Run length**: 20 minutes Standard, 10 Quickplay, open-ended Endless.
- **Replay value**: 13 characters, 13 weapons, 15 darkness levels, 24 runes.
- **Style rule for ours**: open arena where only distance and timing matter; fixed obstacles few; no hand-built level to copy.

## 5. Everything with AI

Health/damage classes follow the wiki's health ranges (small 24-600, elites 1000-18000, bosses 2500-35000). Speed
labels are the wiki's words where it gave any; the wiki gave no numbers for speed or contact damage (memory on those).

### A. Playable characters (not AI; shown for the powers a bot must handle in an auto-player)

Shana 4 HP reroll; Diamond 7 HP; Scarlett 3 HP fire wave every 3rd shot; Hina 3 HP right-click shadow clone; Spark 3 HP
50% lightning on hit; Lilith 4 HP spirits on kills; Abby 4 HP right-click fires all ammo in random directions; Yuki 3 HP
frost butterfly every 6th shot; Luna 4 HP black hole on reload; Dasher 2 HP invincible deer charge every 10 s;
Hastur 4 HP tentacle every 5 s lasting 15 s; Raven 3 HP crow that curses; Katana 4 HP magic sword after reload, 22 damage for 5 s.
Ours get our own names and bodies (`h_*`, `s_*`).

### B. Small enemies (swarm and special)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Tentacle Monster (Forest) | Melee swarm; hurts only when you bump it; health 24 at start up to 250; cap up to 600; drops 1 XP | **Puffer** [`spore_puff`]: squat warty puffball, walks at you, bump hurts. |
| E2 | Squid Monster (Temple) | Same melee swarm, health 24-300, cap up to 600 | **Dusk crawler** [`crab`]: flat spiky shell, same swarm rules. |
| E3 | Pumpkin Monster (Pumpkin Patch) | Same melee swarm, health 24-300 | **Bog cap** [`mushroom_walker`]: wide-capped walker, same swarm rules. |
| E4 | Ghost Monster (Pumpkin Patch) | Fast but fragile melee; health 30-400, cap 20 | **Skitter** [`rat`]: low grey rat shape, fast, flimsy. |
| E5 | Sploder (Forest, Temple) | Walks in; explodes on a bullet hit or when you come near; blast 50 at 19:00-9:00, 80 at 9:00-5:00, 100 after (standard); also hurts other monsters; 30-400 health | **Mine bug** [`hover_mine`]: floating armoured ball that bursts near you or when shot. |
| E6 | Big Sploder (Temple) | Same blast idea with 500-2500 health, cap 1-10 (memory on blast size) | **Great mine bug** [`hover_mine`, scaled up x2, retinted]. |
| E7 | Lurker (Forest, Temple) | Keeps a medium distance, fires a slow red orb; health 50-500; caps 2-20 | **Hush drone** [`security_drone`]: egg-shaped hovering robot, slow glowing shot. |
| E8 | Lamprey (Forest, Temple) | Flying melee, moves in and bites on contact; 60-500 health, caps up to 300 | **Ember moth** [`fire_sprite`]: small flying flame spirit, contact damage. |
| E9 | Eyebat (Pumpkin Patch) | Fires a slightly homing shot at you; 200-500 health; caps 2-12 | **Drift saucer** [`tiny_ufo`]: wide lens saucer, soft homing shot. |
| E10 | Witch (Pumpkin Patch) | Melee, "above-average speed", hurts only on approach; 200-500 health, cap up to 300 | **Rust stalker** [`scorpion`]: low armoured runner. |
| E11 | Cultist (Temple) | Volley of 3 slightly homing shots; 500-600 health, cap 4 | **Gaunt shooter** [`gargoyle`]: hunched stone figure with a three-shot spit. |
| E12 | Spawnling (from Spawner) | Walks at you, contact damage; 400 health; 6 (text) or 10 (table) per spawn wave | **Jelly pup** [`slime`]: wobbly drop, same stats. |
| E13 | Mysterious Tree (Forest, Temple per wiki; Forest listed in the map page) | Stands still; touch or walk behind it for 1 damage; 45,000 health; killing one makes all others uproot and chase like melee; trees killed set the hidden end boss | **Sleeping idol** [`stone_golem`]: stone statue that wakes and lumbers when one is destroyed; Frostbite-style percent damage kills it fastest. |

### C. Elites (mini-bosses; each drops a chest with one character upgrade and 36 XP)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| L1 | Elder (1000 HP, appears about 3:00) | Melee; attacks only when you come close; drops chest | **Hulk** [`armoured_ogre`]: round sagging giant, slow and heavy. |
| L2 | Spawner (2000-10000 HP, about 11:20) | Keeps a small distance and spawns Spawnlings every few seconds (6 or 10 per wave) | **Brood mother** [`spider_queen`]: bloated abdomen spawns jelly pups. |
| L3 | Winged Terror (18000 HP, about 16:00) | Walks into you, contact damage; huge health | **Wyrmling** [`wyrm`]: long scaled low beast, contact damage. |

### D. Bosses (each drops a tome; fenced for 1 minute on Forest and Pumpkin Patch)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Shub-Niggurath (2500 HP, Forest and Pumpkin Patch, about 5:00) | Brief wind-up then a dash with the direction locked at wind-up start; contact damage | **Hornback** [`yeti`]: hunched shaggy brute that charges. |
| B2 | Shoggoth (35000 HP, Forest, about 15:00) | Keeps a medium distance; when in range fires 5 laser beams from its eyes while turning; red lines mark the damage zones before each shot | **Beacon walker** [`mech_walker`]: wide war machine with five beams from a lamp ring. |
| B3 | Hastur boss (30000 HP, Temple, about 15:00) | Attack pattern not confirmed (memory); no fence in the Temple | **Veil wraith** [`wraith`]: tall hooded floater; patterns to be written by the builder. |
| B4 | Reaper (35000 HP, Pumpkin Patch) | Dashes at you, pauses a few seconds to fire 1-2 shots, and spawns 2 Eyebats | **Hollow sailor** [`ghost_pirate`]: gaunt spectral figure. |
| B5 | Yog (10000 HP, Temple, about 5:00 in the table) | Charges at you; at the end of a charge spawns 9 Sploders | **Dune worm** [`sand_worm`]: ringed worm that spawns mine bugs after a charge. |
| B6 | Hidden boss (one per tree killed, at the end) | Identity and behaviour not confirmed (memory) | **Idol swarm** [`stone_golem`]: group of idols; builder defines. |

### E. Spawn director (the director is AI too)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| D1 | Spawn sessions | Timed table per map: every check interval, if alive < cap, add N; start and end times; Darkness cuts the interval and multiplies N but never the cap | **Wave table** in a JSON record: same fields. |
| D2 | Darkness scaling | 15 stacking steps (see section 2) | Same, as data. |

## 6. Goals and achievements

Win: survive until dawn (20 min Standard, 10 min Quickplay). Lose: HP reaches 0. Endless has no win. Secondary goals:
unlock all characters, weapons and runes, and clear Darkness 15.

Achievement kinds in our words:
1. Survive a Standard run on each map.
2. Survive a Quickplay run.
3. Reach a minute mark in Endless.
4. Clear a run on each Darkness step up to the top.
5. Kill a set number of small monsters in one run.
6. Kill each elite kind.
7. Kill each boss kind.
8. Reach level 20 and evolve a weapon.
9. Finish a run with each character.
10. Finish a run with each weapon.
11. Finish a run without taking a hit from an exploder.
12. Take a tome with a heavy cost and still win.
13. Have 5 summons alive at once.
14. Freeze or burn 100 monsters in one run.
15. Win a run with only 1 HP maximum.
16. Buy a full row of runes.
17. Stand still for a whole run's boss fence (Stillness-style).
18. Wake and beat a hidden boss.
19. Earn a set amount of souls in total.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "20 Minutes Till Dawn" | Our title from the record; no "dawn" count in the name |
| All 13 character names and designs (Shana, Diamond, Scarlett, Hina, Spark, Lilith, Abby, Yuki, Luna, Dasher, Hastur, Raven, Katana) | Our names and `h_*`/`s_*` bodies; section 5 A powers kept as mechanics |
| Eldritch monster roster and names (Tentacle Monster, Squid, Lamprey, Eyebat, Elder, Spawner, Winged Terror, Reaper, Shoggoth, Hastur, Yog, Shub-Niggurath) | Section 5 replacements |
| Existing mythos names (Cthulhu-style): Shoggoth, Hastur, Yog, Shub-Niggurath | Never used; replaced above |
| The three maps and their exact enemy timing | Style kept as rules; ours are new settings with new tables (`library/prompts.json` record) |
| Weapon list as a list (Revolver, Shotgun, Grenade Launcher, Magic Bow, Batgun, Watering Gun, Crossbow, Salvo Knife, Flame Cannon, Dual SMGs and the rest) | Our own gun names; generic kinds (pistol, scatter gun, lobber) may stay |
| Upgrade tree names and tome names (Dragon Egg, Ghost Friend, Magic Lens, Electro Mage, Holy Arts, Power Shot etc.) | Our own names for the same stat effects |
| Rune names (Power, Alacrity, Aftershock, Glass Cannon, Cadence etc.) | Our own names |
| The art style (anime cast, eyes in darkness) | PS1 low-poly with our models |
| Music and sounds | Our `music_walk`, `ambience dungeon` etc. |

Not-allowed list for a building agent: no original names above, no cast designs, no map layouts or enemy time tables copied
as a table, no tome or rune list copied, no story, no music.

## 8. Match against what we already have

Base it would run on: the **block sandbox** holds all combat, AI, XP, achievements and the HUD, but it is first person
with 1 m blocks; the **walking sim** has `cam.offset` for top-down but no combat. Neither is a top-down shooter, so
nearly everything needs the sandbox's creature AI moved onto a flat top-down field with a mouse-aim camera (the project's
`cam.offset` top-down option exists, no record uses it, and mouse look stops with `"fp": false`).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed top-down view | `cam.offset` straight above (walking sim, unused) | 40 | Needs aim on the ground plane |
| M2 Vision radius | fog and sky colour in PS1 renderer | 30 | Fog distance as a small circle; eyes-only beyond needs new glow-eye parts |
| M3 Map shapes (infinite, rectangle, corridor) | endless chunks `worldgen.cpp`; fixed level boxes | 60 | Endless world for Forest; box walls for the other two |
| M4 Eight-direction walk | `game.cpp _move` | 80 | Speed values only |
| M5 Walk speed while shooting | none | 20 | Slow factor while fire held |
| M6 Character size | model scale on actors | 30 | Scale plus capsule size |
| M7 Pillars and walls | boxes solid in fixed levels | 80 | Place `pillar` models |
| M8 Mouse aim and fire | first-person aim and bow (`bow.cpp`) | 20 | Cursor to ground ray, then shoot toward it |
| M9 Ammo and reload | bow uses 1 arrow per shot, no magazine | 15 | Magazine and reload timer |
| M10 Fire rate, damage, projectiles, spread | `bow.cpp` arrow speed/damage by draw | 30 | Per-weapon data, fan of shots |
| M11 Piercing | bow hits first creature only | 15 | Pass-through flag |
| M12 Bounce | none | 0 | Rebound of bolt on enemy |
| M13 Bullet size and speed | arrow speed 12-38 | 30 | Size stat |
| M14 Burn | `burns_in_daylight` damage over time | 40 | Same tick, timed 3 s, stacking |
| M15 Freeze | none | 0 | Hold creature 1.5 s |
| M16 Curse | none | 0 | Delayed 200% hit |
| M17 Lightning | none | 0 | Strike nearby on event |
| M18 Dodge | armour cuts a share, not a chance | 15 | Roll per hit |
| M19 Knockback of enemies | creature knockback 5 m/s (`creatures.cpp hurt`) | 70 | Tune and trigger on level-up |
| M20 Summons | taming pet follows and fights (`_pet`) | 35 | Timed summons with own stats, not tamed |
| M21 Character abilities (13) | none | 5 | Per-character script table |
| M22 Weapon evolution at level 20 | none | 0 | Weapon swap with pick of 3 |
| M23 Obstacle touch damage | `harms` blocks (3 per 0.6 s) | 50 | A touch-damage prop |
| M24 XP orbs | `survival.cpp` xp orbs from kills | 60 | Orbs from small kills, pickup radius stat |
| M25 Level curve | level L needs 10 + 5L | 70 | Data change of formula |
| M26 Level-up pick of 5 | none | 5 | Pause and 5-card UI |
| M27 Upgrade trees (25, 100 upgrades) | none | 0 | Data tree plus stat engine |
| M28 Reroll | none | 0 | Button and rule |
| M29 Elite chest | village chest loot | 30 | Drop chest with upgrade |
| M30 Tomes | none | 0 | Boss reward pick of 3 |
| M31 Max HP in hits | player health 20 hearts | 60 | Fewer hearts, hit counts 1 |
| M32 Holy Shield and Soul Heart | none | 0 | Regenerating one-hit buffer |
| M33 Souls and meta unlocks | achievements file only | 15 | Persistent currency and unlock list |
| M34 Runes | none | 0 | 24-entry perk screen |
| M35 Timed run | day clock exists, no timer | 30 | Run timer and dawn win |
| M36 Spawn sessions | `_try_spawn` ring and caps | 45 | Replace with table timer |
| M37 Darkness 15 steps | none | 0 | Modifier list as data |
| M38 Boss fence | none | 5 | Fence box, 60 s |
| M39 Hidden boss from trees | none | 0 | Counter plus end boss |
| M40 Win and lose | game over missing; death bundle | 20 | Dawn win, HP 0 lose |
| M41 HUD (hearts, ammo, XP bar, timer) | hearts and xp bar in sandbox | 55 | Add ammo and timer |
| M42 Menus: loadout, map and mode picker | main menu NEW GAME only | 20 | Loadout screen |
| M43 Saving meta progress | `user://` JSON files | 55 | Same store |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Tentacle swarm | hostile `zombie` walks to 1.1 m, hits | 55 | Top-down, caps up to 600 (cap is 8-12) |
| E2 Squid swarm | same | 55 | Same, new model `crab` |
| E3 Pumpkin swarm | same | 55 | Same, `mushroom_walker` |
| E4 Ghost fast fragile | hostile speed 2.6 (`giant_beetle`) | 60 | Speed and health data |
| E5 Sploder | `area` + `self_destruct` attack | 55 | Add trigger on hit and near |
| E6 Big Sploder | same | 50 | Scaled data |
| E7 Lurker | ranged, keeps 6-11 m, bolt at 16 m/s | 75 | Slow the bolt; data |
| E8 Lamprey flier | only the dragon flies | 25 | Small flyer swarm |
| E9 Eyebat homing | bolts do not home | 40 | Add steering to bolt |
| E10 Witch fast melee | hostile data | 60 | Speed data |
| E11 Cultist volley | `attacks` ranged, one bolt | 50 | Fan of 3, homing |
| E12 Spawnling | slime | 60 | Data and spawn |
| E13 Mysterious tree | none | 10 | Dormant then chase on trigger |
| L1 Elder | hostile heavy | 55 | Health data |
| L2 Spawner | none (no creature spawns creatures) | 20 | Spawn attack |
| L3 Winged Terror | hostile `wyrm` | 50 | Health data |
| B1 Dash boss | `slam` windup + shove | 40 | Dash with locked direction |
| B2 Beam boss | `volley` fan of bolts | 40 | Rotating beams, warning lines |
| B3 Veil wraith | unknown pattern | 20 | Builder defines |
| B4 Dash and shoot | `volley` + windup | 35 | Dash then pause shoot, add spawn |
| B5 Charge and spawn | none | 25 | Spawn on charge end |
| B6 Hidden boss | none | 5 | New |
| D1 Spawn sessions | `_try_spawn` | 45 | Table-driven |
| D2 Darkness scaling | none | 0 | Modifier data |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Three maps | `worldgen` and fixed levels | 50 | Three records |
| F2 Map unlock chain | `next` and levels.json | 40 | Unlock file |
| F3 Three modes | none | 10 | Mode flag in record |
| F4 13 characters | `h_*`, `s_*` bodies | 40 | Bodies exist, powers do not |
| F5 13 weapons | `bow`, sword items only | 15 | Weapon data table |
| F6 Dark tone art | `rock_face`, `mud`, graves | 60 | Enough ruins and graveyard props |
| F7 Sound set | `shoot`, `explosion`, `hurt` ids | 70 | Reuse ids |
| F8 Achievements | `achievements.cpp` | 80 | New list, new stats |
| F9 Streamer reactions | `REACTS` | 90 | As is |
| F10 Title, loading | `_menu`, `_loading_screen` | 85 | As is |
| F11 Auto-player | `sandbox_bot.cpp` fights or flees | 25 | Top-down kiting, pick upgrades |
| F12 Base for the genre | none | 15 | New "top-down shooter" base |

**Counts:** 43 mechanics, 24 AI things, 12 features = 79 rows. At 80 or more: 5 (M4, M7, F8, F9, F10 = 5 of 79, 6%).

## 9. To build (everything under 80)

### Code
1. **Top-down shooter base**: ground-plane mouse aim, magazine, reload, ammo bar, shot fan, pierce, bounce, status effects (F12 15, M1 40, M8 20, M9 15, M10 30, M11 15, M12 0, M14 40, M15 0, M16 0, M17 0).
2. **Combat on a flat field with big crowds**: creature caps up to 600, spawn table timer and Darkness modifiers (E1-E4 55, D1 45, D2 0, M36 45, M37 0).
3. **Level-up pick of 5 and the upgrade tree engine** (M26 5, M27 0, M28 0, M22 0, M25 70).
4. **Runs and meta**: souls, runes, loadout screen, characters with powers, modes (M33 15, M34 0, M42 20, M21 5, F3 10, F4 40).
5. **Boss pieces**: fence, dash with locked direction, rotating beams, spawn-on-charge, tomes (B1-B5 25-40, M38 5, M30 0).
6. **Sploder rules, homing bolt, spawner, flyer swarm** (E5 55, E9 40, M2 20, E8 25).
7. **Safety buffers and dodge** (M18 15, M32 0).
8. **Summons** (M20 35).
9. **Hidden boss and tree wake rule** (E13 10, B6 5, M39 0).
10. **Auto-player for top-down kiting and upgrade picks** (F11 25).

### Model / art
- Eye-glow parts for monsters seen only as eyes in darkness (M2 30).
- New models: none strictly (all replacements named exist); `hover_mine` large and retinted.
- picture wanted: top-down view of the player circle of light with eyes in the dark, for the fog effect.

## 10. Not verified

- Looked up on the 20minutestilldawn wiki.gg site: enemies page, Forest, Temple, Pumpkin Patch, Characters, Runes,
  Upgrades, Tomes, Darkness, Experience, Stats, Weapons, and the pages for Sploder, Lurker, Lamprey, Witch, Eyebat,
  Cultist, Elder, Mysterious Tree, Tentacle and Ghost Monster, Big Sploder, Spawnling, Spawner, Winged Terror,
  Reaper, Yog, Shub-Niggurath, Shoggoth; Wikipedia for release and modes.
- Still from memory or unconfirmed: speed values and contact damage of all enemies; Hastur boss pattern; hidden
  boss identity; boss barrier shrinking (the wiki says it does not shrink, a search snippet said it does); whether
  the camera zooms; ammo "active reload"; mid-run saving; Squid Monster and Pumpkin Monster behaviour (assumed same
  as Tentacle Monster); weapon list is partial (10 of the 13 weapons seen with numbers; the wiki's own count
  of 44 weapons likely includes evolutions); character starting weapons and speeds.
- Wiki numbers disagree in places (Spawner 6 or 10 Spawnlings; Shoggoth endless start); the Temple page's Mysterious
  Tree listing differs from the Forest page.
- Rated against `WHAT_WE_HAVE.md` only; no code read.
- Trademark-like behaviour: the tree-wake and hidden-boss rule is signature; kept as mechanic, flagged for owner.
