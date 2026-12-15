# Breakdown: Alone in the Dark (1992, single player, PC original; the later sequels and the 2024 remake are not covered)

Facts came from Wikipedia (article on the 1992 game) and one fan walkthrough page (cs.cmu.edu hosted); the search summary
also named Hardcore Gaming 101 and others, not opened. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.
Numbers not found are marked "(memory)".

## 1. Core idea

A haunted-house survival game seen through fixed camera angles: 3D figures walk over painted flat backgrounds, and the
view cuts to a new angle at every room edge. You pick one of two investigators and start in the attic of a mansion with
almost nothing. Fighting is possible but weak and ammo is scarce, so most of the game is searching furniture, pushing
things in front of doors and windows, carrying a limited weight of items, and working out which creature can be
killed, which must be dodged and which is stopped by a puzzle. The mansion opens up in stages and ends in caves under it.
Remove the fixed cameras, the scarce resources, or the "this thing cannot be killed, so think" encounters and it is a
different game.

## 2. Mechanics

**Camera and view**
- **Fixed camera angles**: each room has one or more preset views that switch as you cross a boundary; the figure is a 3D model over a flat picture. Averages about 250 polygons per character.
- **Tank-style movement (fixed camera)**: turn and walk forward/back relative to the body, not the screen (memory; the sources describe arrow keys with a held action key).

**Movement and actions**
- **Action menu (use item on)**: a menu picks the current action: fight, search, open, close, push; jump shows up only in the last stretch. You pick one, then press the action button to do it.
- **Search (inspect items)**: examine a piece of furniture or spot to find items, clues and sometimes hidden things.
- **Open and close (keys and doors)**: doors, cupboards, chests; some doors stay shut until a puzzle is done.
- **Push (level pieces)**: slide furniture (a wardrobe in front of a window, a chest over a trapdoor) to block entry or uncover something.
- **Climb, run, throw, drop, put**: walkthrough verbs; throwing a heavy object is used to break something; (the exact input for each is from memory).
- **Jump (jumping)**: only at the very end of the game.

**Combat**
- **Unarmed fighting (melee attacks)**: hold the action key and press direction keys: left/right punch, up/down kick. Most enemies can be beaten this way.
- **Melee weapons (melee attacks)**: knife, sabre (breaks after limited use), sword, a curved dagger; some enemies only die to one specific weapon.
- **Firearms and bow (shooting)**: revolver, rifle (reloaded with cartridges found in a cabinet), bow (three arrows). Ammo is scarce. Shooting does nothing to some enemies.
- **Unkillable or special-case enemies (new mechanic)**: some must be avoided, some are stopped by a puzzle, some die only to a certain item.

**Resources**
- **Health (healing items)**: a life meter (exact size, memory); healing by drinking a flask from a first-aid kit or eating a box of biscuits.
- **Inventory by weight**: capacity is a weight limit, not a slot count; dropped items stay in the world and can be picked up again; a heavy item may no longer fit after lighter ones are taken.
- **Key items (keys and doors)**: keys, books, a lantern, a record, an altar item; used on a target.

**World rules**
- **Gated openness (level flags)**: the attic and top floor are strictly ordered; finishing a puzzle at the end of the top floor opens the lower floors, which can be done in any order; one specific puzzle opens the linear caverns below.
- **Two outcomes (new mechanic)**: the bad ending if you are incapacitated (the villain takes you over); the good ending by burning the villain's tree with a lantern and escaping the collapsing caverns, then riding out in a car.

**Saving and UI**
- **Save and load**: the sources do not describe it (memory: save anywhere from a menu).
- **Inventory screen**: items are listed; the same action set applies to items (use, eat, drink, drop, put).

## 3. Themes and features

- Old haunted-mansion horror with an occult tone; attic, bedrooms, study, library, lobby, basement, then caves.
- Undead and cult-monster enemy mix, no humans except one ghost pirate foe; supernatural but not gory.
- Two playable investigators with the same house and the same puzzles (differences only in story reasons; any gameplay difference is from memory and not claimed).
- Set-piece rooms: a trapped corridor, a dancing-ghost room, a library with a chaser, a bathtub monster, a collapsing cave.
- Tension comes from silence, music stings and the fixed camera hiding what is in the next room.

## 4. Level layout and count

