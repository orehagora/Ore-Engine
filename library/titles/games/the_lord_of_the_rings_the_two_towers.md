# Breakdown: The Lord of the Rings: The Two Towers (2002, single-player console action game, PS2/Xbox/GameCube version)

Facts came from Wikipedia (gameplay, release, development), a newspaper review, and web-search summaries of previews and fan sites. Many sites refuse automated reads, so numbers marked "(memory)" were not confirmed. This is the 2002 EA hack-and-slash game (not the Game Boy Advance isometric version, not the 2003 Return of the King game, not the 2002 Windows version that was cancelled).

## 1. Core idea

A third-person melee brawler: you play one of three heroes (a strong swordsman, an archer-knife fighter, an axe-wielding stout fighter), fighting crowds of monsters through 16 linear levels linked by film clips (looked up). Each hero has quick attacks, a slower fierce attack that is the only one that breaks shields, a ranged attack, a killing move, a parry, a knockback, a back-jump and a charged devastating attack. How well you fight is graded live (Fair, Good, Excellent, Perfect); end-of-level ratings give upgrade points to buy combos, health, ranged and devastating attacks. Take away the crowd fighting with those move types, or the performance-for-upgrade loop, and the game stops being itself.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| M1 | Third-person follow camera | A chase camera behind the hero in corridors and open fields; limited manual control (memory). |
| M2 | Linear missions | 16 levels in a fixed order, one at a time (looked up); each is a path through a set piece. |
| M3 | Movement | Run, with a stick; no free jump except as a dedicated back-jump (memory). |
| M4 | Quick attack | A fast light swing; repeated presses make a combo string (looked up that combos exist; string length memory). |
| M5 | Fierce attack | A slower, stronger swing; the only attack that breaks shields (looked up). |
| M6 | Ranged attack | A bow shot (archer hero), thrown axe or crossbow-style shot for others (memory); uses ammo or recharges (memory). |
| M7 | Killing move | A finishing move on a weakened or stunned enemy (looked up that each hero has one). |
| M8 | Parry | A timed block that deflects an enemy swing (looked up). |
| M9 | Knockback | A shove that pushes enemies away (looked up). |
| M10 | Jump back | A short back-step away from a fight (looked up). |
| M11 | Charged devastating attack | Hold to charge a huge hit that hurts a ring or line of enemies (looked up). |
| M12 | Hero-specific combo lists | Each hero has its own unlockable combos by button chain (looked up). |
| M13 | Hero differences | Swordsman strongest melee, archer best ranged, stout fighter balanced melee and ranged (looked up). |
| M14 | Unlockable hero | The third hero unlocks after finishing the game with two others (looked up). |
| M15 | Extra start hero | One tutorial level uses an old king figure; after finishing with all three heroes every level can be replayed as him (looked up). |
| M16 | Single-hero level | The opening level allows only the swordsman (looked up). |
| M17 | Live performance grade | Fair, Good, Excellent, Perfect, rising with unbroken fighting and falling when hit (looked up). |
| M18 | Perfect status | While perfect, attacks are stronger and experience is doubled, but only briefly (looked up). |
| M19 | Experience and levels | Fighting earns experience; character level gates some upgrades (looked up). |
| M20 | End-of-level rating and points | The level's rating pays upgrade points (looked up). |
| M21 | Upgrade shop | Spend points on new combos, health, ranged attacks and devastating attacks; some need a minimum level or an earlier upgrade (looked up). |
| M22 | Health | One bar; health pickups in the level restore it (memory). |
| M23 | Shielded enemies | Enemies with wooden shields resist normal-speed attacks; only fierce attacks break the shield (looked up). |
| M24 | Group fights | Many enemies at once; a mix of melee and archers; fights are pinned in arenas until all are dead (memory). |
| M25 | Boss fights | Five bosses in all (looked up); two (a big cave monster and a pale captain) have two-stage fights (search summary). |
| M26 | Set-piece defence level | A castle defence that spans three levels in a row (preview summary). |
| M27 | Original-story level | One level (a forest) invented for the game (looked up). |
| M28 | Film clips | About 40 minutes of film video link the levels (looked up). |
| M29 | Level-end screen | Shows rating, points earned, kills and time (memory). |
| M30 | Save and unlock | Progress saved; characters and levels unlocked by progress (memory). |
| M31 | Difficulty | Easy, normal and hard (memory). |
| M32 | Bonus content | Behind-the-scenes clips unlocked by play (memory). |
| M33 | Destructible pieces | Crates and barrels that break for pickups (memory). |
| M34 | Interactive set pieces | Ladders to push, gates to hold, levers (memory). |

