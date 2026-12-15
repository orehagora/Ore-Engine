# Breakdown: Half-Life (1998, single player, the first game)

Facts come from the open-source game code on Valve's GitHub (ammo, clip, weapon give counts, monster behaviour), Wikipedia, and a difficulty-settings page on the Combine OverWiki (health and damage by difficulty). Items marked (memory) were not found.
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A first-person shooter told with no cutscenes: you walk through one continuous research complex from the inside, while a disaster rolls out around you through scripted events you see in-world. Fights come from three groups (alien animals, mutated people, soldiers) that each need a different tactic, mixed with simple physical puzzles (crates, valves, switches) and platform jumps. What cannot go: one unbroken first-person view with no loading cut-away to a cinematic, short scripted set pieces, enemy types with distinct counters, and a hub of save anywhere (quick save).

## 2. Mechanics

**Camera and movement**
- **View**: first person; mouse look; no cut to third person.
- **Movement**: walk, run, crouch, jump; crouch-jump gets over higher ledges; a late "long jump" module (looked up) gives a long forward jump when you crouch first. Speeds (memory): about 320 units/s run, about 200 crouched; the walk key halves it.
- **Ladders and water**: climbing ladders; swimming with a breath limit of 12 s before drowning damage (memory).
- **Pushing**: crates can be pushed and broken; no true physics beyond pushable props.
- **Fall damage**: a drop over about 5 m hurts (memory).

**Combat (weapons)** (clip and carry numbers read from the game code; damage from memory unless marked)
- **Crowbar**: melee, no ammo; about 10 damage a hit (memory); breaks crates.
- **9mm pistol**: clip 17, reserve 250 (shared with the submachine gun); 8 damage (memory).
- **.357 revolver**: clip 6, reserve 36; about 40 damage (memory).
- **9mm submachine gun**: clip 50, reserve 250; 5 damage a bullet (memory); a secondary grenade launcher with up to 10 grenades.
- **Shotgun**: clip 8, reserve 125; spread pellets, about 6 each, double barrel fires 2 shells (memory).
- **Crossbow**: clip 5, reserve 50; a bolt that sticks and can be fired through a zoom (memory); high damage at range.
- **Rocket launcher**: clip 1, reserve 5; laser-guided rocket (steer with the laser dot).
- **Gauss (tau) gun**: uses a separate cell reserve of 100; hold secondary to charge up to a strong shot that can bounce off steep walls.
- **Egon (gluon) gun**: shares the 100 cell reserve; a continuous beam, drains it fast.
- **Hornet gun**: ammo regenerates, 8 max; shots track targets.
- **Hand grenade**: carry 10; thrown, timed fuse.
- **Satchel charge**: carry 5; thrown then detonated by hand.
- **Laser trip mine**: carry 5; placed on a wall, explodes when its beam is crossed.
- **Snark**: carry 15; a small living bomb thrown that hunts the nearest target.
- **Weapon slots and pickups**: weapons come in 7 slots; a gun found on a corpse gives its default magazine (pistol 17, SMG 25, shotgun 12, crossbow 5, gauss and egon 20 cells, grenades 5).
- **Crates and breakables**: break with weapons; drop ammo and medkits.

**Health and suit**
- **Health**: 100 maximum; health kits give 15 at normal (looked up: 15 easy, 15 normal, 10 hard); wall health charger 50/40/25 by difficulty.
- **Armour (suit battery)**: 100 maximum; battery pickup 15/15/10; wall suit charger 75/50/35; armour absorbs part of each hit (memory: 80% of damage until it is gone).
- **Hazards**: electrified water, radiation, toxic slime, fire, explosive barrels; damage over time while in the hazard.
- **Death**: the screen fades; you reload the last save; there are no lives.
- **Difficulty**: three levels that change enemy health and damage (looked up in section 5 numbers).

**Saving and UI**
- **Save**: quick save and quick load keys; auto-save on chapter start and some set points.
- **HUD**: health number, armour number, ammo, a damage-direction indicator, a flashlight battery meter, a suit voice that announces damage types (memory).
- **Flashlight**: a battery that drains; also a night-vision-like light.

**Scripted set pieces and logic**
- **Scripted sequences**: scientists and guards act out scenes in front of you (memory).
- **Puzzles**: valves, switches, button panels, crates to stack, vents to crawl through, platforms with timed moves.
- **Level transitions**: change-level triggers carry the player, their items and nearby allies to the next map.

## 3. Themes and features

