# Breakdown: Peter Jackson's King Kong: The Official Game of the Movie (2005, single player campaign)

Facts looked up on Wikipedia (perspective split, HUD, Kong moves, fury mode, enemy list, alternate ending, platforms) and
gamepressure.com (41 chapter list, 32 maps). Our side from `WHAT_WE_HAVE.md`. "(memory)" = not confirmed. The edition
covered is the 2005 console and PC game, not the handheld or mobile versions (those are different games).

## 1. Core idea

A cinematic action-adventure that alternates two ways of playing. As the human hero you walk a dangerous island in first
person with almost no HUD: no health bar, no crosshair, ammo count off unless you switch it on. You scrape by with few
firearms and spears, fire, and by luring creatures into each other. As the giant ape you play third person: punch, grab,
throw, climb and bite creatures many times your size, protecting a companion. Remove the missing HUD (the screen itself
tells you how hurt you are), the human-versus-giant swap, or the "you are weaker than everything here" feel and it stops
being this game.

## 2. Mechanics

**Camera and view**
- **M1 First-person human view**: eye-height camera for all human chapters; weapon shown in the hands (stated).
- **M2 Third-person giant view**: camera behind and above the big ape for his chapters (stated).
- **M3 Minimal HUD**: no life bar, no reticle; ammo readout off by default and can be switched on (stated).
- **M4 Damage shown on the screen**: a bite blurs the picture and warns the next bite is fatal (stated by a review in Wikipedia); health refills when you hide (memory).
- **M5 Cutscene links**: story scenes between chapters (memory).

**Movement**
- **M6 Human walk, run, jump**: simple first-person movement (memory for speeds).
- **M7 Ledge and rope climbing**: ladders, vines and ropes in set places (memory).
- **M8 Giant walk, charge, climb**: the ape climbs cliffs and buildings, and charges (stated: climb, charge).
- **M9 Swimming and raft/log riding sections**: chapter names point to a raft, rapids and a log (chapter list, memory for how they play).
- **M10 On-rails escape chases**: chapters named "Chased by ..." are timed runs from a big predator (chapter list; behaviour memory).

