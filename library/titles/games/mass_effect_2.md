# Breakdown: Mass Effect 2 (2010, single-player campaign)

Facts looked up on Wikipedia (Mass Effect 2, Suicide Mission pages), the Fextralife ME2 wiki, a BioWare-blog summary found through search, and search-result summaries (Engadget, TrueAchievements, rpgsite). Anything not confirmed is marked "(memory)".
Edition: the base 2010 game (PC/360); Legendary Edition changes and the sequel's features (ME3 multiplayer, class powers added later) are left out.

## 1. Core idea

A third-person, cover-based shooter wrapped around a squad-collecting story. You walk a hub ship, pick a mission from a galaxy map, drop into a linear fight-through level with 2 AI squad mates, use guns plus cooldown powers, and talk to people between fights. Cannot be removed: over-the-shoulder gunplay with cover, regenerating shield then health, cooldown powers on every character, a recruited squad whose loyalty changes how the final mission ends, and conversation choices that matter.

## 2. Mechanics

**Camera and view**
- **Over-the-shoulder third person**: the camera sits behind Shepard's shoulder; aim zooms in. Wikipedia confirms the view; shoulder swap exists (memory).
- **Cover**: stick to waist-high objects, pop up to fire or blind-fire, vault and slide between pieces. Emphasised by the design; no numbers published.
- **Squad command**: up to 2 squad members come along; you order them to a spot and to use a power.

**Movement**
- **Run, sprint, roll-in-cover**: sprint with no stamina limit (memory); no jump. Sprint drops aim.

**Combat**
- **Weapons**: 6 weapon types (assault rifle, sniper rifle, submachine gun, shotgun, heavy pistol, heavy weapon) [Fextralife]. Weapons use finite ammo blocks and must be reloaded; the game has 19 weapons [Wikipedia, developer figure]. Reload replaced overheating from the first game: spent ammo blocks are picked up and shared by all weapons (memory).
- **Powers**: each has 4 ranks that cost 1, 2, 3, 4 points (10 for a full power) [Wikipedia]; no resource cost, only a cooldown shared across powers [Wikipedia]. Up to 4 powers per squad mate [Fextralife]. Evolving at rank 4 gives a choice of two upgrades (memory).
- **Classes**: 6 classes: Soldier, Engineer, Adept, Infiltrator, Sentinel, Vanguard [Wikipedia, Fextralife].
- **Defence layers**: enemies have health, shields, armor, barriers, or mixes; barriers mostly on bosses [Wikipedia]. Damage drains the outer layer first, then health [Fextralife]. Armor cuts damage by a percentage that depends on the kind [Fextralife]. Tech-style powers hurt shields and machines, biotic-style powers hurt barriers and organic health, armor needs raw gun damage (memory).
- **Regeneration**: shield, then health, both regenerate after a short pause out of fire [Wikipedia]. Shepard's base health is 200 and shield 250 by default (Fextralife; shown for scale, tuning differs per class, memory).
- **Special ammo and melee**: special ammo types are unlocked and change damage to one defence type (memory); melee is a single quick hit (memory).

**Resources and crafting**
- **Research and money**: minerals are scanned from planets and spent on upgrades in a research terminal; credits buy weapons and armor parts (memory).
- **Planet scanning**: a probe-and-reticle minigame guided by an oscilloscope-style readout; critics called it slow [Wikipedia]. Probes are limited and fuel for the ship is spent travelling (memory).

**World rules**
- **Galaxy map hub**: the map is the overworld; the ship is the base; each system is a mission or a scan target [Wikipedia].
- **Paragon / Renegade**: two meters rise with kind or hard choices; some dialogue lines need a minimum; interrupts during scenes give points [Fextralife].
- **Dialogue wheel**: radial choices left (friendly) and right (blunt) [memory].

**Survival, time and saving**
- **No hunger or day clock**. Death reloads the last checkpoint/save (memory).
- **Loyalty**: 12 squad mates have one loyalty mission each; 10 are in a fixed order, 2 more (two DLC-era recruits) come with their own [Fextralife]. Loyalty unlocks the 4th power, an outfit, and changes the final mission [Fextralife].
- **Suicide mission (final)**: who lives depends on ship upgrades, loyalty, and who is given which job [Wikipedia]. Endings run from all survive to all die, Shepard included [Wikipedia]. Without the cannon upgrade, one of a group of four squad mates dies [rpgsite summary].
- **Save and import**: one save per play; import of a previous game's save changes small story facts (memory).

