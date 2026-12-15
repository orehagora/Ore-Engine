# Breakdown: Dead Space (2008, the first game, single player; the remake, the sequels and the multiplayer of Dead Space 2 are not covered)

Facts looked up on Wikipedia (the 2008 game, Necromorphs, Dead Space 2 for difficulty names), PC Gamer / GamesRadar / TheGamer
search summaries for weapon places, and Lore Fortress for the enemy list. Fandom and GameFAQs refused or were skipped.
Our side from `library/titles/WHAT_WE_HAVE.md`. "(memory)" = not confirmed.

## 1. Core idea

Survival horror in a dead mining spaceship. A lone engineer in a rigged suit walks from room to room, over the shoulder
camera, with scarce ammunition and no safe corner. The monsters do not die from a body shot: you have to cut their limbs
off ("strategic dismemberment"). Menus and bars live on the character and in the world, so looking at the inventory does
not pause the game. Cannot be removed: over-the-shoulder camera, limb-targeting combat, scarce ammo, a ship of rooms that
you pass through and re-pass, ambushes from vents and ceilings, and the two suit powers (slow a target, grab and throw objects).

## 2. Mechanics

### Camera and view
- **Over-the-shoulder third person**: the body is always visible; aiming is a laser dot from a held tool; the camera sits behind the right shoulder (looked up: character always visible).
- **No traditional HUD**: health meter on the suit's spine, the oxygen supply on the back in airless areas, a holographic inventory that opens in the world without pausing (looked up).
- **Objective line**: a glowing path line to the next goal on demand (looked up).

### Movement
- **Walk, run (memory)**: heavy engineer body, slow turn; stomp crates and enemies (looked up).
- **Zero gravity**: some rooms have no gravity; the player jumps between walls and ceilings and some enemies do too; puzzles use it (looked up).
- **Vacuum**: in airless areas oxygen drains; refill from tanks (looked up).
- **Interact**: open doors, tram, lifts; read logs on screen (memory).

### Combat
- **Dismemberment**: cut limbs, heads or growths; body shots do little because they do not rely on normal vitals (looked up).
- **Weapons**: seven weapons in the first game: Plasma Cutter, Pulse Rifle, Ripper, Flamethrower, Contact Beam, Line Gun, Force Gun (looked up; the first is found in the opening level, the others later from found blueprints). Plasma Cutter can fire in a straight line rotated horizontal or vertical (looked up).
- **Melee and stomp**: punch smaller enemies, stomp them and crates (looked up).
- **Stasis**: a module that briefly slows a target; recharges at stations (looked up; duration and charge count memory).
- **Kinesis**: lift, pull and throw objects, including dismembered limbs and canisters (looked up).
- **Enemy tactics**: some change tactics or spawn new enemies when killed or hurt (looked up).

### Resources and crafting
- **Ammo is scarce**; found in lockers and dropped by enemies (looked up).
- **Healing items and slot inventory**: items in slots (looked up).
- **Bench**: workbenches upgrade weapons and the suit using power nodes found in the ship (looked up nodes in general; counts memory).
- **Store**: vending machines buy and sell with in-game credits (looked up).
- **Blueprints** for weapons found in levels (looked up).

### World rules, time, saving and UI
- **Ship as hub of chapters**: the ship is explored by chapters connected by a tram; backtracking (memory).
- **Save points** at stations, no free save (memory).
- **Difficulty**: easy, medium, hard (memory); beating the game unlocks a harder level, a new outfit, and New Game Plus keeping gear (looked up for the unlocks, memory for the names).
- **Logs and audio diaries**: story text delivered through found recordings (looked up as "logs").

## 3. Themes and features

- A derelict industrial ship: cargo, medical, crew quarters, hydroponics, engineering, tram stations.
- Mining tools reused as weapons; no military arsenal (looked up).
- Horror tone: darkness, flicker, sound from the vents, sudden jump scares.
- A mind-affecting alien object and a cult motive behind the outbreak (story; not copied).
- Modes: single campaign, New Game Plus.

## 4. Level layout and count

- **Count**: 12 chapters in one connected ship (memory). Each chapter is a chain of 6-15 rooms and corridors with one or two
  big set pieces (memory).