## 3. Themes and features

- High-fantasy war: mountain mines, grassy plains, a forest, a great fortress under siege.
- Tone: heroic, grim; film-faithful camera and music (ours are original).
- Modes: single-player only on the console versions (looked up).
- Our version: three travellers fighting through a mine, a marsh road, a standing-stone forest and a siege of a hill-fort against a mud-giant army.

## 4. Level layout and count

- Layout style: each level is a mostly one-way path of rooms, bridges, corridors and open fields with enemy groups at fixed spots; some levels end in a boss or a defence.
- Count: 16 levels (looked up) of which three form one siege and one is an invented forest level (looked up); five bosses (looked up).
- Progression: strictly linear; gates are clearing the level; the upgrade shop is between levels.
- Length: about 10-15 hours of play over all heroes (memory); each level about 10-20 minutes (memory).
- Every level, place and scene belongs to the books and films and is on the redesign list; we keep only the rules above.

## 5. Everything with AI

The source says there are three main enemy kinds, each with variations (search summary). Names of the real kinds are not used below.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Basic small monsters with short swords | Dangerous only in groups; rush the player; 1-2 hit strings; light health (dies to 2-3 quick hits); knocked back by any strike. | **Mud imp**: a waist-high clay goblin with a flint knife. [`goblin`] |
| E2 | Axe-wielding larger monsters | Slow windup overhead chops; medium health; staggered by fierce hit; hit harder than E1. | **Stump brute**: a hunched bark-skinned bruiser with a hatchet. [`orc_brute`] |
| E3 | Shield-carrying monsters | Hold a wooden shield forward; resist normal speed attacks; shield is broken by a fierce attack (looked up); then weak. | **Plank back**: a beetle-armoured figure with a door-sized shield. [`giant_beetle`] |
| E4 | Bow and crossbow monsters | Stand at range on walls and balconies; shoot when in sight; retreat if you close in; light health. | **Thorn slinger**: a spindly thorn-bush creature that flings seeds. [`carnivorous_plant` small] |
| E5 | Heavy elite fighters (larger variant) | Walk steadily; 2-3 hit strings with big weapons; block with a shield sometimes; heavy health. | **Rootguard**: a tall figure of woven roots with a stone maul. [`stone_golem` smaller] |
| E6 | Berserker-type monsters (memory) | Run in, ignore parries, long swings; medium health. | **Gnash hound**: a barrel-chested snarling hound-kin. [`wolf` upright] |
| E7 | Ladder and siege crew (the defence levels, memory) | Climb ladders onto walls and drop in; push a ram at the gate; spawn in waves every 20-30 s (memory). | **Scramble crews** [`rat` x3 packs on ladders]. |
| E8 | Cave monster (boss, two stages) | Big club swings and slams in a small room; breaks free of chains in stage 2; weak to the killing move. | **Cairn tramp**: a slab-shouldered trundling giant. [`armoured_ogre`] |
| E9 | Pale captain (boss, two stages) | Strong sword and shield; stage 1 blocks and counter-strikes; stage 2 goes berserk after losing health (search summary: two stages). | **Hollow Warden**: a pale hollow-armoured knight. [`haunted_armour`] |
| E10 | Other three bosses (memory) | Each a big piloted or ridden brute with a gimmick; all end at a bar. | **Thornfather**, **Tuskrunner**, **Crowned Husk**: new bosses on the stone-golem, boar and wraith models. |
| E11 | Allied non-player fighters | Fight beside you in the defence levels; walk the line; weak. | **Garrison men** [`h_soldier`, `s_knight`]. |
| E12 | Friendly heroes not controlled | Appear in scripts as helpers beside you; follow a path. | **Travelling companions** [actors]. |