**UI**
- **HUD**: shield/health bars at the corner, weapon and ammo, power wheel opened by a pause that freezes the fight, a crosshair, squad icons [Wikipedia, rest memory].

## 3. Themes and features

- Space opera in a crowded, cynical galaxy: a team assembled for a near-impossible raid.
- Hub-ship life: walk decks, talk to crew between missions, upgrade.
- Four to five location moods: neon alien city, derelict ship, desert-planet outpost, enemy base, bug-ridden hive.
- Moral choices with visible loyalty consequences, optional romance (not needed here).
- DLC packs (2010-2011): Lair of the Shadow Broker, Arrival, Kasumi, Overlord [Wikipedia]; excluded.

## 4. Level layout and count

- **Mission style**: linear levels with arena-sized fights joined by corridors, 15-25 minutes each (memory). Enemies arrive in waves of 2-3 groups per arena; cover pieces are placed to be shot over.
- **Counts**: story missions about 10-12, recruit missions 10, loyalty missions 12 [Fextralife], plus many small side missions (counts memory). Planet scanning targets: dozens (memory).
- **Hub**: one ship of 4-5 decks with rooms of talkers; plus 3-4 hub cities visited at fixed points (memory).
- **Order and gates**: opening mission, recruit squad in any order, loyalty missions after the squad member is on board, a point-of-no-return before the final mission, and a ship upgrade requirement that gates survival.
- **Run length**: 25-40 hours with side content (memory); the main path far shorter.
- Never copy: specific planets, maps, set pieces. Record as "wave arena with 3 cover rows", "ambush hallway", "vehicle/hover sequence" (memory).

## 5. Everything with AI

Defence class: L = light (a shield and health only), M = shield + health + some armor, H = armor plus barrier plus heavy health (bosses).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Mercenary gunmen (assault rifle, shotgun, pistol) from several gangs | Take cover, fire in bursts, peek and blind-fire; advance when others suppress; flank by moving to open side; class L-M; some drop ammo blocks | **Rustbolt gunner** [`skeleton_warrior` retinted rust-red]: bony archer with a bolt-thrower; uses cover |
| E2 | Mercenary heavies (heavy weapon / shotgun rushers) | Slow, armored, charge when you hit their cover, sustained fire; class M-H | **Rampart brute** [`orc_brute`]: hunched slate-grey brute carrying a plate door and bolt-gun |
| E3 | Mercenary snipers | Stay far, laser-sight line, one big shot with a tell; class L | **Ledge goblin** [`goblin`] with a long sling tube; red-dot mark before a shot |
| E4 | Mercenary biotic / tech specialists | Cast a power at you or buff allies; throw barrier or pull you out of cover; class M | **Kindle wisp** [`fire_sprite`]: floating flame that shields allies and flings sparks |
| E5 | Fast regenerating melee + gun raiders | Rush in packs, fast, regenerate health when not hit; class M | **Gristle runner** [`alien_crawler`]: packs of 3 that heal when you stop hitting them |
| E6 | Large armored brawlers (tank role) | Slow, high armor and health, charge you if you leave cover; class H | **Bellyguard** [`armoured_ogre`] |
| E7 | Hostile machines: foot units (shield-heavy) | Advance in groups, shields over health, fall to power that strips shields; class M | **Plate sentry** [`robot_guard`] in a dull olive |
| E8 | Hostile machines: drones | Fly, fire small bolts, explode or short out when shot; class L | **Hum drone** [`security_drone`] |
| E9 | Hostile machines: big walkers (boss-like mechs) | Heavy gun and missiles, armor, weak spot at the back; class H | **Stilt walker** [`mech_walker`] |
| E10 | Turrets | Fixed, shoots along an arc, can be hacked or destroyed; class M | **Eight-sided cannon** [`turret`] |
| E11 | Swarmers (bug-like mass infantry fodder) | Rush to melee, no cover use, die fast; class L | **Fidget swarm** [`wrapped_shambler` retinted bone]: bound figures that sprint |
| E12 | Exploding variant of the swarmer | Runs at you and bursts, area damage, can chain | **Puff bomb** [`spore_puff`]: round puffball that bursts in a 3 m cloud |
| E13 | Flying hive soldiers (armor + barrier, hovering) | Float and shoot, drop when barrier gone, stun grenades; class M-H | **Wasp lancer** [`wasp_swarm`] |
| E14 | Possessed-trooper boss pattern (summoned by a big voice) | Boss pattern: a controlled elite with barrier and armor, powers on cooldowns, sends adds; class H | **Hushveil** [`wraith`] |
| E15 | Giant hive boss (barrier + armor, several phases) | Slow tank, summoned adds, area stomp, exposed weak spot | **Rootfather** (new model): tree-like colossus with crystal bark |
| E16 | Human-shaped final boss (several sections, many stages) | Waves of adds + hit the weak point; shields; memory on phase count | **Gantry crab** [`crab` x3] |
| A1 | Squad mates (2 along, 12 recruitable, each with unique powers) | Obey move orders, use power on command, take cover on their own, can fall (downed, revive); loyalty unlocks 4th power | **Wanderer crew** (people bodies from `h_*` kit: `h_rookie`, `h_hunter`, `h_marine`, `h_healer`, `h_fighter`, `h_mage` etc.) |
| A2 | Hub crew and shopkeepers | Stand and talk, branching lines, some sell | `h_builder`, `h_farmer`, `s_cosy` as talkers; shop panel |