- **Layout style**: a hub tram connecting 6-8 decks; each deck is a loop with locked doors that open after a power or key
  objective; a tool is given first, then enemies that need its use. Re-visits with new enemies.
- **Pacing**: fight-light early; a stalking monster in the middle; a depressurised outside section; a long boss gauntlet at the end.
- **Gates**: doors need power, a card, or the right tool; some rooms need zero-g or vacuum handling.
- **Run length**: about 10-12 hours the first time (memory).
- Layout recorded as style, not copied.

## 5. Everything with AI

Health class: light = 1-2 limbs, medium = a few limbs and ammo, heavy = long fight, boss = a long bar.
Replacement models come from WHAT_WE_HAVE and look nothing like the originals.

### Regular enemies (the first game only)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Slasher (most common; blades for arms; Enhanced = tougher, dark) | Slow reaction, walks at you, wide slashes with both arms; in groups dangerous; cut arms or legs to stop; medium health. | **Rustback** [`wrapped_shambler`, retinted grey]. |
| E2 | Leaper | Jumps long distances using its tail blade, scuttles on walls and ceilings, stabs; low target. | **Spring beetle** [`giant_beetle`]. |
| E3 | Lurker | Small, clings to walls and ceilings, fires bone barbs from three tendrils; made from infants (not to copy). | **Pin gnat** [`fire_sprite`] retinted grey: hangs on walls and flicks three needles. |
| E4 | Infector | Pins a corpse and turns it into a new monster; appears mostly in scripted places. | **Seeder spore** [`spore_puff`] that burrows into a fallen husk. |
| E5 | Pregnant | Slow, scythe arms, a sac on its belly full of small monsters; shooting the sac frees them; target the limbs instead. | **Brood walker** [`spider_queen`, scaled x0.6]: round body with glowing sacs. |
| E6 | Swarmer | Tiny, in large numbers, latches onto the victim. | **Latch bugs** [`wasp_swarm`]. |
| E7 | Exploder | Slow clumsy; explosive growth on one arm; runs at you and bursts; shoot the growth off to throw it back. | **Pop sack** (new model): slumped bag-body with a bloated glowing boil. |
| E8 | Brute | Large armoured front, charges and crushes; weak at the soft joints behind; crippled it fires explosive blobs. | **Plateback** [`armoured_ogre`]. |
| E9 | Guardian and its Pods | A rooted wall creature that whips tentacles at anything near and spits pods which fire projectiles. | **Wall bloom** [`carnivorous_plant`] on a wall with pods. |
| E10 | Hunter | One unkillable-looking regenerating stalker that chases you across the ship, can be trapped in a freezer, regrows limbs; heavy health. | **Mender** (new model): tall pale limb-heavy walker that regrows what is cut. |
| E11 | Drag tentacle | Grabs from a hole and drags you down a corridor unless you shoot its stalk. | **Pit lasher** [`snake`, huge]. |

### Bosses

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Leviathan | Huge shapeless mass in the cargo; you fight its tentacle limbs and glowing weak points; poison from other monsters hurts it. | **Gorge Mass** [`sand_worm`, scaled x6]. |
| B2 | Slug on the hull | A huge creature clamped to blast doors; you use the ship's cannons against it. | **Hull leech** (new model): huge flat sucker. |
| B3 | Hive Mind | Last boss: huge commander; many tentacles; weak points to shoot; spawns smaller monsters. | **Nest Mother** [`floating_eye`, scaled x6]. |

Left out because they are not in this edition or are not confirmed: Twitcher, Divider, Spitter, Crawler, Wheezer (see 10).

### Others
| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Crew survivors (logs, voices) | Non-fighting; talk only through radio and found logs. | **Radio voices**, no models. |

## 6. Goals and achievements

Reach the end of the ship and escape; die when health empties; checkpoint load.

Achievement kinds: finish the game; finish with one gun; finish on the hardest; kill a first monster; cut off a head; kill
with a thrown object; kill with an exploder; use stasis on a group; stomp 25 things; no-upgrade run; no-shop run; collect
all logs; find all nodes; fully upgrade a weapon; fully upgrade the suit; survive the stalker; defeat each boss; open a
secret room; use only melee for a chapter; finish under a time.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, ship name, planet, the engineer, the cult | New names and a new story |
| Necromorph and every creature name | Section 5 replacements |
| Plasma Cutter, Ripper, Line Gun etc. | New tool names with the same mechanics: **Slice beam**, **Saw disc**, etc. |
| RIG suit, Stasis, Kinesis | **Rig frame**, **Slow field**, **Grab hand** |
| The marker and its lore | Removed |
| Specific rooms, chapters and set pieces | New layout in the same style |
| Audio logs and story, music | New |

