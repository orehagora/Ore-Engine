# Breakdown: Alien Swarm (2010, 1-4 player co-op, solo play fills the squad with AI)

Looked up 28 Nov 2026: Wikipedia (class, loadout, mission shape), and the public Alien Swarm SDK source on GitHub (archived copy of the shipped game code: alien health, damage, speed, director, marine skill, friendly fire and AI-marine numbers). A search summary gave the campaign shape. Fandom, Giant Bomb, StrategyWiki and the Valve dev wiki refused or were skipped. Where a number comes from the SDK code it is in Source map units (an "unit" below; roughly 2 cm, memory) and in code defaults; weapon damage lives in game data files that are not in the SDK, so those are marked (memory) or "not found". The SDK also holds code for items and creatures the 2010 release may not have used; those are flagged "SDK only". Anything marked (memory) is listed in section 10.
Our side comes only from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A squad of up to four space marines is dropped into a derelict colony or station and fights through it in one direction, seen from high above with the camera floating over the squad. Each marine shoots toward a mouse point; waves of cheap bugs arrive from every side, sometimes in a shrieking horde, and a few big special bugs force the team to switch tactics. Four jobs make the team: a leader who buffs, a heavy gunner, a medic and an engineer who welds doors, hacks locks and plants sentry guns. The mission is a chain of objectives (hack a door, weld a breach, kill an egg nest, reach the elevator) and the squad loses if every marine dies. Remove the overhead crowd fight, the four jobs, or the way a hidden "director" paces the bugs and it stops being this game. In solo play the other three squad slots are AI marines the player orders to follow or hold.

## 2. Mechanics

### Camera and view
- **Overhead follow camera**: a high angle looking down at the squad, fixed rotation, following the lead marine; the player sees about 15-20 m around (memory).
- **Mouse aim**: the marine always turns toward the mouse point on the ground and fires there; movement is on WASD independent of aim (twin-stick style).
- **Fog and dark rooms**: many rooms are dark; a flashlight on the gun, flares and a night-vision item light them. Night vision lasts 20 s (SDK default `asw_night_vision_duration`).
- **Death camera**: on a marine's death the game slows to 3.5% speed for 0.4 s with a camera move, holds 1.75 s (5 s for the local dead player).
- **Objective-update slow motion**: time scales to 0.2 while a new objective text plays.

### Movement
- **Walk**: marine base move speed 290 units a second plus 10 for each point of the agility skill.
- **Crouch**: AI marines toggle crouch while idle (chance 0.4); the player can crouch for lower exposure (memory).
- **Stumble**: a hit makes the marine stumble, at most once every 2.0 s; a heavy hit (big bug) knocks the marine down, at most once every 3.0 s.
- **No jump, no fall damage**: fall damage is off by default (`asw_marine_fall_damage` 0).
- **Rappel and elevators**: AI marines can rappel down set points; lifts and elevators are mission set pieces.
- **Jump jet and blink items**: a short jet jump (1.32 s) and a blink of up to 2000 units (30 s charge) exist in the code (SDK only, may be a later add).