- **One building plus caves**: a single mansion of about 35 named areas from attic to final cavern in the walkthrough (the exact room count, memory; the guide gives at least 28 numbered areas).
- **Order**: attic, then top floor (strictly in order), then lobbies and lower floors (any order), then basement, then the cavern run (strictly in order).
- **Gates**: a puzzle at the end of the top floor opens the rest; one puzzle opens the caves.
- **Run length**: a few hours for a first play (memory).

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | The mansion attic: one cluttered interior room, the start | one room about 8 x 6 m with 2-3 camera angles (memory) | about 5-10 minutes (memory) | Fixed cameras, tank walking, search, push a chest and a wardrobe to block a trapdoor and a window, the first two monsters, the first weapon |
| 2 | Top floor of the mansion: bedrooms, a corridor, a bathroom, strictly in order | about 6-8 rooms (memory) | about 20-40 minutes (memory) | Locked doors, key items, the unkillable bathtub thing, the first healing items |
| 3 | Lower floors and lobbies: hall, dining room, library, kitchen, any order | about 12-15 rooms (memory) | about 40-80 minutes (memory) | Free order, weapon-only foes, the dancing-ghost room, thrown objects |
| 4 | The basement and cellars | about 4-6 rooms (memory) | about 15-30 minutes (memory) | Water monsters, the cellar spiders, the puzzle that opens the caves |
| 5 | The caverns under the house, strictly in order, and the final chamber | about 6-8 caves and passages (memory) | about 20-40 minutes (memory) | The worm chase, the cavern flyer, jump, the final villain and the collapse escape |

**Unit 1 for our build**: unit 1, a mansion attic interior room about 8 x 6 m with 2-3 fixed camera angles; about 5-10 minutes first time (memory).
- Layout is recorded as a style: connected rooms in a loop of floors with locked shortcuts and one-way set pieces. No room is to be copied.

## 5. Everything with AI

Health class: light = 2-4 punches, medium = 5-10, unkillable = cannot be harmed by normal attacks.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Walking dead (zombies) | Enter a room and walk straight at you; melee grab; killable by fists, knife or gun; medium health | **Dusk walker** [`zombie`] recoloured as pale sleep-walking servants, or `wrapped_shambler` |
| E2 | Winged flying monsters | Fly around a room; avoided by hugging walls; hurt on contact | **Wisp bat** [`bat`] |
| E3 | Falling spiders and a larger tunnel spider | Drop from ceilings in one room only; big one blocks a tunnel, fought or shot | **Cellar crawler** [`spider`], and `spider_queen` for the big one |
| E4 | Monster in the bathtub | Cannot be killed; strikes if you are close; ignore it | **Sump thing** [`snapping_clam`] sitting in a tub-sized basin |
| E5 | Dancing ghosts | Harmless unless touched; triggered by a record being played; do not touch | **Lamp ghost** [`ghost`] |
| E6 | Library chaser | Chases through a room; only one special weapon kills it | **Page beast** [`rat`] scaled up, vulnerable to one item |
| E7 | Pirate ghost | Cannot be shot; only a specific sword kills it | **Hollow sailor** [`ghost_pirate`] recoloured |
| E8 | Haunted armour | Lunges; destroyed by a thrown heavy object | **Hollow plate** [`haunted_armour`] |
| E9 | Giant worm | Chases through a passage; escape by running; no fight | **Burrow worm** [`sand_worm`] |
| E10 | Water monsters | Killing one summons more; avoid | **Mere imp** [`jellyfish`] |
| E11 | Cavern flying creature | Flies, shot or avoided | **Spark moth** [`fire_sprite`] |
| E12 | Fireball trap | Stopped by placing an item on an altar | **Brazier trap** (new model: carved altar with flame jets) |
| E13 | Chicken zombies, ghouls, a book monster | Small grabbing or biting foes in single rooms | **Rot hen** [`bird` tinted grey], **cellar ghoul** [`goblin`], **book maw** [`treasure_mimic`] |
| E14 | Final villain (pirate spirit in a tree) | Immobile; wears you down; killed only by fire on the tree; bad ending if you fall | **Root warden** [`carnivorous_plant`], larger |
| A1 | Ally / other | None | none |

## 6. Goals and achievements

Get out alive: cross the house, open the lower floors, reach the caves, burn the villain's tree, escape. Lose by being
incapacitated (bad ending).