Not allowed: copying creature shapes, names, the suit look, the ship map, the music or the story.

## 8. Match against what we already have

Base: block sandbox is closest (first-person combat, hearts, hostile AI); it has no third person and no limb system.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Over-shoulder camera | walking-sim follow camera | 25 | Shoulder offset, aim, wall push-in |
| M2 Aimed ranged weapon with laser | `bow.cpp` | 30 | Hitscan or fast bolt in 3D, third person aim |
| M3 Dismemberment | none | 0 | Per-part health on kit actors |
| M4 Weapons (7) | bow, melee | 15 | New tools with ammo |
| M5 Stasis | none | 0 | Slow flag on a creature |
| M6 Kinesis | none | 0 | Pick up and throw props (no rigid bodies) |
| M7 Zero gravity | none | 0 | New physics |
| M8 Vacuum, oxygen | none | 10 | Meter like hunger |
| M9 Stomp and punch | melee | 30 | |
| M10 Scarce ammo and pickups | arrows/inventory | 55 | Items data |
| M11 Bench upgrades | repair/crafting | 25 | Node cost upgrade |
| M12 Store | trading | 30 | Currency and vending |
| M13 Diegetic HUD | sandbox HUD | 25 | Bars on a body |
| M14 Logs | none | 10 | Text pickups |
| M15 Save points | save | 40 | Station triggers |
| M16 Difficulty and NG+ | none | 5 | |
| M17 Objective line | bot A* map | 15 | Draw a path |
| M18 Doors with power | doors | 40 | Locked-by-switch |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 slasher | `zombie` hostile | 55 | Limb hits |
| E2 leaper | none (teleport, climb) | 25 | Leap |
| E3 wall shooter | `ranged`, `climb` | 45 | Wall and ceiling walking |
| E4 infector | none | 5 | |
| E5 pregnant | attacks, spawn | 30 | Burst spawns |
| E6 swarmer | wasp_swarm | 45 | Latch |
| E7 exploder | boomer | 55 | Area attack exists |
| E8 brute | hostile heavy | 50 | Armour front |
| E9 guardian | static turret | 35 | |
| E10 hunter | hostile | 30 | Regrow, freeze trap |
| E11 drag tentacle | none | 5 | |
| B1 leviathan | boss code | 15 | |
| B2 slug | none | 5 | |
| B3 hive mind | boss code | 20 | |
| A1 radio voices | none | 5 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 12 chapters of a ship | `next` chain | 25 | Hand-built levels |
| F2 Tram hub | none | 5 | |
| F3 Darkness and flicker | light levels | 40 | |
| F4 Interiors | block hut/ village | 30 | Block levels |
| F5 Horror audio | sound ids | 40 | |

Counts: 18 + 15 + 5 = 38. At 80 or more: 0 of 38 (0%).

## 9. To build (everything under 80)

### Code
1. Third-person over-shoulder base with aimed weapons (M1, M2, M4).
2. Per-limb health and dismemberment (M3, E1-E3, E5-E9).
3. Slow-field and grab-and-throw (M5, M6).
4. Wall, ceiling and leap movement for monsters (E2, E3).
5. Zero-g and vacuum areas (M7, M8).
6. Boss patterns (B1-B3), Hunter regrow (E10).
7. Log pickups, difficulty tiers, bench (M11-M16).

### Model / art
- New models: Mender, Pop sack, Hull leech.
- picture wanted: an interior set (metal corridors) with lights.

## 10. Not verified

Looked up: Wikipedia, Lore Fortress, GamesRadar and others via search summaries. Still memory: chapter count 12, difficulty
names, walk/run feel, stasis duration, save rules, run time, enemy health values. Edition uncertainty: Twitcher, Divider,
Wheezer are left out because sources disagreed on whether they are in the first game; Spitter and Crawler were reported as
later. The Hunter, Leviathan and Slug are signature monsters: owner to decide. Not read: our code.