## 6. Goals and achievements

- **Win**: build a team, survive the final raid; the quality of the ending depends on loyalty, ship upgrades and role choices.
- **Lose**: Shepard's health gone: restart at the checkpoint; the final mission can kill the whole team.
- **Achievement kinds**: finish the first mission; recruit every squad mate; win each loyalty mission; finish with all alive; reach each class' top power rank; use each power kind; kill with each weapon type; kill N enemies with a headshot; reach each meter's top; scan N planets; collect N of a mineral; take a cover-only fight without damage; use a combo (strip, then hit); spend all research; fit every ship upgrade; finish on the highest difficulty; try a second class; use every dialogue interrupt; revive a squad mate N times.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Mass Effect", Shepard, the squad, crew, villains and every named alien race | Own setting: a station crew with own names (`h_*` presets); races become creatures in section 5 |
| The galaxy map and every planet, ship and station | A star-chart panel with our own made-up systems; own ship |
| The suicide mission's order and its final raid | A final raid we write, with our own roles and rules (counts only kept) |
| Weapons, powers, upgrades lists | Our own named guns and powers; generic words only (rifle, shotgun, overload) |
| Dialogue, loyalty missions, romances, story, music | New writing, new music |
| Mission layouts and set pieces | New arenas built from level pieces |

**Not allowed for a building agent**: the 12 recruitables, their names, backgrounds and loyalty stories; every named race, ship, faction, planet; the exact weapon and power lists; the final-mission structure beyond "survival from loyalty, ship upgrades and roles"; Paragon/Renegade names (use our own).

## 8. Match against what we already have