### Combat
- **Two weapon slots plus one item slot**: each marine carries two guns and one tool; the loadout is picked before the mission.
- **Hitscan guns**: bullets hit at once up to 1500 units (pistol-class and the PDW stop at 400).
- **Weapon kinds**: assault rifle, prototype rifle, pistols, pump shotgun, assault shotgun, the officer's grenade-launching shotgun (7 pellets base, +2 damage per skill point), flamer, railgun (armour-piercing line shot, force 60), two machine pistols (PDW), autogun (auto-aim gatling), minigun with a barrel spin-up (spin 1.0 per s up, 0.4 per s down, fires above 0.75), sniper rifle, tesla cannon, chainsaw (no ammo, melee), mining laser, heal gun (SDK lists 40 charges base), flechette, grenade launcher, ricochet rifle (bounces a beam). 40 equipment pieces in all (Wikipedia). Per-gun damage not found (memory).
- **Reload**: base 1.4 s, minus 0.14 s per reloading skill point; a timed second press gives a fast reload when `asw_fast_reload_enabled` is on.
- **Marine kick**: a melee kick, 20 damage within 50 units, with a shove (force 200000 divided by distance, at most 10000); marines also have a melee skill of 30 damage +6 a point.
- **Grenades**: 80 damage, radius 280 +20 per point; freeze grenade radius 210, freezes 3.0 s (+0.3 per point); incendiary 80; cluster 80; flechette 10 per dart; hornet barrage 8 darts of 50 at 0.09 s gaps; smart bomb 32 shots at 0.09 s gaps (the last three SDK only).
- **Mines**: fire mine (1 use +0.5 per point, burns 10 s +5 per point) and laser tripwire mines; one tool holds a few.
- **Sentry guns**: a deployable turret in four flavours (machine gun, flamer, icer, cannon); the engineer's sentry skill scales build speed and power (1.0 base +0.25 a point); sentry friendly fire is 0.
- **Ammo bag and satchel**: the marine drops or gives ammo; an ammo bag shot while burning explodes for 150 in a 400-unit radius (burn limit 30 damage).
- **Friendly fire**: a marine's bullet hurts another marine. Scale is 1.0 at difficulty 5 and moves 0.2 a step; shots at one marine build an "absorption" that ramps up (build rate 0.25, decay 0.33). Mode 0 is "FF guard" (firing disabled 5 s after an incident).
- **Fire on a marine**: burn damage for 6, 8, 12 or 15 s on easy, normal, hard, insane; a marine ignites after 0.7 s of repeated burn damage.
- **Death protection**: a marine at more than 1 health cannot die from one hit.
- **Marine health**: 80 base +15 per health skill point (SDK skill defaults).
- **Healing**: medkit heals 50 (+5 a point), 4 uses (+1) for others and 2 (+0.5) for self; healing speed 25 per s (+8 a point); heal grenade 50 (+10); heal gun heals 5 per tick; stim pack slows the world to 0.35 for 6 s.
- **Xeno wounds and parasite**: a parasite infestation drains health unless a medic cures it (skill value 100 -25 a point, memory on meaning).
- **Skill points**: each marine has numbers for leadership (accuracy chance +0.03 a point, damage resistance +6% a point), vindicator, autogun, piercing (+0.20), healing, xeno wounds, drugs, hacking (speed 2.0 +0.1), scanner (range 600 +150), engineering welding (0.8 +0.5) and sentry, grenades, health, melee, reloading, agility, accuracy per gun.
- **Difficulty**: 5 skill levels (1-5; SDK queen code names easy, normal, hard, insane for 1-4 and gives 5 the insane value); alien health and alien damage each move 20% per mission-difficulty step away from 5 (floor of 1 damage). Friendly fire and burn time rise with it.
- **Objectives**: a mission is a chain of objectives (SDK files: kill aliens, kill eggs, kill goo, kill the queen, survive a countdown, escape, triggered, dummy).

### Items and resources
- **Experience and levels**: each mission pays experience; levelling unlocks guns and tools one by one (e.g. the railgun at level 7, PDW at 11, the incendiary sentry at 21, the chainsaw at 23; from a search summary).
- **Persistent stats and achievements**: kill counts, accuracy, damage dealt to teammates, and an achievement list.
- **Hacking**: a computer or door panel opens a small puzzle, a grid of wire tiles to connect; speed is the marine's hacking skill (2.0 base).
- **Welding**: the welder seals or cuts doors; a sealed door holds the bugs back; a marine welds at 0.8 base speed.
- **Doors**: doors have health; drones bash them if sealed (distance 60, nearest 40).
- **Scanner**: a motion scanner shows aliens within 600 units (+150 per skill point).
- **Ammo pickup and drops**: ammo crates in the level and ammo given between marines.
- **Mission rank**: a debrief gives a grade from time, kills, accuracy; a penalty is (friendly-fire damage times 2) plus damage taken.
- **Unlockable modes**: completing a mission at skill 2 or more unlocks carnage; skill 4 completes unlock uber and hardcore (SDK).
- **Chatter**: marines speak lines on events (idle special chance 25%, medic special heal chance 5%).

