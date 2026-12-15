# Breakdown: Mega Man 2 (1988, single player, side-scrolling stages)

Facts: Wikipedia "Mega Man 2" (stage structure, items, passwords, difficulty); the MMHP data page (hit points, weakness damage, weapon energy use, item behaviour); a fan weakness-chain article (weakness list). Gaps are marked "(memory)". The two weakness sources disagree on some pairs; both are listed in section 10.
Our side: `library/titles/WHAT_WE_HAVE.md` only. NES original release.

## 1. Core idea

You run, jump and shoot through a side-scrolling stage against small machines, then fight a boss whose weapon you take. You choose the order of eight stages; each boss is weak to another boss's weapon, so a good order makes every fight easier. A finished first eight opens five linear fortress stages and a final boss. Remove the choose-the-order weakness chain, the stolen weapon, or the energy-tank safety net and it is not this game.

## 2. Mechanics

**Camera and view**
- **Side-scroller camera**: follows you in screen-sized steps, and some areas scroll vertically; a door and a short pause move you to a boss room.

**Movement**
- **Run and jump**: a fixed run speed (no run button) and a jump whose height depends on how long you hold; you can shoot while running or jumping, in the direction you face only.
- **Ladders**: climb up and down; shoot is off while climbing (memory).
- **Slide**: not in this game (it came in a later one) (memory).
- **Ice, water, wind**: surfaces slow your stop on ice (memory); air stages push you (memory).
- **Pits and spikes**: a pit or spikes is instant death.

**Combat**
- **Buster**: a small shot, a few on screen at once (memory 3), unlimited.
- **Health**: 28 units for you and for every Robot Master. Contact and shots take 1-8 units depending on the enemy (examples: a small flier 2, a mole 4, a crusher 8).
- **Stolen weapons (8)**: each boss gives one: a boomerang blade, a leaf shield, a bubble roll, a time freezer, a bomb, a flame, an air shooter and a throwing blade. Energy use per shot (units of the 28 bar): the thrown blade 1/4, the air shooter 2, the flame shield 1 (6-10 when charged), the bubble 1/2, the bomb 4, the leaf shield 3, the boomerang 1/8, the time freezer drains by time.
- **Weaknesses**: for example (MMHP, normal mode): the leaf shield hits the air boss for 20; the thrown blade hits the bubble boss for 8, the flash boss 8 and the metal boss 28; the air shooter hits the bomb boss for 14; the bubble hits the heat boss for 10; the time freezer hits the quick boss for 14; the flame hits the wood boss for 28 fully charged.
- **Difficulty**: Japan had one setting; the west added "normal" and "difficult"; difficult halves damage dealt by your weapons.
- **Invincibility frames**: you flash after a hit and cannot be hurt again for a moment (length from memory).

**Resources**
- **Energy pellets and capsules**: life pellet 2 units; capsule about 8-10; same for weapon energy.
- **Energy tank**: fills your life bar at any time from the menu; carry at most 4.
- **1-up**: extra life; restarts at the furthest checkpoint.
- **Lives**: 3 to start (memory); game over returns to the stage select (memory).
- **Score**: none in this game.

**Utility items (3)**
- **Item-1**: makes floating platforms that rise, up to three at once, vanishing after a time.
- **Item-2**: places a horizontal jet platform you cannot steer; it ends when its energy runs out or it leaves the screen.
- **Item-3**: places a platform that climbs a wall, reversing at the top or when you jump off.
- Each is earned by beating a particular boss and costs weapon energy.

**World rules**
- **Stage select**: pick any unfinished boss stage; a finished one cannot be replayed.
- **Passwords**: after each boss a code records the finished bosses and tank count (a grid of dots).
- **Weapon menu**: pause to pick weapon, tank or item.
- **Disappearing blocks, conveyor belts, crushers, falling floors, lasers**: stage hazards in specific stages (memory).
- **Mini-bosses**: a few large enemies mid-stage (memory).
- **Fortress boss rush**: the eight bosses again in one room with unlabelled teleporters, any order.

**Saving and UI**
- **HUD**: your life bar at the left; the weapon bar below it when armed; the boss bar on the right during a fight.
- **Sounds**: shot, hit, pick-up, boss warning, one music loop per stage (our own).

## 3. Themes and features

- Bright, bold, robotic-factory tones: sky, forest, ocean, fire and metal stages.
- Pause-menu weapon swap is a feature; the energy tank is the safety net.
- Tone: confident and clear; each boss stage matches its weapon's theme.

## 4. Level layout and count

- 8 chosen stages plus 5 fortress stages = 13 stages, then a final fight (the last boss has two forms) (memory).
- Each stage runs 2-5 minutes, mixes screens of enemies with a hazard idea tied to its boss, a mid-point door and a boss room.
- Fortress stages are linear, each ending in a fixed boss (memory: some are mini-bosses such as a mechanical dragon or a dozer).
- Gates: the fortress opens after all eight bosses. Weapons gate shortcuts in a few places (item platforms).
- Run length: about 1-2 hours for a first clear (memory).

## 5. Everything with AI

