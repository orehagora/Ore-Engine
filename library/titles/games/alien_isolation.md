# Breakdown: Alien: Isolation (2014, single-player campaign; Survivor Mode noted)

Facts looked up on Wikipedia (the game's page) and the Game Developer write-up "The Perfect Organism: The AI of Alien: Isolation"; every other number is marked "(memory)". Our own side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A first-person stealth-horror game. You are one lightly armed person on a dead, dim station, and a single creature that cannot be killed hunts you through the whole of it. You hide, creep, listen, glance at a motion tracker, craft small distractions, and run between save points. The loop is: want to reach an objective, see the creature, hide, wait, move, repeat. What cannot be removed: the one unkillable stalker whose behaviour feels clever and fair (a director that paces it plus a creature that searches on its own), a one-hit kill, hiding places, and sound as the main danger signal. Without these it is an ordinary shooter.

## 2. Mechanics

**Camera and view**
- **M1 First person**: eye-level view only (confirmed). The hand and held item show at the bottom of the screen.
- **M2 Crouch and sneak walk**: a slow, quiet walk that makes less noise than walking or running (memory).
- **M3 Lean and peek**: you can peek round cover and from inside a hiding spot (memory).

**Hiding and senses**
- **M4 Hiding places**: lockers, under desks and tables, inside cabinets; a hidden player cannot be seen but the creature can still search nearby (hiding is safe from sight, confirmed). Number of hiding spots per room: 1-3 (memory).
- **M5 Motion tracker**: shows moving things only; cannot see still enemies, cannot tell vent from floor; using it can attract the creature; unreliable on the hardest setting (all confirmed). Range about 20 m (memory).
- **M6 Noise**: footsteps (walk or run) and gunshots are heard; the creature notices you at about 1.5 m on the tracker beep (confirmed for tracker 1.5 m rule only as stated).
- **M7 Darkness and light**: a handheld torch and lit rooms; light draws no one but dark is cover (memory).

**Combat**
- **M8 Limited guns**: revolver, shotgun, bolt gun, flamethrower; ammunition is scarce (confirmed).
- **M9 Stun baton**: a close-range melee weapon (confirmed).
- **M10 Fire repels the creature**: flame weapons make it back off for a short while (confirmed).
- **M11 Thrown distractions**: noisemakers lure; a Molotov burns an area; an EMP stuns machines; pipe bombs blast (kinds confirmed; numbers memory).

**Resources and crafting**
- **M12 Crafting from schematics and scrap**: schematics found in the world unlock items; materials are collected (confirmed). Kinds: EMP detonator, noisemaker, Molotov cocktail, pipe bomb, medkit (confirmed).
- **M13 Health and medkits**: no regeneration; a crafted medkit heals (memory).

**World and progression**
- **M14 Access and hacking**: keycard levels and a hacking tool open locked doors and lockers (memory).
- **M15 Save terminals**: you save by using a terminal with a swipe card; saving takes 3 seconds and you can die while it runs (confirmed).
- **M16 Objectives**: a short task text for the current mission and a marker (memory).
- **M17 Difficulty setting**: the hardest one makes the tracker unreliable (confirmed); other levels exist (memory).
- **M18 Survivor Mode**: a score-attack mode with its own map packs, five released after launch (confirmed).

## 3. Themes and features

- Lonely industrial horror on a derelict deep-station: low light, steam, flickering lamps, bad air.
- Tone: slow dread, waiting, sudden loud failure. Few big set pieces.
- One main threat all game, plus a second threat that is a machine and a third that is people.
- Story is not recorded here (see section 7). Our version is a different setting and cast.
- DLC: two story packs at launch and five Survivor Mode packs between Oct 2014 and Mar 2015 (confirmed).

## 4. Level layout and count

- **L1 Missions**: 19 in a fixed order (confirmed).
- **L2 Creature timeline**: it shows briefly in the first four missions and is a continuous hunter from mission five (confirmed).
- **L3 Style**: one connected station of corridors, medical, living and engine areas, visited in a loop with backtracking behind gates (keycard levels, repaired power) (memory).
- **L4 Rooms and loops**: rooms have two or more exits and a hiding spot, so you can circle round the hunter (memory).
- **L5 Vent network**: a second system of tunnels only the creature uses; it enters and leaves through grilles (confirmed that it retreats into vents).
- **L6 Save spacing**: a terminal every few rooms; roughly 1 per 5-10 minutes of play (memory).
- **L7 Length**: a campaign of 12-18 hours (confirmed in the AI write-up).
- **L8 Designer exclusions**: designers mark areas the hunter never searches so encounters stay fair (confirmed).

## 5. Everything with AI

Health class: the stalker cannot be hurt; machines are heavy; people are medium. "Notices" = how it finds you.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | The director (macro layer, not a body) | Always knows where you are but does not tell the creature exactly. Keeps a "menace" gauge that rises when the creature is near, when you can see it, and when the tracker shows it close with a quick path to you; when it peaks it pulls the creature back into side areas or vents so tension eases. Hands the creature jobs (task, target place, priority) so it may finish, blend or interrupt. (all confirmed, no numeric thresholds exist) | Same logic, called the **Pacer**: invisible; no model. |
| A2 | The stalker, behaviour layer (micro) | Behaviour trees with over 100 nodes, about 30 top-level; two states: active (sweeps, searches) and passive (retreats). Senses: sound of walking, running and shots; motion-tracker beeps within about 1.5 m; short rays of sight, none behind its tail. Visits search places and stops at spot places (placed by designers, made from noises); its routes are slightly wasteful and backtrack. Some behaviours are locked and unlock at set campaign points or conditions, never from your deaths. Cannot be killed, only driven off; one touch kills. Teleports only twice in the campaign, both in cut-scenes. (all confirmed) | **Gloamstalker** (new model): tall narrow pale grey stalker on four stilt limbs, a long smooth bell-shaped head with a small lantern glow, rope-thin tail. Keeps every mechanic. |
| A3 | The stalker retreating through vents | After long peak menace it goes passive and enters vents near where it thinks you will head next (confirmed). Climbs out through grilles; you hear it above (memory). | Same Gloamstalker, with **ceiling slots** instead of vents. |
| A4 | The stalker and fire | Flame weapons make it flee for a short time (confirmed); it returns afterwards. | Same rule with our flame item. |
| A5 | Android workers (slow humanoid machines) | Walk stiffly, patrol set routes, ask questions then turn hostile; strong punches; take many shots (memory: about 8-10 revolver shots); EMP stuns them; stun baton staggers; red eyes mark an alert state (memory). Heavy health. | **Tallow Porter**: `robot_guard` repainted cream and brass with rounded shoulder plates. |
| A6 | Hostile human survivors | See you then shoot with guns from range, take cover and call to others (memory); light-medium health; killed by a few shots or one shotgun blast (memory). Drop ammo. | **Dock hands**: `h_survivor` and `h_civilian` models with a flat-cap or hood swap. |
| A7 | Friendly or neutral survivors | A few story characters give tasks and wait in safe rooms; no combat (memory). | `h_farmer`, `h_healer` villager kind. |

## 6. Goals and achievements

Win: finish the last mission and escape. Lose: the creature touches you, or a gun or android kills you; the game goes back to the last save.

Achievement kinds (our words):
1. Finish the opening mission.
2. Reach the point where the stalker first hunts without pause.
3. Hide while it passes within 3 m.
4. Hide through a full search.
5. Make a distraction that sends it away.
6. Drive it off with fire.
7. Craft each of the five item kinds.
8. Save in a terminal without being interrupted.
9. Finish a mission without ever being seen.
10. Finish a mission without firing a shot.
11. Stun an android with a pulse and walk past.
12. Open every locked room on a floor.
13. Find all schematics.
14. Finish the story on the hardest setting.
15. Finish the story in under a set time.
16. Win a Survivor-style round.
17. Pass 10 minutes in a hunted room.
18. Leave the station alive.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The film creature (its shape, tail, head, acid, life cycle) | Gloamstalker (new model; `library/titles/games/alien_isolation.md` section 5) |
| The station and ship names, the corporation, the protagonist and her story | A flooded deep-shaft mine called Halden Deep; heroine `h_rookie` with a new name; own story (to write) |
| The film's android designs and the company's branding | Tallow Porter (`robot_guard` repainted) |
| The real motion-tracker device look | **Ping-box**: a brass hand lantern with a green dial, our own shape |
| Level layout of each mission and the order of missions | Our own mission chain built from style, rules and counts in section 4 |
| Music and sound design from the film | Our own ambience; `ambience dungeon` and new loops |
| Real-world brands in props | Generic props only |

Not-allowed list for a building agent: the creature's body, its inner jaw, tail, egg and face-grabber; the film's station and ship names and logos; the film's tracker design and screen; any of its characters, dialogue or music; any copy of a mission map.

## 8. Match against what we already have

Base: the **block sandbox** (first person, combat, creatures, bow, crafting, saving). The walking sim has no enemies. A hunter AI with real stealth does not exist; sensing goes through walls with no hearing or sight cones, and there is no path finding.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | `main.cpp camera`, `hand.cpp` | 90 | Use as is |
| M2 Crouch and sneak | none | 5 | New speed state with noise value |
| M3 Lean and peek | none | 0 | New camera offset keys |
| M4 Hiding places | beds and doors exist, no hiding | 5 | A hide state in a locker block; creature loses sight |
| M5 Motion tracker | none (compass only) | 10 | New HUD ring fed by creature positions |
| M6 Noise | none (no hearing) | 10 | Add a noise value per action read by creatures |
| M7 Darkness and light | `hand.cpp light_level`, torches | 45 | Add a handheld light item; use level 0 as cover |
| M8 Limited guns | bow with arrows (`bow.cpp`) | 30 | Ammo-pickup guns data on the same projectile path |
| M9 Stun baton | melee `attack` | 55 | Add a stagger status |
| M10 Fire repels creature | burn on creatures only | 10 | New flee reason in creature think |
| M11 Thrown distractions | burst arrow, area attack | 25 | Thrown item that makes noise or fire |
| M12 Crafting from schematics | 47 recipes, grid crafting | 40 | Unlocks by found schematic instead of grid |
| M13 Health and medkits | 20 health, food heals | 55 | Add medkit item, remove regen |
| M14 Access and hacking | key items, `opens` for gateways | 15 | New locked-door block with levels |
| M15 Save terminals | autosave, bed saves | 40 | A terminal block with a 3 s hold |
| M16 Objectives text | achievements, HUD message | 15 | A mission text line and marker |
| M17 Difficulty setting | `tune.json` | 25 | Per-setting values for AI and tracker |
| M18 Survivor Mode | none | 5 | Later; needs score and rounds |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Pacer director | spawn caps in `_try_spawn` | 5 | New menace gauge plus job handout |
| A2 Stalker behaviour layer | hostile sense of 16 m through walls | 20 | Add sight rays, hearing, search and spot places, unlock list |
| A3 Retreat through slots | none | 5 | New passive state that leaves the map |
| A4 Fire repels | none | 10 | Same as M10 |
| A5 Androids | hostile creatures with `attacks` and windups | 65 | New creature entry; add EMP stun |
| A6 Hostile humans | ranged `skeleton_warrior` | 55 | Hitscan or bolt gun, add cover seeking |
| A7 Friendly survivors | villagers (`h_farmer`) | 30 | Add task and idle in safe room |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 19 missions in order | `next` level chain (unused) | 25 | Chain records; needs a block-level chain |
| L2 Creature timeline | none | 5 | Unlock by mission number |
| L3 Station hub with gates | block editor, hand-built levels | 25 | Build in editor; add gate blocks |
| L4 Looping rooms | block editor | 35 | Authoring work |
| L5 Vent network | none | 5 | Block tunnels plus ceiling slot rule |
| L6 Save spacing | none | 30 | Place terminals as editor items |
| L7 Length 12-18 hours | none | 5 | Content volume |
| L8 Designer exclusions | none | 0 | Per-area no-search flags |
| L9 Ambience | `ambience dungeon`, music loops | 55 | Add loops |

Counts: mechanics 18, AI 7, features 9 = 34 rows. At 80 or more: 1 of 34 (3%).

## 9. To build (everything under 80)

### Code
1. **Pacer director and stalker senses** (A1 5, A2 20, A3 5, A4 10, M6 10, M10 10, L2 5, L8 0): the whole game; do first.
2. **Stealth kit**: hiding, crouch, lean, tracker (M2 5, M3 0, M4 5, M5 10).
3. **Path finding for the sandbox hunters** (A2, A5, A6): they need it to search rooms.
4. **Locked doors, terminals, mission chain** (M14 15, M15 40, M16 15, L1 25, L3 25, L6 30).
5. **Gun ammo and thrown items** (M8 30, M11 25, M9 55, M7 45).
6. **Medkit, difficulty, survivor mode** (M13 55, M17 25, M18 5).

### Model / art
- Gloamstalker (new model). picture wanted: the stalker on four stilt limbs in a dark corridor.
- Tallow Porter repaint of `robot_guard`.
- Ping-box prop; locker, vent-slot and terminal blocks.
- Station corridor pieces: `scifi_corridor_wall`, `airlock_door` already exist; a steam pipe and a grille are missing.

## 10. Not verified

- Looked up: Wikipedia (mission count 19, weapons, crafting kinds, save time 3 s, release 2014, DLC), Game Developer "The Perfect Organism" (director, menace, sensors, 1.5 m, 100 nodes, 30 top-level nodes, 12-18 hours, two teleports).
- Still from memory: lean, crouch noise, hiding spot count, tracker range 20 m, android shots 8-10, human behaviours, keycard levels, medkit rule, save spacing, difficulty names, all of M2, M3, M7, M13, M14, M16.
- Not copied: a specific mission, the story, character names.
- Owner decision: the stalker's behaviour is the game's trademark; kept exactly, with look and name changed.
- Our side from WHAT_WE_HAVE only; no code opened.