### World rules
- **Explosive barrels**: shoot a barrel and it blasts nearby bugs (and marines); radioactive barrels leave harm (SDK).
- **Fire**: flame projectiles and fire walls burn the ground and the bugs; bugs gib after burning.
- **Gibs**: dead drones gib (7.5% chance) or turn to ragdoll; below -20 health a non-burn kill gibs.
- **Spawners and eggs**: nest eggs spawn parasites when a marine nears; spawner entities release timed bug streams; "holdout" spawners run while a marine hacks.
- **Director**: see section 5 (pacing).
- **Mission end**: win when the escape objective is met with at least one marine alive (the SDK also has a `asw_campaign_death` option that removes dead marines from the roster between missions, off by default).

### Saving and UI
- **Campaign save**: a campaign is saved between missions (marine roster, level, equipment).
- **Briefing and loadout**: a screen to pick marines, guns and a tool; the marine portrait, name and bars show on the bottom.
- **HUD**: per-marine portrait and health bar, ammo count, tool use counter, objective list, scanner dial, a map of the level.
- **Voting and lobby**: pick a mission or campaign by vote (30 s), a difficulty switch for the leader only.

## 3. Themes and features

- A remote colony and orbital stations taken by a bug plague; corridors, labs, a reactor, sewers, a surface bridge, a landing bay.
- Military sci-fi tone: dark, sooty, red emergency lights, radio chatter, no humour in the menus.
- Co-op roles that interlock: no one marine can weld, heal and shoot best at once.
- Friendly fire with a heavy penalty: the squad must stand apart and hold fire lanes.
- Short missions (30-40 minutes each, memory) played in a campaign.
- Bonus missions and challenge modes (carnage, uber, hardcore) for repeat play.
- A map-making kit shipped with the game (SDK and level editor); the original began as a mod.
- Free to play; the look is a dark top-down shooter with strong lighting.

## 4. Level layout and count

- **Counts**: one official campaign of seven missions plus four bonus missions added later (search summary); the SDK also has bonus-mode flags.
- **Mission length**: about 20-40 minutes (memory).
- **Layout style**: a mostly linear run through rooms and corridors with a few two-way loops; one objective chain per mission; a safe start room, a mid-way fight with a locked door, a finale hold-out or escape.
- **Gates**: a door needs hacking (engineer) or cutting (welder), a barricade needs a key item, lifts need all marines inside.
- **Pacing**: the director sets peaks and rests; quiet rooms with stock, then a horde at a door.
- **Players**: 1 to 4 humans; empty slots are AI marines; 8 marines to pick from in 4 classes.
- **Campaign shape**: missions are chained; progress and experience carry over.
- **Mission tools**: map entity types for spawners, objectives, hack panels, buttons, doors, ammo drops, aliens at set positions and a rappel point.

## 5. Everything with AI

Numbers are from the SDK defaults, base difficulty (mission difficulty 5 means a factor of 1.0; each step changes health and damage 20%). Replacements keep the behaviour and become other things.