Health class: you 28 units; small machines 1-3 hit points; bosses 28 units, damage by weapon.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Walkers and hoppers (a leaping kind, a springer) | Walk or hop toward you at fixed speed; 1-3 HP; contact 2-4 | **Clay hopper** [`rat`] |
| E2 | Fliers (bats, drone, a hammer flier) | Swoop or drift toward you; 1-2 HP; contact 2-4 | **Dusk drone** [`bat`] |
| E3 | Turrets (wall, ceiling, ground) | Fixed; fire a short burst when you are in range; 1-4 HP | **Wall cannon** [`turret`] |
| E4 | Mole drills | Burrow from the ceiling or ground, rise at you; 3 HP; contact 4 | **Burrow worm** [`sand_worm`] |
| E5 | Springers and pogo bots | Bounce in place or toward you; 4 contact | **Spring beetle** [`giant_beetle`] |
| E6 | Crushers and press | Slam down on a timer; contact 8; not killable | **Stone press** [`stone_wall_segment`] |
| E7 | Hanging and lightning bots | Pace a ceiling line or fire vertical bolts; 2 HP, contact 2 | **Storm kite** [`fire_sprite`] |
| E8 | Big armour guard (mini-boss) | Walks, fires, big HP (memory); contact 4-8 | **Plate brute** [`knight_enemy`] |
| E9 | Water fish and shrimp | Drift left and right in water stages; 1-2 HP | **Pond sprite** [`fish`] |
| E10 | Sky boss | 28 HP; fires three tornado shots; jumps; weak to the leaf weapon (20) | **Gale golem** [`ghost`] |
| E11 | Bubble boss | 28 HP; hops, fires bubble volleys; weak to the thrown blade (8) | **Brine toad** [`jellyfish`] |
| E12 | Fast boss | 28 HP; dashes, throws boomerangs; weak to the time freezer (14) | **Sprint wraith** [`wraith`] |
| E13 | Bomb boss | 28 HP; jumps wall to wall, throws bombs that stick; weak to the air shooter (14) | **Powder crab** [`crab`] |
| E14 | Flash boss | 28 HP; freezes you with a time stop, bursts; weak to the thrown blade (8) | **Glint eel** [`wyrm`] |
| E15 | Heat boss | 28 HP; slides into you, flame shots; weak to the bubble (10) | **Cinder sprite** [`ice_elemental`] recoloured red |
| E16 | Metal boss | 28 HP; throws blades in 8 directions, jumps; weak to its own blade (28) | **Gear brute** [`mech_walker`] |
| E17 | Wood boss | 28 HP; leaf shield, leaf rain; weak to the flame (28 charged) | **Briar man** [`mushroom_walker`] |
| E18 | Fortress mini-bosses (a mechanical dragon, a dozer, wall panels) | Pattern bosses; each a fixed pattern of 3 moves; HP large (memory) | **Iron wyrm** [`dragon_red`], **Rock grinder** [`stone_golem`], **Wall panels** [`turret`] |
| E19 | Hologram final form | Two forms; the last weak to the blade (memory) | **Phantom pilot**: new model, a glowing ghost-pilot |
| E20 | Final boss (the doctor) | Two vehicle phases: a saucer and a bubble ship; HP and weakness from memory | **Rogue mechanic** [`s_robot`] |

Player replacement: **Tin trooper** [`s_robot`] (our boxy robot hero; the visor and helmet are ours).

## 6. Goals and achievements

- Goal: beat the eight bosses, clear the five fortress stages, defeat the final boss. Lose: lives gone (game over, back to stage select).
- Achievements: finish a stage; beat a boss with its weakness; beat a boss using only the buster; finish a stage without being hit; use each utility item once; pick up all four tanks; beat the sky boss first; beat all eight; finish the fortress boss rush in one go; beat a boss with the thrown blade only; reach the fortress; beat the final boss; clear without tanks; clear on difficult; clear without any energy pellet; collect a 1-up; finish a stage with a full weapon bar; survive a crusher; use a password; clear in under 90 minutes.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Mega Man 2", hero and rival names, the eight boss names and the scientist | **Tin Trooper Two**; hero **Tin trooper**; bosses by section 5 names |
| Every enemy and boss in section 5 | Section 5 replacements |
| The eight weapon names and shots | **Gust sheaf, brine rolls, spark leaf, powder charge, ember wheel, glint edge, slow-time, gear blade** |
| Energy tank, stage select screen layout, password grid | **Battery cell** [`battery_cell`], our own select, our own number-code |
| Item-1, Item-2, Item-3 | **Rise pad, glide pad, climb pad** |
| Stage layouts and music | Our own levels and `music_walk` |
| The hero's blue suit, helmet and arm cannon look | Our `s_robot` |

Not-allowed list: all names; the eight weapon looks; the chosen-order boss room design as drawn; stage layouts; music; hero silhouette; the scientist; the dragon and dozer designs.

## 8. Match against what we already have