- **Goal**: get out of the house alive through the caves under it.
- **Win**: the villain's tree is burnt and the collapsing caves escaped (good ending).
- **Lose**: health reaches zero (the bad ending).

**Unit 1 must-complete** (each one a check can tell is done):
- Push the chest over the attic trapdoor.
- Push the wardrobe in front of the attic window.
- Search the attic and pick up its weapon.
- Leave the attic through its door down to the top floor.

Achievements (our words): first search of furniture; first block pushed; first healing item used; first kill with fists;
first weapon found; first weapon broken; weapon-only enemy killed; unkillable thing avoided; room with falling things
passed; dancing room passed; top floor finished; lower floors opened; basement entered; caverns entered; end reached
alive; end reached with every healing item unused; end reached without firearms; fastest end under a set time; both
characters finished.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The two investigators, their story, the piano and the uncle | Two new investigators and a new reason to enter (`s_streamer` style bodies, new story text) |
| The mansion, its name, its room list and furniture puzzles | A different house with the same layout rules (new level data, `library/prompts.json`) |
| The pirate villain and the tree | Root warden (section 5 E14) |
| Cthulhu-mythos creatures (Deep Ones, Nightgaunts, Chthonians) | Section 5 replacements |
| The puzzle chain (wardrobe at window, chest over trapdoor, record, lantern on tree) | New puzzles of the same kinds: push, throw, drop item on target, light |
| The soundtrack, the car twist ending | New music (`assets/sounds`), new ending |

Not allowed for a building agent: the mansion name, character names, the Lovecraft creature names, the exact puzzle chain, any layout copy, the music, the zombie-driver twist.

## 8. Match against what we already have

Base: the block sandbox has combat, health, hunger, inventory and creature AI but is first person with no fixed camera; the walking sim has fixed levels, third person and a goal but no enemies, no inventory and no HUD bars (WHAT_WE_HAVE section 0). Neither fits a fixed-camera adventure as is.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed camera angles | Fixed camera zones: views, zones, cuts by trigger | 80 | Views per room as data; no painted backdrop (rescored from 10) |
| M2 Tank movement | Cams `"move": "tank"` (turn 180 deg/s, back 0.6) | 80 | Data (rescored from 30) |
| M3 Action menu | Adventure hotspots (look, take, use item on) | 50 | A verb selector with fight and push (rescored from 10) |
| M4 Search furniture | Adventure hotspots look and take | 70 | Furniture as hotspots (rescored from 40) |
| M5 Open and close | Level pieces `door`, `locked_door` | 80 | Data (rescored from 50) |
| M6 Push furniture | Level pieces `pushable` crate (1.6 m/s, presses plates) | 80 | Furniture models over the crate (rescored from 0) |
| M7 Unarmed fighting | Walking sim combat `hit` (F) | 50 | Punch and kick by direction (rescored from 40) |
| M8 Melee weapons with wear | sandbox swords with wear bar and break | 80 | Data tuning in `items.json` |
| M9 Firearms, bow and ammo | Guns base (sidearm, reload, ammo kinds) | 80 | Rifle and bow kinds as data (rescored from 50) |
| M10 Weapon-only kills | none (damage kinds absent) | 10 | New per-creature weakness rule |
| M11 Health meter and healing items | Combat health; `healing-items` | 80 | Flask and biscuits as data (rescored from 70) |
| M12 Weight inventory | 36-slot inventory | 20 | New weight rule |
| M13 Dropped items stay | sandbox drops | 60 | Items placed as world pickups |
| M14 Key items on targets | Level pieces keys and doors; adventure use item on | 80 | Data (rescored from 30) |
| M15 Throw object | Physics Q throws a carried body | 50 | Break a target on hit (rescored from 0) |
| M16 Gated floors | Flag doors, level flags, triggers | 80 | Data (rescored from 40) |
| M17 Two endings | Triggers `win`; results panel GAME OVER | 70 | A bad-ending scene on knock-out (rescored from 40) |
| M18 Save anywhere | Save slots rule `anywhere` | 80 | Data (rescored from 50) |
| M19 Climb | `_on_ladder` | 60 | Ladders only |
| M20 Jump (late) | jump exists | 90 | Gate it by area |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Walking dead | `zombie` placed by walking sim combat on a fixed level | 80 | Data (rescored from 70) |
| E2 Winged monsters | `bat` model, flyer motion; no flying AI except dragon | 30 | New flight behaviour |
| E3 Spiders | `spider` model, `climb` trait | 50 | Add drop-from-ceiling |
| E4 Bathtub monster | `snapping_clam` static | 40 | Static unkillable trait missing |
| E5 Dancing ghosts | Triggers on an event show a creature | 50 | Touch-only harm (rescored from 20) |
| E6 Library chaser | hostile chase | 50 | Weakness rule missing |
| E7 Pirate ghost | `ghost_pirate` model | 40 | Same |
| E8 Haunted armour | `haunted_armour` model | 40 | Ambush trigger new |
| E9 Giant worm | `sand_worm` static | 30 | Chase through passage new |
| E10 Water monsters | none | 10 | Spawn-more rule new |
| E11 Cavern flyer | `fire_sprite` flyer | 30 | Same as E2 |
| E12 Fireball trap | Level pieces hazard; triggers on a placed item | 60 | Flame emitter (rescored from 40) |
| E13 Minor monsters | Walking sim combat creatures | 80 | Data (rescored from 60) |
| E14 Final villain | Boss fights base (phases) | 50 | Fire-only kill rule (rescored from 40) |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Single mansion of about 35 areas | Fixed level, rooms with cams zones | 50 | Room interiors to build (rescored from 30) |
| F2 Ordered then free-order gates | Flag doors and trigger rules | 70 | Data per floor (rescored from 10) |
| F3 Cave finale | `cave_mouth`, realms | 30 | |
| F4 Haunted props | many props (`coffin`, `bookshelf`, `bed`, `candelabra`) | 85 | Reuse |
| F5 Atmosphere (silence, dark) | ambience `dungeon`, fog | 70 | Lighting/fog tune |
| F6 Two playable investigators | streamer presets | 60 | Pick one at the menu; no character select |
| F7 Puzzle objects (chest, wardrobe, record) | Pushable crate, plates, switches | 70 | Models over them (rescored from 30) |
| F8 Unit 1 mansion attic room | Fixed level room, cams zones, pushable crates, combat creatures | 70 | Window and trapdoor block checks as plates |