### Aliens

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Drone (the basic swarm bug) | Health 40 (never under 25), swipe 15 damage, starts melee at 100 units and hits at 60; accelerates fast, turns 32 degrees a step (64 while preparing, 8 while swiping), slows to 0.5 speed while attacking; optional zig-zag approach (length 144); bashes sealed doors; gibs 7.5% on death; also hordes of 9-14 | **Rust mite** [`giant_beetle`] |
| E2 | Uber drone | Same as a drone with 500 health, 0.5 speed (0.3 while attacking); rare, appears in uber mode and set spots | **Plate mite** [`scorpion`] enlarged |
| E3 | Jumper drone (leaping drone) | Drone-class; leaps at a marine from range; part of the queen's third wave | **Skitter crab** [`crab`] |
| E4 | Antlion-style drone | Drone variant that follows the same melee rules; SDK only | **Rust mite** variant [`giant_beetle`] |
| E5 | Shieldbug | Health 1000, swipe 25, knockdown force 500 with 300 lift; ram attack when 50-130 units away; goes into a defend stance, shielded from the front, when hurt and not at full health; screen shake on step; drops its guard at its rear | **Plate walker** [`mech_walker`] |
| E6 | Buzzer | Flying; health 30, bite 15 once every 1.5 s, poison blur 0.6 s on the marine (up to double with mission difficulty), flits in loops, stalls its engine when stunned, head shot flinch | **Dusk bat** [`bat`] |
| E7 | Parasite | Crawls or leaps onto a marine; health 10 (30 once it has grown); the infestation drains health until a medic cures it, and a marine who dies of it spawns four more; a defanged one hits for 15; comes out of eggs | **Clinger leech** [`slime`] small |
| E8 | Egg | Sits on walls or floor; releases a parasite when a marine comes close; can be shot or burned; SDK flag to respawn it | **Seed pod** (new model: knobby pod with a split top) |
| E9 | Ranger | Walks and spits at range; health 101.5; stays at a distance | **Spit goblin** [`goblin`] |
| E10 | Mortarbug | Slow bug that lobs a shell (speed 350, gravity 0.8) in an arc onto the marine's ground; touch damage 5; faces its target while it walks; health not found (memory) | **Mortar gator** [`sewer_gator`] |
| E11 | Harvester | Bulky bug that spawns small critters ("harvesites", at most 5 alive), touch damage 5; health not found (memory) | **Brood fungus walker** [`mushroom_walker`] |
| E12 | Shaman | Health 59.8; keeps away from the marines and heals other aliens: 4% of their maximum health per tick within 300 units, approach to 120, looks for patients within 800 | **Wisp mender** [`ghost`] |
| E13 | Boomer | SDK only: health 800, inflates (rate 6 per s) and bursts; damage and range from data (memory) | **Gas bloat** [`spore_puff`] enlarged |
| E14 | Swarm queen (boss) | Health 2500 / 3500 / 5000 / 6000 by difficulty (5 uses the insane value); claw slash 5 damage at 200 range (the damage looks scaled; memory), moving slash at 160-350, spit 10 damage in a 350-unit blast; retreats and summons waves at 80% (drones), 60% (buzzers), 40% (jumpers), 20% (shieldbugs) health | **Hive matron** [`spider_queen`] |
| E15 | Aliens of the director's horde | A horde is 9-14 of the horde class (drones) spawned 800-1500 units from the marines in batches of at most 10, 5 s apart | **Rust mite** swarm |
| E16 | Acid and goo pools (kill-goo objective) | Static; killed by burning to finish an objective | **Pit fungus** [`alien_plant`] |

### The pacing AI (the "director")

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| D1 | Intensity-driven spawner | Tracks how stressed the marines are; spawns while it is low, stops for a rest of 25-40 s once it peaks, keeps spawning 1-3 s after the peak; first spawn interval 5-7 s, each spawn shortens it by 5-10%, floor 1 s | new code, same numbers |
| D2 | Horde timer | A horde every 45-65 s while the director is spawning | new code |
| D3 | Spawn nodes | Picks candidate spots 800-1500 units away and out of marine sight (candidate list refreshed every 1.0 s); the alien path cost goes up where a marine can see (5) | new code |
| D4 | Wanderers | Single bugs roam the level between hordes | new code |

### AI marines (squad mates) and the other players

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| M1 | AI Officer marine | Follows the leader at a distance; shoots at the nearest alien in view with aim error 5-20 degrees that shrinks 10% per turn; follows slowly while in combat within 1200 units; turns to face its last enemy 5 s after losing it; idles by turning up to 40 degrees every 3-8 s | **Squad officer** [`h_soldier`] |
| M2 | AI Special Weapons marine | As above with the heavy guns and grenades; throws grenades at groups | **Squad gunner** [`h_marine`] |
| M3 | AI Medic marine | Heals a hurt marine in range (schedule: heal marine); gives a stim in a crisis; carries the heal gun | **Squad medic** [`h_healer`] |
| M4 | AI Tech marine | Hacks and welds on order, sets a sentry gun, can auto-hack nearby panels when allowed | **Squad tech** [`h_builder`] |
| M5 | Marine orders | The player orders each AI marine to follow or hold position; "give ammo" and "use area" orders exist | order UI new |
| M6 | AI defence of the leader | Marines shoot threats in front of the leader, back off when the leader moves away from a fight | new code |
| M7 | Human teammates (other players) | Human players steer a marine; for our version the other players are AI as above, picking marines by class so the team always has a medic and a tech | **Squad** as above |

## 6. Goals and achievements

- **Win**: complete every objective of the mission and get to the exit with a marine alive; finish all seven campaign missions.
- **Lose**: all marines dead, or a fail objective (a timer ends).
- **Side goals**: faster times, higher grades, no friendly fire, unlock every gun, finish at the hardest levels, carnage / uber / hardcore modes.