- A secret research complex that suffers a catastrophic accident; tone is tense and quiet with sudden action.
- Zones: office and test labs, a transit rail, a waste tunnel, an alien-infested processing plant, a surface battle, an alien border world at the end.
- Three enemy families: wild alien animals, enslaved or mutated workers, human strike soldiers.
- Allies: scientists and armed guards who open doors or heal you.
- Also a first-person train ride, a boss in a gas chamber, and a vehicle section in the middle.
- Modes: single player campaign only (the retail game); two side stories exist as expansions (looked up).

## 4. Level layout and count

- Style: one continuous complex split into chapters (19 in the base game, memory); a chapter is a chain of loaded maps with small hubs, tight corridors broken by large rooms, and vertical shafts. The player is always shown a way on by a lit door, scripted event or sign.
- Pacing: slow first chapters (no weapon but a crowbar), more guns each chapter, a mid-game stretch of heavy alien combat, then a long run of soldier fights, then the final world with low gravity jumps and a boss.
- Gates: key cards, power switches and puzzles open the way; no optional branches except secrets.
- Run length: about 10 to 14 hours (memory).
- Counts (our version): 12 to 15 maps in our own order; recorded as style and rules only; never a copy of any map.

## 5. Everything with AI

Health numbers are from the Combine OverWiki difficulty page (easy / medium / hard). Damage per hit in the same order.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small leaping parasite | Health 10/10/20; bite 5/10/10; wanders, then leaps at the player in an arc; clings by landing on head; a baby version has a quarter of the health. | **Pouncer** [`rat`, retinted] |
| E2 | Mutated worker (shambler) | Health 50/50/100; slow walk; claw 10/20/20, double claw 25/40/40; drops a parasite on death at some health. | **Bound shambler** [`wrapped_shambler`] |
| E3 | Spitting beast | Health 40/40/120; spits an acid blob at range (10/10/15) and 15/25/25 on a bite; 35 on a whip; eats corpses. | **Spit gator** [`sewer_gator`] |
| E4 | Three-legged sonic hound | Health 20/20/30; forms a ring with packmates; builds up a wave that does 10/15/15 within a radius; bigger damage with more hounds. | **Pulse puff** [`spore_puff`] |
| E5 | Enslaved alien worker | Health 30/30/60; zaps with a bolt (10/10/15) or revives dead allies; can charge a big zap. | **Spark goblin** [`goblin`] |
| E6 | Heavy alien soldier | Health 60/90/120; fires a stinger gun (4/5/8) with bursts; or a swing for 10/20/20. | **Hulking brute** [`orc_brute`] |
| E7 | Floating psychic alien | Health 60/60/100; floats, throws energy balls (15/25/35) and a small zap (3/4/5); can lift objects. | **Seeing orb** [`floating_eye`] |
| E8 | Wall tentacle / ceiling mouth | Health 10; sticks on ceiling; catches and lifts the player (looked up health only). | **Ceiling maw** [`carnivorous_plant`] |
| E9 | Water leech | Health 2; swims toward the player in water; bite 2. | **Eel** [`fish`] |
| E10 | Water monster | Health 200/200/400; bite 20/35/50; chases swimmers fast. | **Marsh wyrm** [`wyrm`] |
| E11 | Thrown hunter bug | Health 2; damage 10 and 5; hunts the nearest enemy; explodes when it dies. | **Gnawer** [`bat`] |
| E12 | Giant armoured monster | Health 800/800/1000; flame jets 3/5/5 per tick, club strike 10/30/30, stomp 50/100/100 in a radius; immune to small arms. | **Slab giant** [`stone_golem`] |
| E13 | Spider boss (gonarch-type) | Attack 1 at 50/60/70, attack 2 at 100/120/160 in radius 250; spawns small parasites. | **Brood queen** [`spider_queen`] |
| E14 | Final floating boss | Health 800/800/1000; attack 30/30/50; phases: teleport, energy balls, then crystals vulnerable; a shield absorbs hits until crystals fall. | **Giant gargoyle** [`gargoyle`, scaled up] |
| E15 | Strike soldier | Health 50/50/80; rifle burst 5/10/10 (3 pellets at easy); throws grenades at cover; flanks; calls for help with radio calls; shotgun and grenade-launcher variants. | **Patrol drone-soldier** [`robot_guard`] |
| E16 | Female assassin | Health 30/50/50; attack 5/5/8; flips, rolls, drops grenades; ambush from shadows. | **Shade knight** [`knight_enemy`] |
| E17 | Turret (wall and floor) | Health 50/50/60; damage 8/10/10; fixed, turns to track; mini turret 40/40/50 health, 5/5/8; sentry 40/40/50, 3/4/5 (looked up). | **Wall gun** [`turret`] |
| E18 | Attack helicopter | Health 150/250/400; attack 8/10/10; circles, strafes, drops. | **Gunship saucer** [`tiny_ufo`, enlarged] |
| E19 | Scientist (ally) | Health about 20 (memory); opens doors, heals the player 5 a use (memory); flees when scared; follows the player. | **Lab worker** [`h_civilian`] |
| E20 | Security guard (ally) | Health about 35 (memory); follows, shoots the same targets; opens locked doors. | **Gate warden** [`h_soldier`] |
| E21 | Other animals (rats, birds, cockroaches, flies) | Scenery that wanders, no damage. | **Rats and birds** [`rat`, `bird`] |
| P1 | Player (physicist in a hazard suit) | Not AI; replacement: **lab climber** (new model: orange-and-white hazard suit with a sealed head). | new model |