**Base**: neither base fits. Third person and level layout live in the walking sim, with no combat; all combat lives in the first-person block sandbox. So a cover shooter needs combat moved onto third person (WHAT_WE_HAVE section 0).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Over-the-shoulder camera | Third-person follow camera, fixed offset | 30 | Offset to the shoulder, mouse turning, aim zoom; combat is not there |
| M2 Cover | Nothing | 0 | Cover markers, stick, peek, blind fire |
| M3 Hitscan / projectile guns | `bow.cpp` arrows, creature bolts | 35 | Fast projectile, fire rate, spread; sandbox only |
| M4 Reload, ammo blocks | Bow uses 1 arrow per shot, no reload | 15 | Magazine and reload time |
| M5 Weapon types (6) | Melee, bow | 10 | Per-type tables as data |
| M6 Powers with cooldown | Data attacks with a wait (`every`) on creatures | 25 | Player-side power wheel, per-power cooldown, shared global cooldown |
| M7 Classes (6) | None | 0 | Class data sets starting powers |
| M8 Shield, then health, regenerating | Health only, 20 points, heart regen from hunger | 25 | Add shield layer with delayed regen |
| M9 Armor % | Armour slot, 4% a point | 55 | Per-enemy armor; data tuning |
| M10 Barrier layer | None | 0 | Third layer on bosses |
| M11 Squad of 2 with orders | Tamed pets follow and fight | 25 | Add orders, powers, revive |
| M12 Loyalty and final mission | Achievements counters | 5 | Loyalty value per mate, final raid check |
| M13 Dialogue wheel, Paragon/Renegade | No dialogue boxes | 0 | Dialogue panel (we have no speech system) |
| M14 Planet scan, hub map | Fixed level + HUD text | 5 | Star-chart minigame |
| M15 Research and upgrades | Crafting (47 recipes) | 25 | Research terminal using crafting UI |
| M16 Save and checkpoint | Sandbox save per record | 45 | Mission checkpoints |
| M17 Death and reload | KNOCKED OUT, bundle | 40 | Reload at checkpoint instead |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Gunmen with cover | `ranged` AI backs off, never takes cover | 30 | Cover use, bursts, flank |
| E2 Heavy charger | `hostile` + armor numbers | 45 | Charge when player not in cover |
| E3 Sniper | `ranged` with `range` far | 40 | Laser tell, one big shot |
| E4 Specialist casters | Data attacks | 35 | Power list per enemy |
| E5 Regenerating raiders | None | 20 | Regen trait |
| E6 Tank | `hostile` high health | 50 | Armor and charge |
| E7 Machines on foot | `hostile` + model | 45 | Shield layer needed |
| E8 Drones | `flyer` motion exists, only dragon flies | 25 | Free flyers |
| E9 Big walker | `boss` code unused | 35 | Weak spot |
| E10 Turret | `turret` model, static | 40 | Arc fire |
| E11 Swarmer | `hostile` rushers | 60 | Pack counts |
| E12 Exploding swarmer | Boomer area attack | 70 | `shape: area`, `self_destruct` |
| E13 Flying soldiers | Dragon flies only | 20 | Hover and fire |
| E14 Possessed elite | `boss` code | 30 | Powers and adds |
| E15 Giant boss | `boss` code | 30 | Phase, adds |
| E16 Final boss | `boss` code | 25 | Phases |
| A1 Squad mates | Pets | 25 | Orders, powers |
| A2 Hub talkers | Villager walks | 30 | Talk panel |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Linear mission levels | Fixed level of `items` | 45 | Needs enemy spawn points and arena pieces |
| F2 Arena fight pacing | None | 10 | Waves |
| F3 Hub ship | Fixed level | 30 | A walkable hub with panels |
| F4 Mission select map | Level chain `next` | 15 | Selection panel |
| F5 Final mission with roles | None | 0 | Roles and death check |
| F6 Level pieces (sci-fi) | `scifi_corridor_wall`, `airlock_door`, `reactor_core` etc. | 80 | Reuse pieces |
| F7 PS1 sci-fi look | PS1 renderer, `scifi_panel` texture | 75 | Textures and glow |
| F8 Music and sounds | `shoot`, `hit`, `explosion`, `magic_cast`, two music loops | 55 | More music |
| F9 HUD bars | Sandbox bars | 45 | Shield and ammo |
| F10 Achievements | Per-base list, data | 80 | New list; some counters need code |

Counts: mechanics 17 rows, AI 18, features 10 = 45. At 80 or more: 2 of 45 (4%).

## 9. To build (everything under 80)

### Code
1. **Third-person combat in one game** (M1 30, M3 35, M8 25, M17 40; every E and A row).
2. **Cover and cover-using AI** (M2 0, E1 30).
3. **Reload and weapon types** (M4 15, M5 10).
4. **Cooldown powers and classes** (M6 25, M7 0, M10 0).
5. **Squad AI with orders** (M11 25, A1 25).
6. **Shield layer and armor kinds** (M8 25, M9 55).
7. **Mission checkpoints and arena waves** (M16 45, F1 45, F2 10).
8. **Loyalty and final-raid roles** (M12 5, F5 0).
9. **Dialogue panel** (M13 0, A2 30).
10. **Flying enemies and weak-spot bosses** (E8 25, E13 20, E9 35, E14-16).

### Model / art
1. New model: Rootfather (E15). picture wanted: tree-like colossus for the hive boss.
2. Shoulder-fire, reload, cover, melee clips for the player and squad.
3. Retints for E1, E7, E11.
4. Sci-fi hub ship interior (F3).

## 10. Not verified

- Looked up: Wikipedia (Mass Effect 2) for classes 6, squad 2, power ranks 4 with cost 1/2/3/4, 19 weapons, regenerating shield and health, barriers on bosses, scanning, endings; Fextralife for 12 loyalty missions, 6 weapon types, 6 classes, 200 health / 250 shield default, Paragon/Renegade; search summaries of rpgsite and TrueAchievements for the survival rules.
- From memory: reload system details, cooldown length, sprint, jump absence, shoulder swap, mission counts and times, level count, side missions, hub cities, run length, boss phase counts, special ammo, class power details.
- Not read: cover numbers, armor percentages, enemy health tables (no source answered).
- Unsure in our code: the unused `boss` behaviour counted as code only; sandbox only combat.
- Owner decision: the signature "possessed elite" boss gimmick and the "team survival depends on loyalty" ending are trademark mechanics kept as behaviour, new look.