Counts: mechanics 20 (80+: 11), AI 14 (80+: 2), features 8 (80+: 1). At 80 or more: 14 of 42 (33%).

## 9. To build (everything under 80)

Code
1. Painted-backdrop look on the fixed cameras (F1).
2. A fixed-level adventure base with enemies and health: move combat and creature AI onto fixed levels (M7, M9, E1-E14, F1).
3. Throwing to break targets (M15, F7).
4. Floor gates as data (F2).
5. Weight inventory and action menu (M3, M12).
6. Per-creature weakness and "unkillable" traits (M10, E4, E6, E7).
7. Drop-from-ceiling, flying and chaser behaviours (E2, E3, E9, E11).

Model / art
- New: brazier trap, root warden big version, blocking furniture set tinted for the house.
- picture wanted: a fixed-camera room shot showing a 3D figure over a flat painted background, to settle the look.

## 10. Not verified

Looked up: Wikipedia (1992 article: modes, enemies kinds, structure, development, release). Fan walkthrough: weapon kinds, enemy kinds, healing items, area count. Search summary only: action verb list, fight keys, jump near the end.
From memory: tank-style movement, health meter size, save anywhere, run length, exact room count, any gameplay difference between the two investigators, input for climb/throw. Our project: only `WHAT_WE_HAVE.md` read, no code opened. Unsure: the sources disagree on nothing, but the walkthrough lists verbs (shoot, eat, drink) that may be item-menu uses rather than separate actions. Trademark flag: the "cannot-be-killed encounter" idea is the game's signature; kept as a mechanic, look changed, for the owner to decide.
- Deepen pass 30 Nov 2026: no new web search. The unit order (attic, top floor in order, lower floors any order, basement, caverns) comes from the walkthrough already read; room counts, sizes and every minute are memory. Rescored 21 section 8 rows against WHAT_WE_HAVE's fixed camera zones with tank walking, level pieces (doors, keys, pushable crates), adventure hotspots, walking sim combat, guns, healing items, save slots, triggers and boss fights: 7% -> 33%; added F8.