Base it would run on: Walking sim (fixed levels, `mover` with a locked axis, solid boxes, pickups). No combat, health, enemies or moving platforms there; the sandbox's creatures, bolts, boss code and health bar would have to be moved (50 at most).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side camera | `cam.offset` to the side, `mover.lock` | 45 | No bounds or screen-steps |
| M2 Run and held-jump | walking `mover` | 40 | Variable jump new |
| M3 Ladders | sandbox ladder (first person) | 35 | Move to the side view |
| M4 Buster shot | sandbox bow arrow | 25 | Straight bullet new |
| M5 Eight weapons | none | 5 | New |
| M6 Weakness table | none | 0 | Data table plus code |
| M7 Health bars (28) | 20 hearts, boss bar | 40 | New 28-unit bar |
| M8 Hit flash and invincibility | red flash | 30 | Time window |
| M9 Weapon energy | none | 5 | New |
| M10 Tanks, pellets, 1-up | `heart`, `medkit` pickups | 35 | Menu use new |
| M11 Utility items | none (no moving platforms) | 0 | New |
| M12 Stage select | none | 0 | New |
| M13 Passwords | save JSON | 25 | New code |
| M14 Weapon menu | pause menu | 40 | New |
| M15 Difficulty | none | 10 | Data |
| M16 Hazards (crusher, spikes, pits) | `spike_trap`, `harms` | 30 | Timing new |
| M17 Boss rush room | none | 5 | New |
| M18 HUD | one text label | 25 | New bars |
| M19 Sounds | `shoot`, `hit`, `powerup`, `heart`, `boss_roar` | 85 | Data only |
| M20 Lives, game over | death bundle | 10 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Walkers and hoppers | `rat`; sandbox wander | 25 | New |
| E2 Fliers | `bat` model | 25 | Swoop is new |
| E3 Turrets | `turret`; ranged creature | 40 | Fixed fire |
| E4 Mole drills | `sand_worm` | 20 | New |
| E5 Springers | `giant_beetle` | 25 | New |
| E6 Crushers | `stone_wall_segment` prop | 15 | Timed slam new |
| E7 Hanging bots | `fire_sprite` | 20 | New |
| E8 Armour guard | `knight_enemy` | 30 | Boss code |
| E9 Water things | `fish` | 20 | New water play |
| E10-E17 Eight bosses | sandbox boss `slam`, `volley` | 25 | Eight patterns to write |
| E18 Fortress bosses | `dragon_red`, `stone_golem` | 25 | New |
| E19-E20 Final forms | `s_robot` | 20 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 13 stages | `next` chain, level editor | 45 | Hand-built |
| F2 Stage theming | textures, pieces | 55 | Water, ice new |
| F3 Boss room door | none | 15 | New |
| F4 Fortress unlock gate | gates | 40 | Flag by boss tally |
| F5 Main menu | `game.cpp _menu` | 90 | Title only |
| F6 Pause menu | `hud.cpp pause_menu` | 85 | Reuse |
| F7 Achievements | `achievements.cpp` | 55 | Counters |
| F8 Auto-player | walking-sim bot | 5 | Knows no enemies |

Counts: mechanics 20 + AI 12 (grouped) + features 8 = 40 rows. At 80 or more: 3 of 40 (8%) (M19, F5, F6).

## 9. To build (everything under 80)

**Code**
1. Side-view shooter core: bullets, health 28, hit flash, enemy contact damage, lives and game over (lifts M4, M7, M8, M20, E1-E9).
2. Boss framework with a weakness table and eight patterns (lifts M5, M6, M9, E10-E17).
3. Stage select and password, boss tally and fortress gate (lifts M12, M13, F4).
4. Weapon menu with energy bars, tanks and pellets (lifts M9, M10, M14).
5. Utility platforms (lifts M11).
6. Hazards: crushers, spikes, moving platforms (lifts M16, E6).
7. Side-scroll camera with screen steps, ladders, boss doors (lifts M1-M3, F3).
8. Boss rush room, fortress bosses and final form (lifts M17, E18-E20).
9. HUD bars, difficulty, auto-player for shooting (lifts M15, M18, F8).
10. 13 hand-built stages (lifts F1, F2).

**Model / art**
- New models: phantom pilot, rise pad, glide pad, climb pad, eight weapon shot looks, boss variants (tints).
- picture wanted: a side-view stage with the tin trooper, a clay hopper and a life bar to check readability at 276 x 191.

## 10. Not verified

- Looked up: Wikipedia "Mega Man 2" (8 + 5 stage shape, free order, boss rush, tanks, password content, no score, difficulty); MMHP data (28 HP for you and all eight bosses, weakness damage values, weapon energy use, items, pellet and capsule sizes, tank max 4, halved damage on difficult); a fan weakness article (weakness list). Fandom, StrategyWiki and similar refused or were not tried.
- Conflict: MMHP lists the quick boss weak to the time freezer and the metal boss weak to its own blade; the fan article lists the boomerang for the metal boss and the bomb for the quick and flash bosses. Neither settled; section 5 uses MMHP.
- From memory: starting lives; slide absent; buster shots on screen; ladder shoot; ice; invincibility length; fortress boss details and the two-form last fight; stage run lengths; mini-bosses.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the weakness chain and stolen weapons are the signature; kept as mechanics, renamed. A fetched page (tcrf) held instructions to an agent; ignored.