Achievement kinds (our words):
1. Finish the first mission.
2. Finish the whole campaign.
3. Finish a mission with no marine lost.
4. Finish with no friendly fire.
5. Kill a set count of bugs (100, 1000, 10000).
6. Kill the queen.
7. Kill a shieldbug with only a knife or kick.
8. Heal a set amount of damage as the medic.
9. Weld or hack a set count of doors and panels.
10. Place a set number of sentries that kill.
11. Reach a high level.
12. Finish on hardest difficulty.
13. Kill a horde with one grenade or barrel.
14. Cure a parasite infestation.
15. Win with a marine on 1 health.
16. Finish a mission under a time.
17. Unlock a mode (carnage, uber, hardcore).
18. Shoot no teammate in 25 kills.
19. Use every weapon kind.
20. Rescue a marine near death.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Alien Swarm", the "Swarm", the "marines" and eight named marines | Our own title, squad and eight names (names list) |
| The campaign "Jacob's Rest" and every mission, base and planet name | New mission names and map layouts (section 4 rules) |
| Alien names (drone, shieldbug, buzzer, parasite, ranger, mortarbug, harvester, shaman, boomer, queen) | Section 5 replacements |
| Weapon names and designs (vindicator, railgun, PDW, tesla cannon, mining laser, etc.) | Plain names and new models (e.g. "pump gun", "slug rail", "twin spray", "arc coil") |
| The four class names (Officer, Special Weapons, Medic, Tech) | Squad lead, heavy, medic, engineer |
| Mission scripts, hack puzzle art, UI art and all audio and chatter | Our own scripts, puzzle grid, art and sounds |
| Marine voices and portraits | Our own people kit characters |

Not allowed: no "Alien Swarm", "Jacob's Rest", "SynTek", "Timor Station", no weapon or alien names from the original, no copy of any mission map, no marine names, no chatter lines, no song or sound files.

## 8. Match against what we already have