## 6. Goals and achievements

- Goal: reach the end of the complex and defeat the last boss. Lose: death resets you to the last save.
- Achievements (our words): first crowbar kill; first gun; open the first door; collect the suit; defeat the first alien; reach the train; finish chapter 3; use quick-save; pick up every weapon kind; hit a monster with a thrown bomb; kill an enemy with a tripmine; kill an enemy with a charged shot; heal with a wall charger; save a friendly worker; destroy a gunship; defeat the heavy giant; swim past the water beast; reach the alien world; defeat the final boss; finish on hard difficulty.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the physicist hero, the lab, the company and place names | New names (prompt record) |
| The disaster story and chapter titles | A different accident story of our own |
| Alien and human enemy names and looks (headcrab, vortigaunt, gargantua, etc.) | Section 5 models and new names |
| The weapon names and shapes (crowbar, tau gun, gluon gun, hive gun, snark) | Our own names: bar, beam cannon, etc. (section 9) |
| The map layouts and set pieces | New maps from style, rules and counts in section 4 |
| Music, suit voice, scientist voices | Our own sounds |
| Hazard suit design | New suit |

Not-allowed list for a building agent: no original map, no chapter names, no character names, no suit voice lines, no weapon names copied, no copied monster shapes.

## 8. Match against what we already have