## 6. Goals and achievements

- Win: finish the 16 levels; replay with every hero for unlocks. Lose: health at 0 restarts the level at its last checkpoint (memory).
- Side goals: top ratings in every level, buy every upgrade, play every level with every hero, unlock all film clips.

Achievement kinds (ours): first level cleared; reach Excellent; reach Perfect; keep Perfect for a whole fight; break a shield with a fierce hit; parry 10 times; use the killing move 25 times; charge a devastating attack through five foes; clear a level without being hit; first boss down; each boss down; first two-stage boss without a heal; unlock the third hero; buy a combo; buy every combo of one hero; max health upgrade; finish with each hero; replay as the king figure; win the siege with the gate intact; finish on hard.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, "Lord of the Rings", "Two Towers" | "The Standing Road" (record name) |
| All characters (the three heroes, the king figure, the allies, the villains) | Our own travellers: Rowan (swordswoman), Ash (archer), Brann (axe-bearer) and an old king figure "Old Marl" |
| The monsters, by name and kind (orcs, uruk-hai, trolls, goblins and all others) | E1-E10, own creatures |
| Every place (mines, the plains, the fortress, the forest) | A mine, a marsh road, a standing-stone forest, a hill-fort, all invented |
| The story and the films' scenes, quotes and the cinematic clips | Our own simple story told in text cards; no film clips |
| Music and sound | Our own loops |
| The 16-level order and each level's route | Our own routes, same counts and pacing |

Not-allowed list: every name, place, creature kind and quote from the books or the films; the actors' likenesses and any film footage; the level sequence; the soundtrack; the original combos' button chains copied level for level (our combo lists are our own).

## 8. Match against what we already have