Base it would run on: neither base fits. The **walking sim** gives a fixed level, a third-person camera with an offset and a goal; it has no combat or enemies. The **block sandbox** has guns-and-creatures (first person only), hearts, hostile AI, bolts and a bow. The best plan is the walking sim's level and top-down camera (`cam.offset` straight above) with the sandbox's creature code moved onto it. Everything scores at most 50 unless the behaviour is already in the base needed.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Overhead follow camera | `cam.offset` top-down | 55 | No look-ahead or bounds |
| M2 Mouse aim on the ground plane | none (no aim on the ground plane) | 10 | New aim ray to ground |
| M3 Fog and dark rooms with a flashlight | light level, torches, omni lights | 45 | Sandbox only; add a held light |
| M4 Death camera slow motion | KNOCKED OUT screen | 15 | Add time scale |
| M5 Objective-update slow motion | none | 0 | Time scale |
| M6 Walk speed and agility | mover speed | 80 | Data |
| M7 Crouch | none | 0 | New state |
| M8 Stumble and knockdown | knockback 6 m/s on player | 40 | Add timed intervals |
| M9 No fall damage | walking sim has none | 90 | Already true |
| M10 Rappel, elevators | none | 0 | Set pieces |
| M11 Jump jet, blink | none | 0 | Dash exists as a sound id only |
| M12 Two weapons plus a tool | 9-slot hotbar | 35 | Loadout screen new |
| M13 Hitscan guns with range | `bow.cpp` arrows (not hitscan) | 30 | Hitscan new |
| M14 Weapon kinds (20-odd) | bow only | 15 | Each gun is data plus code |
| M15 Reload and fast reload | none | 5 | New |
| M16 Marine kick | melee 0.45 s | 40 | Add shove |
| M17 Grenades (frag, freeze, fire, cluster, hornet, smart) | `boomer` blast (area, breaks blocks) | 25 | Thrown item and effects new |
| M18 Mines | none | 5 | Triggers new |
| M19 Sentry guns | `turret` (static ranged) | 35 | Deploy and hostile targets |
| M20 Ammo bag and satchel | arrows as items | 20 | Ammo giving new |
| M21 Friendly fire with absorption | bolts hurt only the player | 10 | Marine-vs-marine damage |
| M22 Fire on a marine | lava `harms` 3 per 0.6 s | 25 | Burning state new |
| M23 Death protection | none | 0 | Rule |
| M24 Marine health 80 plus skill | 20 health hearts | 40 | Data scale |
| M25 Healing items | food and health regeneration | 30 | Heal tools new |
| M26 Parasite infestation | none | 0 | Status effect |
| M27 Skill points per marine (14 kinds) | experience level counter | 15 | Per-marine table new |
| M28 Difficulty by 5 levels, 20% steps | none | 5 | Multipliers data |
| M29 Objective chain | `goal` reach, achievements | 20 | New objective types |
| M30 Experience and unlock by level | experience, no unlocks | 25 | Unlock table |
| M31 Persistent stats and achievements | `achievements.cpp` | 70 | Data lists |
| M32 Hacking puzzle | none | 0 | Mini game new |
| M33 Welding doors | none | 0 | Door states |
| M34 Door health | placed doors open and shut | 25 | Add health and weld state |
| M35 Scanner | compass | 20 | Radar new |
| M36 Mission grade | "RUNS" counter label | 15 | Debrief screen new |
| M37 Unlockable modes | none | 0 | Rule flags |
| M38 Marine chatter | sound ids only, no speech | 10 | Voice lines new |
| M39 Explosive barrels | `boomer` blast (creature only) | 30 | Prop that explodes |
| M40 Fire spread and fire walls | none | 0 | Effect new |
| M41 Gibs | puff only | 10 | Effect new |
| M42 Egg spawners and timed spawners | cave and day spawning (random) | 25 | Placed spawners new |
| M43 Mission end and loss | KNOCKED OUT then wake | 20 | Squad-wipe rule |
| M44 Campaign save between missions | `levels.json` chain | 50 | Roster save |
| M45 Briefing and loadout screen | main menu | 15 | New screen |
| M46 HUD per marine | sandbox HUD bars | 35 | Four portraits |
| M47 Voting and leader | none | 5 | Not needed (bots) |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Drone | `giant_beetle` hostile climber 10/2/2.6 | 50 | Data for health, speed, windup; door bashing new |
| E2 Uber drone | `scorpion` | 35 | Slow big variant |
| E3 Jumper drone | `crab` static | 25 | Leap attack new |
| E4 Antlion drone | `giant_beetle` | 40 | Data |
| E5 Shieldbug | `mech_walker` | 25 | Defend stance, ram, knockdown new |
| E6 Buzzer | `bat` flyer | 30 | Flyer AI exists only for the dragon |
| E7 Parasite | `slime` | 20 | Attach and infest new |
| E8 Egg | new model | 5 | Proximity spawn new |
| E9 Ranger | `goblin` with ranged data | 45 | Ranged AI exists |
| E10 Mortarbug | `sewer_gator` | 30 | Arc shell is like bolts with gravity 4 m/s2, needs aim at ground |
| E11 Harvester | `mushroom_walker` | 20 | Spawner creature new |
| E12 Shaman | `ghost` | 15 | Heal others new |
| E13 Boomer | `spore_puff` + `boomer` blast | 55 | Self-destruct and area exists |
| E14 Queen | `spider_queen` + boss code | 30 | Retreat and summon waves new |
| E15 Horde | creature groups [min, max] | 35 | Placed horde timing new |
| E16 Goo pools | `alien_plant` prop | 10 | Objective new |
| D1 Intensity director | spawning every 2 s with caps | 25 | Intensity measure new |
| D2 Horde timer | none | 10 | Timer |
| D3 Spawn nodes out of sight | spawn 18-32 m away | 40 | Add sight check |
| D4 Wanderers | wander | 50 | Data |
| M1 AI officer | pet code (follow, fight 10 m) | 35 | Pets only fight with melee |
| M2 AI gunner | none | 15 | Guns new |
| M3 AI medic | none | 10 | Heal order |
| M4 AI tech | sandbox bot builds huts | 15 | Welding and hacking new |
| M5 Marine orders | none (pets cannot sit) | 5 | Order UI |
| M6 AI defends the leader | pet follow | 30 | Add lane logic |
| M7 Other players as AI | sandbox bot (single) | 30 | Squad logic new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Seven-mission campaign | `next` chain of fixed levels | 40 | Levels need building |
| F2 Linear rooms and corridors | fixed level boxes and models | 40 | Door and objective pieces missing |
| F3 Locked doors and gates | placed doors | 25 | Weld and hack state |
| F4 Level pieces for stations | `scifi_corridor_wall`, `scifi_door_frame`, `airlock_door`, `cargo_container`, `reactor_core`, `computer_console` | 80 | Good kit |
| F5 PS1 look | PS1 renderer | 60 | Top-down shooter needs dark light and no shadows |
| F6 Sound | 54 ids incl. shoot, hit, explosion, enemy_alert | 60 | Needs bug sounds |
| F7 Auto-player | walking-sim bot | 10 | No combat |
| F8 Achievements | achievements list | 75 | Data |
| F9 Title menu | main menu | 90 | Data |