Base: the block sandbox for fighting (first person, melee, bow, health bar, armour, creature AI), the walking sim for fixed levels. Neither is both.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view | sandbox first person | 90 | In use |
| M2 Run, crouch, jump, long jump | sandbox walk, jump; no crouch | 30 | Add crouch and long jump |
| M3 Ladders | sandbox ladder block | 70 | Ladder rule exists |
| M4 Swimming with breath limit | sandbox flowing water; no breath | 15 | Add breath and drowning |
| M5 Pushable crates | none (no physics) | 5 | Push objects |
| M6 Crowbar melee | sandbox melee 0.45 s | 65 | Retune damage; break crates |
| M7 Pistol and SMG | none (bow only) | 20 | Hitscan guns |
| M8 Shotgun, magnum | none | 10 | Spread and big hit |
| M9 Crossbow | sandbox bow (draw and gravity) | 40 | Sticky bolt, zoom |
| M10 Rocket with laser | none | 5 | Guided projectile |
| M11 Charge gun and beam gun | none | 0 | New |
| M12 Thrown bombs, satchel, mine, living bomb | none; `bomb` prop | 10 | Throwables and blast |
| M13 Weapon slots and ammo counts | hotbar, no ammo counter | 30 | Ammo HUD |
| M14 Health 100 and healing items | sandbox health 20, food | 25 | Rescale; kit pickups |
| M15 Armour battery | sandbox armour suit | 55 | Make it a battery number |
| M16 Wall chargers | none | 10 | Use button on wall |
| M17 Hazards (toxic, radiation, shock) | lava `harms` | 45 | More harm kinds and suit |
| M18 Death and quick-load | sandbox death bundle | 25 | Load last save |
| M19 Quick save | sandbox saves every 60 s | 40 | Save key |
| M20 Flashlight | torches | 25 | Battery light |
| M21 Scripted sequences | none | 0 | Event scripting |
| M22 Puzzles: switches, valves, buttons | `lever`, `pressure_plate` props; walking sim lids/levers | 35 | Link triggers to doors |
| M23 Map change with carried inventory | `next` chain, no carry | 30 | Carry state |
| M24 Difficulty levels | `tune.json` | 35 | Per-level multipliers |
| M25 HUD (health, armour, ammo, damage indicator) | sandbox HUD | 50 | Add armour number, ammo, indicator |
| M26 Allies that help | tamed pet | 30 | Follow and open doors |
| M27 Breakables that drop items | sandbox mining, drops | 40 | Break a prop for drops |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Pouncer | creatures hostile; no leap | 30 | Add leap attack; `rat` finished |
| E2 Shambler | `zombie`-like hostile | 75 | Data tune; `wrapped_shambler` finished |
| E3 Spitter | ranged creature (bolt 16 m/s) | 60 | Bolt as acid; `sewer_gator` finished |
| E4 Pulse hound | none | 15 | Pack area attack |
| E5 Worker alien | ranged | 35 | Heal ally ability |
| E6 Brute | hostile | 50 | New attacks |
| E7 Floating psychic | flyer set but only dragon flies | 20 | Flyer AI |
| E8 Ceiling maw | none | 5 | Grab and lift |
| E9 Leech | none | 10 | Water AI |
| E10 Water beast | none | 5 | Water AI |
| E11 Gnawer | none | 15 | Seeker thrown |
| E12 Giant | boss code (slam, volley) | 40 | Flame and stomp |
| E13 Brood queen | spider_queen model | 15 | Spawner boss |
| E14 Final boss | dragon (phases none) | 15 | Phases and shield |
| E15 Soldier | ranged creature | 35 | Flank, grenades, calls |
| E16 Assassin | none | 15 | Leaps and roll |
| E17 Turrets | none (creatures only) | 25 | Fixed shooter |
| E18 Helicopter | dragon dive and breath | 25 | Strafe pattern |
| E19 Scientist | villager | 40 | Heal and follow |
| E20 Guard | pet | 40 | Follow and shoot |
| E21 Background animals | passive wander | 90 | In use |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Continuous complex with chapters | fixed level chain | 25 | Indoor maps, `next` chain |
| F2 Indoor corridors and rooms | none (smooth sheet; no buildings with insides) | 15 | Level editor placed pieces; sandbox huts |
| F3 Level pieces (labs, vents, rails, doors) | `scifi_corridor_wall`, `scifi_door_frame`, `airlock_door`, `pipe_run`, `computer_console` | 80 | Reuse |
| F4 Enemy models | `rat` 92, `wrapped_shambler` 91, `sewer_gator` 91, `spore_puff` 91, `goblin` 91, `orc_brute` 91, `floating_eye` 95, `wyrm` 92, `stone_golem` 91, `spider_queen` 92, `gargoyle` 91, `robot_guard` 92, `knight_enemy` 92, `turret` 92, `tiny_ufo` 92, `bat` 91, `fish` 91 | 90 | Reuse |
| F5 Pickups (ammo, medkit, battery) | `ammo_box` 92, `medkit` 93, `battery_cell` 92 | 90 | Reuse |
| F6 Train ride | `mine_cart_rail` | 5 | A moving platform |
| F7 Vehicle section | none | 0 | New |
| F8 Boss arenas | none | 10 | Rooms |
| F9 Player model | none (first person, hand only) | 40 | Hand model; body unneeded |
| F10 Sound set | 54 sounds incl. shoot, explosion, boss roar | 55 | Add alert and suit voice |

Counts: mechanics 27 + AI 21 + features 10 = 58 rows; at 80 or more: 7 of 58 (12%).

## 9. To build (everything under 80)

**Code**
1. Hitscan and projectile gun set with ammo, slots and HUD (M7-M13, M25).
2. Indoor maps with doors, switches, triggers and scripted sequences (F1, F2, M21, M22, M23).
3. Enemy AI additions: leap, pack pulse, flyer, wall grab, water AI, soldier tactics, turrets (E1, E4-E11, E15-E18).
4. Boss behaviours: giant, queen, final boss phases, helicopter (E12-E14, E18).
5. Hazards, chargers, breath, flashlight, quick-load (M4, M14-M18, M20).
6. Ally follow and help (E19, E20, M26).

**Model / art**
- Lab climber suit (P1); gun models for the weapon list (our own looks).
- picture wanted: a first-person hallway at 276 x 191 with a door, a wall charger and an enemy.
- Our own suit voice lines and sounds.

## 10. Not verified

- Looked up: Valve's GitHub game code (clip sizes, carry limits, default pickups, headcrab behaviour, parasite damage rules); Wikipedia (1998 release, enemy list, the long-jump module, expansions; page cut at 100,000 characters); Combine OverWiki difficulty page (monster health and damage, healthkit, battery and charger values, turret and helicopter numbers).
- From memory: crowbar, pistol, magnum, SMG, shotgun, crossbow damage numbers; crouched run speed; breath limit; fall damage; armour absorption rate; scientist and guard health and heal amount; chapter count (19); run length.
- Not available: StrategyWiki, Fandom, and another wiki's skill page all refused automated reads.
- Owner call: the alien animals' behaviours (a parasite that leaps at your head, a sonic ring pack) are the game's signature; behaviour kept, look and name changed.
- Our project: only `WHAT_WE_HAVE.md` read.