Base: block sandbox for combat AI, third-person camera from the walking sim. The two do not combine yet; the sandbox is first person with one swing kind, one armour slot, no blocking.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 third-person camera | follow camera at fixed offset (walking sim) | 55 | Add behind-the-hero view for fights. |
| M2 linear levels | fixed level and `next` chain | 55 | Chain exists, unused; levels are hand-built. |
| M3 movement | walk 4 m/s, jump | 60 | Add the back-jump. |
| M4 quick attack | melee 0.45 s, 3.5 m | 40 | Needs a combo string and a swing arc. |
| M5 fierce attack | none (one swing kind) | 20 | New heavy attack with shield-break. |
| M6 ranged attack | bow arrows 2-8 damage | 55 | Third-person aim; a bow hero uses it. |
| M7 killing move | none | 5 | New finisher. |
| M8 parry | none | 0 | New timed block. |
| M9 knockback | creature knockback 5 m/s | 70 | Already; make it a button. |
| M10 jump back | none | 0 | New. |
| M11 charged attack | `area` attack | 35 | Hold-to-charge area strike. |
| M12 hero combo lists | none | 0 | Data plus a combo reader. |
| M13 hero differences | tools with dmg, streamer actors | 35 | Per-hero stats table. |
| M14 unlock third hero | achievements per prompt | 40 | Unlock by a flag. |
| M15 replay as king | none | 5 | Another actor and unlock. |
| M16 single-hero level | fixed record | 70 | Data. |
| M17 performance grade | stats counters | 25 | New live combo-meter. |
| M18 perfect status | none | 5 | Timed buff. |
| M19 experience | xp orbs and levels | 60 | Add level gates to upgrades. |
| M20 end-of-level points | achievements | 30 | New screen and points. |
| M21 upgrade shop | crafting screens, trade list | 40 | The click screens exist; a new shop. |
| M22 health | 20 hearts, hurt flash | 75 | Add health pickups (food works). |
| M23 shielded enemies | none (one armour value) | 10 | New block rule per creature. |
| M24 group fights | hostile spawns caps 8 | 40 | Placed groups and arena lock are new. |
| M25 bosses | boss code and bar, no creature uses it | 45 | Add phases. |
| M26 siege levels | none (no waves) | 10 | New wave spawner. |
| M27 invented level | none | 30 | A hand-built level. |
| M28 film clips | none | 0 | Text cards only. |
| M29 end screen | LEVEL CLEAR text | 40 | Add stats. |
| M30 save | `levels.json` progress | 50 | Add heroes and points. |
| M31 difficulty | none | 15 | Data. |
| M32 bonus content | none | 0 | Skip. |
| M33 destructible pieces | block break, chest drop | 50 | Break props for pickups. |
| M34 interactive set pieces | lever, doors, ladders | 60 | Exist as blocks. |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 small swordsmen | `goblin` model, hostile hit 1/s | 60 | Add the group rush and a faster string. |
| E2 axe brutes | `orc_brute` model, windup attacks | 65 | Windup data attack. |
| E3 shield bearers | none | 15 | New block rule. |
| E4 ranged slingers | ranged creature bolts | 65 | Fixed-post posture is new. |
| E5 heavy elites | boss slam | 50 | Data. |
| E6 berserkers | hostile chase | 55 | Data speed. |
| E7 siege crews | none | 10 | New ladder-climb waves. |
| E8 two-stage cave boss | boss slam/volley | 45 | Phases. |
| E9 two-stage captain | none | 20 | Block-and-counter AI plus phase. |
| E10 three other bosses | boss code | 40 | Data plus models. |
| E11 allied fighters | tamed pet fights | 55 | Scripted allies in a level. |
| E12 companion heroes | pet follow | 50 | Same. |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Linear 16-level chain | `next` chain | 55 | Data plus levels. |
| Mine, marsh, forest, fort themes | level pieces | 80 | Rock, tree and wall pieces. |
| Siege of a fort | none | 15 | Wave spawner and ladders. |
| Upgrade between levels | none | 40 | Screen. |
| Soundtrack | two loops | 25 | New loops. |

Counts: mechanics 34, AI 12, features 5 = 51 rows. At 80 or more: 1 of 51 (2%).

## 9. To build (everything under 80)

Code
1. Third-person melee with a combo reader, fierce and charged attacks, parry, back-jump, killing move (M4, M5, M7, M8, M10, M11, M12).
2. Shield and block rules for enemies, arena locks and placed groups (E3, E9, M23, M24).
3. Live performance grade, perfect status, end-of-level points and an upgrade shop (M17-M21).
4. Wave spawner with ladders for siege levels (E7, M26).
5. Boss phases and a block-and-counter AI (E8-E10, M25).
6. Hero selection and unlocks (M13-M16, M30).

Model / art
- Mud imp, stump brute, plank back, thorn slinger, rootguard (retinted existing models).
- Three travellers and the old king (re-dressed actors).
- picture wanted: the siege fort layout seen from above.
- picture wanted: the performance-meter HUD.

## 10. Not verified

- Looked up: Wikipedia (heroes, move types, grading names, levels count via a review, unlock rules, FMV, release); a newspaper review (16 levels, 5 bosses, upgrades); web-search summaries of previews and fan sites (shielded enemies, siege spans three levels, two-stage bosses).
- From memory: the health system, the exact enemy kinds beyond three, what the other three bosses are, wave timing, combo string length, difficulty modes, game length, extras (all marked).
- Our project: scores from `library/titles/WHAT_WE_HAVE.md`; no code opened.
- For the owner: every creature and character here is the books' and films' and replaced; the game's mechanics are kept. The siege levels need a wave system we do not have.