Counts: mechanics 47, AI things 16 + 4 + 7 = 27, features 9; total 83.
At 80 or more: 4 of 83 (4.8%): M6 (80), M9 (90), F4 (80), F9 (90).

## 9. To build (everything under 80)

Code:
1. **Third-person/top-down combat on fixed levels**: move the sandbox creature AI, hearts, bolts and a hitscan gun onto walking-sim levels with a mouse-aim ray to the ground. Lifts M1-M2, M13-M16, M21-M24, E1-E15.
2. **Squad AI**: marine bots with follow, hold, heal, give ammo, shoot with aim error, plus bots as the other players. Lifts M1-M7 (AI), M12, M25.
3. **Director**: intensity, rest and peak timing, horde batches and spawn spots out of sight. Lifts D1-D4, E15, M42.
4. **Tools and grenades**: a loadout system, grenades, mines, sentries, ammo bag, heal items. Lifts M12, M17-M20, M25.
5. **Door objects**: weld, hack mini game, door health, locked gates, objective chain types. Lifts M29, M32-M34, F2-F3.
6. **Special bug code**: shield stance and ram, leaping, infesting parasite, healing shaman, spawner harvester, queen waves. Lifts E3, E5, E7, E11-E14.
7. **Difficulty, skill table, friendly fire, burning, stumble**: multiplier data and states. Lifts M8, M21-M23, M27-M28.
8. **Fire, gibs, barrels, scanner, grade screen, loadout screen, HUD portraits, time-scale effects.** Lifts M3-M5, M35-M36, M39-M41, M45-M46.

Model / art:
- New models: **Seed pod** (egg), a gas bloat if `spore_puff` does not read as a boomer, a hive matron variation if `spider_queen` is too small.
- picture wanted: a top-down mission screenshot-style concept (dark corridor, four small marines, bug wave) for the camera and lighting.
- picture wanted: the hack grid puzzle screen.
- Weapon models (20 kinds) beyond `sword`, `bow` and `knife`: rifle, pump gun, flamer, rail, twin spray, sniper, chainsaw and so on.
- Four marine bodies with class kits (`h_soldier`, `h_marine`, `h_healer`, `h_builder`).

## 10. Not verified

Looked up (site names only): Wikipedia (four classes, two characters each, 40 equipment, one campaign, mission shape); the public Alien Swarm SDK source on GitHub (all alien health, damage, speed, range, queen health and wave points, shaman heal values, director timings and horde size, marine skill base and step values, friendly fire, burn times, kick, stumble, death protection, grenade, healing and reload numbers, AI marine aim error and follow values, difficulty step 0.2); a web-search summary (seven missions in the first campaign and four later bonus missions; unlock levels for the railgun, PDW, incendiary sentry, chainsaw). Fandom, Giant Bomb, StrategyWiki and the Valve dev wiki were not read.

Still from memory: every gun's damage, magazine size and fire rate; mortarbug and harvester health and damage; the exact meaning of "mission difficulty" versus skill levels 1-5 and which level matches which name; queen slash scaling; mission length; the size of the visible area; whether jump jet, blink, hornet barrage, smart bomb and the boomer were in the 2010 release (the SDK holds the code, release content unchecked); the crouch rule for the player; the exact marine names; the grade formula weights beyond the penalty; the default unit size.

Our project: all from WHAT_WE_HAVE; no code opened. Owner decisions flagged: the shield-stance bug, the infesting parasite and the egg-and-hive queen mirror a well-known film's creatures closely; mechanics are kept, looks and names changed.