**Combat (human)**
- **M11 Guns, few**: pistol-class, rifle-class, shotgun-class and a sniper rifle exist (a guide's overview names pistols and sniper rifles); ammo is scarce (memory for counts).
- **M12 Spear**: thrown or stabbed; reusable if picked up (memory).
- **M13 Looking for tricks, not only damage**: design pushes the player to find other tactics, such as luring enemies (stated).
- **M14 Fire**: lighting fires keeps some creatures off (a guide names fire-lighting puzzles; memory for the exact rule).
- **M15 Shooting weak points and flinch**: big creatures flinch from hits to the eyes or head (memory).
- **M16 Reload and weapon swap**: manual reload with a short delay (memory).
- **M17 Companion NPCs fight with you**: allies shoot and follow a route (memory for numbers).
- **M18 Enemies that human weapons cannot hurt**: many giant fights must be done as the ape (stated).

**Combat (giant)**
- **M19 Punch**: left and right strikes (stated).
- **M20 Grab and hurl**: pick up a creature and throw it (stated).
- **M21 Objects and corpses as weapons**: swing a body or object (stated).
- **M22 Bite**: a close finishing bite (stated).
- **M23 Fury mode**: pounding the chest tints the sky golden; the giant hits harder and takes less damage (stated; duration memory).
- **M24 Charge**: run into creatures to knock them back (stated).
- **M25 Protect the companion**: a small friend is carried or defended; she can be picked up and put on safe spots (memory).
- **M26 Boss fights in sequence**: several fights against huge predators, with a break between hits where you can strike back (memory).

**World and progress**
- **M27 Chapters**: 41 chapters in the guide's list; the guide counts 32 maps (looked up).
- **M28 Puzzle pieces**: handles to open gates, fire lighting, pushing and swinging objects (a guide's overview, stated).
- **M29 Points and the alternate ending**: collecting 250,000 points over replayed maps (or a cheat) unlocks an alternate ending (stated).
- **M30 Checkpoints and save**: chapter-based checkpoint save (memory).
- **M31 Bonus discs**: concept art, behind-the-scenes (stated, a release feature; not gameplay).
- **M32 Hit feedback sound and music cues**: a score that rises when a big predator appears (memory).

## 3. Themes and features

- Tone: tense survival on a remote, prehistoric-style island; later a wounded, trapped giant in a modern city.
- Places in the game by type: a cargo-ship voyage, a jungle coast, a ruined stone city, ravines and canyons, swamps, a
  river with rapids, a cave network, a giant creature's lair, a village, a city street and the top of a tall tower.
- Nothing is shown to you: no meters. Danger is read from sound, screen blur and creature behaviour.
- Two playable bodies swap: small and weak, then huge and strong.
- Creature variety from insects to long-necked giants to flyers.
- Bonus content: alternate ending, extra editions with discs (stated).

## 4. Level layout and count

- **F1 Chapters**: 41 chapters, 32 maps (gamepressure.com).
- **F2 Pacing**: human chapter, then giant chapter, with a big boss every few chapters (memory).
- **F3 Layout style**: mostly linear corridors with branches, tight jungle paths and wide arenas for boss fights; no open map.
- **F4 Human areas**: dense, dark, short sight lines so enemies surprise you.
- **F5 Giant areas**: wide, with climbable cliffs and trees as part of the route.
- **F6 Chase chapters**: a set route with a predator behind the player.
- **F7 Order**: arrive, explore the coast, a long run to rescue, then the capture, then the city finale, with an end on a tower.
- **F8 Replay**: replay maps to raise the point total for the alternate ending.
- **F9 Length**: about 8-10 hours (memory).
- **F10 Final stage**: climb a tall building while attackers in the air shoot at you (the film's end; the game's enemy list includes biplanes).

## 5. Everything with AI

Health classes: light = 1-3 shots, medium = 6-10, heavy = immune to human weapons (giant only), boss = many rounds with
breaks. Our world is a made-up island of our own, not a film location; every creature below keeps the pattern and gets a
new body.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Giant crabs | Low and slow; snap at close range; come out of the ground near water; light-medium health. | **Ridgeback tick** [`scorpion` recoloured] |
| E2 | Giant centipede-like "pedes" (two kinds, one with a sting) | Long body, fast on the floor and walls; swarms from holes; bite and a poison-type sting (memory); light health. | **Reed coil** [`snake` shortened] and **barbed coil** [`wyrm` shrunk] |
| E3 | Small flying cave creatures in swarms | Flock in, dive at the player, retreat, return; light health; hang from ceilings. | **Dust moths** [`bat`] |
| E4 | Pack hunters (a raptor-like pack) | Run in 3-6, flank, leap and bite; one distracts, others circle (memory); light-medium health. | **Slate stalkers** [`shadow_hound` recoloured] |
| E5 | Apex predator (biggest, several fights) | Slow turns, fast charge, bite; chases through corridors; breaks cover; immune to human weapons for a set length; the ape fights it, boss health with stun breaks. | **Hollow Maw** (new model: huge wide-jawed ground beast, brown-green) |
| E6 | Long-necked giant herd | Passive; stampede when scared along a set route; the player dodges between them. | **Stilt walkers** [`armoured_ogre` stretched; new neck] |
| E7 | Bird-like flyers ("skin-birds") | Glide in, snatch, retreat; light health; attack in sets. | **Gust rays** [`jellyfish` flat, flyer] |
| E8 | Cave serpents | Strike from a hole, retract; slow reload; medium health. | **Burrow eels** [`snake` long, grey] |
| E9 | Giant scorpion-like insects | Wide arc tail strike, armoured front; medium health. | **Rust shellers** [`giant_beetle`] |
| E10 | Aerial enemy aircraft (end chapter) | Biplanes circle, strafe the ape in passes; take many hits. | **Kite gliders** [`tiny_ufo` enlarged wings, new] |
| E11 | Island tribe (hostile people) | Throw spears, melee in groups, ambush from heights; light health. | **Reed folk** [`wrapped_shambler`] |
| E12 | Human companion NPCs | Follow, shoot at what you shoot, take cover, can die in set chapters. | **Camp crew** [`h_survivor`, `h_explorer` presets] |
| E13 | Small female companion | Follows the ape or is carried; screams at threat; never fights. | **The lamp keeper** [`h_trainer`] |
| E14 | Giant ape (player in giant chapters) | Controlled by the player; moves in section 2. | **Stonehide** (new model: grey-brown great ape, no resemblance to the film's) |
| E15 | Insect swarms (wasps, flies) as hazards | Drift into the player's face, light damage, screen blur. | **Wasp cloud** [`wasp_swarm`] |

## 6. Goals and achievements

- Win: finish all chapters. Lose: the human is killed or the companion is lost in a protect chapter; the ape's health runs out.
- Achievement kinds: first kill; first giant kill; first spear kill; finish a chapter with no weapon fired; finish
  with the ammo readout on; finish with it off; throw a creature into another; use fury mode ten times; finish all
  chase chapters; escape a chase with no damage; kill every crab in a chapter; protect the companion with no damage;
  defeat the apex beast; reach 250,000 points; unlock the alternate ending; climb the final tower; collect all hidden
  items; find all hidden paths; complete on the hardest difficulty (memory that levels exist).

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, film name, studio, director | New title in the record |
| The giant ape and his look | **Stonehide**, new model, different species look |
| Every film character (the hero, the film crew, the companion, the captain, the cast) | Invented crew, `h_` presets |
| Each creature's design (the apex predator, the herd animals, the "pedes", the flyers) | Table in section 5 |
| The island, ship, skull-shaped features, city and tower | Our own island, our own tall structure |
| Each chapter's layout, boss fight order, puzzle chain | Style and counts only |
| Music, voice lines, film clips | New |

Not-allowed list for a building agent: no film characters, names or look; no skull-shaped landmark; no real city
silhouette; no copied chapter layout or puzzle chain; no film score. Generic words (spear, fire, rope, raft) stay.

## 8. Match against what we already have

Base: block sandbox (first person, creatures, health, bow, tames). Giant chapters (third person, grab, throw) need a
second control mode. The sandbox world is blocks, not a smooth jungle.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view | sandbox camera | 100 | Already first person |
| M2 Third-person giant view | `main.cpp` follow camera, walking sim | 40 | Needs it in combat base |
| M3 Minimal HUD | sandbox HUD (bars on) | 50 | Hide bars: option switch |
| M4 Damage blur | red hurt flash | 45 | Add blur at low health |
| M5 Cutscene links | none | 5 | Skip or text card |
| M6 Walk run jump | sandbox mover | 85 | Tune speeds |
| M7 Ladder climbing | `_on_ladder` | 70 | Ladders exist; ropes as ladder blocks |
| M8 Giant climb and charge | creature `climb` (creatures only) | 25 | Player climb new |
| M9 Raft and swim | flowing water slows | 15 | Vehicle new |
| M10 Chase chapters | creature chase 16 m | 45 | Scripted chase set piece |
| M11 Guns | bow, arrow data | 40 | Hitscan gun as data plus ammo count |
| M12 Spear | sword melee, bow | 50 | Throwable melee item |
| M13 Luring tactics | creature targets player only | 20 | Creature vs creature needs code |
| M14 Fire | none (no fire) | 5 | New fire block and fear rule |
| M15 Weak-point flinch | flinch on hit | 35 | Zone damage new |
| M16 Reload | bow draw 1.0 s | 40 | Reload timer |
| M17 Companion fights | tamed pet follows and fights | 65 | Re-skin pet as a human |
| M18 Immune enemies | none | 20 | Damage class flag |
| M19 Punch | melee hit | 45 | Giant body new |
| M20 Grab and hurl | none | 0 | New |
| M21 Objects as weapons | none | 0 | New |
| M22 Bite | none | 10 | New finisher |
| M23 Fury mode | none | 10 | Timed buff |
| M24 Charge | none | 5 | Dash new |
| M25 Protect companion | pet follows | 40 | Fail condition new |
| M26 Boss in sequence | `_boss`, `dragon` | 40 | Break windows new |
| M27 Chapters | `next` chain | 30 | Content |
| M28 Puzzle pieces | lever and doors | 40 | Handles as levers |
| M29 Points and alt ending | achievements | 40 | Score tally new |
| M30 Checkpoints | sandbox save, bed | 40 | Chapter checkpoints |
| M31 Bonus discs | none | 0 | Skip |
| M32 Music cues | two loops | 20 | Add cue |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Crabs | `scorpion` model, hostile AI | 70 | Data |
| E2 Pedes | `snake`, hostile AI | 55 | Poison new |
| E3 Moths | `bat`, no flight AI | 25 | Swoop path new |
| E4 Pack hunters | kiln hounds in packs | 70 | Flank new |
| E5 Apex predator | `_boss` | 40 | Giant arena |
| E6 Herd | wander passive | 30 | Stampede route new |
| E7 Gliders | `flyer` set | 20 | Flight AI new |
| E8 Serpents | none | 20 | Ambush from a hole |
| E9 Shellers | `giant_beetle` hostile | 80 | Data |
| E10 Biplanes | none | 10 | Flyers |
| E11 Tribe | hostile with `attacks` | 55 | Group ranged |
| E12 Crew | pet | 45 | Shoot AI |
| E13 Companion | none | 25 | Carry mechanic |
| E14 Ape (player) | none | 5 | New body |
| E15 Insect clouds | `wasp_swarm` | 40 | Face-hug effect |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Forty-one chapters | `next` chain | 25 | Content |
| F2 Pacing | none | 30 | Data |
| F3 Linear corridors | editor, fixed level | 40 | Hand-built |
| F4 Dark short sight | light level, fog | 55 | Data |
| F5 Giant arenas | voxel world | 30 | Big arenas |
| F6 Chase routes | none | 20 | Scripted |
| F7 Order | `next` | 30 | Data |
| F8 Replay | levels.json | 20 | Score |
| F9 Length | n/a | 30 | Content |
| F10 Climb finale | ladders | 15 | Tall build |

Counts: mechanics 32, AI 15, features 10 = 57 rows. At 80 or more: 3 of 57 (5%): M1, M6, E9 (plus E1 at 70 just under).

## 9. To build (everything under 80)

**Code**
1. Giant body mode (third-person, grab, hurl, bite, charge, fury): M2, M8, M19-M24, E14.
2. Creature-vs-creature targeting and group packs, boss break windows, stampede routes: M13, M26, E4, E5, E6.
3. Minimal HUD option and screen-blur health: M3, M4.
4. Hitscan guns with ammo and reload, throwable spear, fire: M11, M12, M14, M16.
5. Flying AI and ambush-from-hole AI: E3, E7, E8, E10.
6. Chase set pieces and companion carry: M10, M25, E13.
7. Chapter chain, checkpoints, points: F1, F7, M27, M29, M30.

**Model / art**
- **Hollow Maw** (apex), **Stonehide** (ape), stilt walkers, gust rays, kite gliders, reed coil.
- picture wanted: the apex beast, front and side, with a person for scale.

## 10. Not verified

- Looked up: Wikipedia (first/third person split, HUD, Kong moves, fury mode, enemy list, alternate ending 250,000
  points, platforms, release); gamepressure.com (41 chapters, 32 maps, weapon and puzzle overview).
- Still from memory: all speeds, ammo counts, health refill rules, difficulty levels, chapter-by-chapter enemy
  placement, fire rule, game length, music cues.
- Sites that refused: Giant Bomb, StrategyWiki (not read). One search-result page carried text aimed at an automated reader; ignored.
- Read in our project: only WHAT_WE_HAVE; no code opened.
- Owner decision flagged: giant-ape play is the game's trademark; we keep the grab-and-throw mechanics, new species.
