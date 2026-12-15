# Breakdown: Castle Crashers (2008, 1-4 player co-op side-scrolling brawler; the other knights are AI)

Facts looked up: Wikipedia article (release dates, platforms, modes, characters, mechanics, insane mode, enemy kinds, ending) and web-search result summaries (stat effects, boss count, level order from a ranking article). Fandom, GameFAQs and similar refuse reads; trueachievements and tvtropes answered 403. Our side from `library/titles/WHAT_WE_HAVE.md`.
"(memory)" marks numbers I could not confirm. Edition covered: the 2008 original and its 2012-2019 re-releases; paid add-on characters are left out.

## 1. Core idea

A cartoon beat 'em up. One to four knights walk left to right along a flat lane (a little depth, so you can step up and down), pound waves of enemies with light and heavy hits and chained combos, spend a magic bar, and end each level with a boss. Between levels you pick the next stage on an overworld map, shop for weapons, and every kill adds experience; each level gained gives points to put in four stats. Animal orbs give a small companion, food heals. Replayability is gear, levels up to 99 and a harder 10x mode. Cannot be removed: the side-scrolling lane, the four-character co-op feel (here with AI partners), the combo-plus-magic combat, the stat levelling and the boss at the end of each stage.

## 2. Mechanics

### Camera and view
- **Side-scroller lane**: the screen scrolls right as you clear a fixed wave; the view locks until every enemy of the current wave is beaten, then an arrow tells you to go on. A shallow depth strip lets you step toward and away from the camera (memory).
- **Overworld map**: a flat map with stage icons, shops and an arena; you move a marker between stages.

### Movement
- **Run, jump, double-jump-less hop**: walk along the lane, jump; lateral speed depends on the Agility stat (verified: Agility affects running speed).
- **Roll/dodge**: none as a button; you block and juggle instead (memory).
- **Block**: a held guard that absorbs hits and can be broken (memory).
- **Climb and ride**: ladders and a few set pieces; riding on animals in some stages (memory).

### Combat
- **Light and heavy attacks**: one button for fast hits, one for stronger ones; chains of both make named combos, some unlocked at certain level advances (verified that combos exist and some unlock by level).
- **Air juggle**: heavy hits launch small enemies; you can follow up in the air (memory).
- **Magic**: each knight has one magic type (verified: red lightning, green poison cloud, blue ice shards, 4 starters); a magic bar fills slowly by itself (verified: regenerating) and fills faster with the Magic stat (verified).
- **Bow**: a ranged weapon type (Agility helps bow, verified).
- **Weapons**: many, bought, found in stages or dropped by bosses; each adds and removes stat points (verified: example weapon trades Agility for Magic and Defense).
- **Animal orbs**: pets that follow you and give a small bonus (verified: companions exist); the exact bonus per animal is not confirmed.
- **Food**: items that heal; sandwiches make you muscular for a time, which raises attack and lets you open certain doors (verified).
- **Revive**: a downed player can be revived by a partner (verified).
- **Health**: one health bar; Defense gives more health and less damage taken (verified).

### Resources and progression
- **Experience and levels**: levels up to 99 (verified); each level gives points for four attributes (verified): Strength (physical damage), Magic (magic damage and bar speed), Defense (health and less damage taken), Agility (speed and bow) (verified).
- **Coins**: dropped by foes, bosses and chests (verified); spent at the overworld shop on weapons, food, orbs (memory).
- **Insane mode**: unlocked after the game is won; enemies and bosses 10x stronger, an Insane shop (verified).
- **Arena**: separate fight rounds, also unlocks a villager character (verified); a few other minigames exist per platform (verified: All You Can Quaff, Volleyball, Back Off Barbarian) and are not our target.

### World rules
- **Fixed waves per stage**: enemies enter from the sides at set points (memory); some stages end with a gauntlet of several bosses (verified: the last stage has four).
- **Item chests and secrets**: breakable boxes, hidden rooms (memory).

### Saving and UI
- **Save**: automatic after each stage; unlocked stages and characters persist (memory).
- **HUD**: per player: portrait, health bar, magic bar, level and experience bar; money at the top (memory).

## 3. Themes and features

- Tone: crude, slapstick fairy-tale heroics, bright flat colours, silly sound effects.
- Places: forest, a fort, a lava cave, a swamp, a factory, a frozen castle, an alien ship, a temple under water (stage kinds from the ranking article).
- Modes: story co-op, arena, insane replay.
- Feature: a big joke ending with a comic reveal (verified in outline).

## 4. Level layout and count

- **Layout style**: each stage is a long left-to-right strip split into screens; waves lock the screen; one boss arena at the end; one or two side secrets.
- **Counts**: about 12 story stages (the ranking article reaches "chapter 12, the final battle"; total from memory), 21 bosses across versions (verified), final stage 4 bosses (verified), a handful of arena stages (memory).
- **Progression and gates**: the overworld unlocks the next stage after the boss; a few stages are optional; the arena unlocks from the map; insane mode unlocks after victory.
- **Run length**: story about 4 hours solo, around 10 minutes per stage (memory).
- **Pacing**: simple grunts first, then a boss every stage; new enemy kinds roughly every stage.

## 5. Everything with AI

Replacement rule: keep behaviour mechanics, become something else.

### Enemies (grouped)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Barbarian grunt (the basic melee foe, many variants with different weapons) | Walks at you, swings a short melee attack with a windup, steps back after a hit; about 3-6 hits to kill (memory); comes in packs. | `goblin` |
| E2 | Thief and sneaky pickpocket kinds | Faster, lower health, jumps in from the sides; weak melee; some throw things (memory). | `imp` |
| E3 | Large brute (troll, with a hulking club kind) | Slow, big health, heavy swing with a long windup, knocks you down; appears in groups of one or two (memory). | `armoured_ogre` |
| E4 | Ranged thrower/archer foes | Keeps distance, throws or shoots a projectile every few seconds; dies to a few hits. | `skeleton_warrior` (bone archer behaviour) |
| E5 | Skeletons and their beefy variant | Shamble in, tough, short stagger; the beefy ones take more hits and ignore small knockback (memory). | `wrapped_shambler` |
| E6 | Ninja pirate kinds (fast cutthroats) | Dash in, fast combos, jump back; medium health. | `wraith` |
| E7 | Fish-man kinds in the water stages | Wades in, short lunge attack, half health when out of water (memory). | `crab` |
| E8 | Alien and robot kinds on the ship | Ranged beam/shot, floating, some spawn in cluster (memory). | `tiny_ufo`, `security_drone` |
| E9 | Cultist, demon and imp kinds (magic casters) | Cast a fire or area spell with a visible windup; flee when you close in. | `fire_sprite` |
| E10 | Slimes | Slow hop, split into smaller ones on death (memory), low damage. | `slime` |
| E11 | Bats and flying nuisances | Swoop in, bite, return up; die to one or two hits. | `jellyfish` (floating, drifting at you) |
| E12 | Giant insects and crawlers | Low, quick chargers, weak to hits from above. | `scorpion` |
| E13 | Bears and animal foes (including ridden ones) | Charging rush, bite; heavy health. | `boar` |
| E14 | Frozen/cold kinds in the ice castle | Throw ice or freeze, slide; slow when hit by fire. | `ice_elemental` |
| E15 | Exploding foes | Run at you and burst (area damage); dies in the blast. | `hover_mine` |
| E16 | Shielded foes | A guard that blocks front hits until broken by heavy hits. | `haunted_armour` |
| E17 | Cyclops grunts and mini-boss kinds | Big single-target stomp, slow. | `stone_golem` |

### Bosses (each stage's boss; pattern covers every one)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Giant war machine (barbarian stage mini-boss) | Rolls and slams along a lane, weak point at the front. | `mech_walker` |
| B2 | Troll Mother | Huge melee, summons small trolls, stomps ground waves. | `armoured_ogre` (large version) |
| B3 | Cyclops | A big single eye; slams, throws boulders, a laser-like gaze (memory). | `stone_golem` and `floating_eye` |
| B4 | Sock-puppet dragon-type lava boss | Breathes a fan of fire, tail sweep, flies short hops. | `wyrm` |
| B5 | Industrial machine-prince boss | Mechanical combo; spawns minions. | `robot_guard` (large version) |
| B6 | Alien boss | Hovers, shoots a spread, ground pound. | `tiny_ufo` (large version) |
| B7 | Frost King | Slow heavy slam, ice wave, summons ice kinds. | `ice_elemental` (large version) |
| B8 | Medusa-like boss (memory: a stone-gaze boss) | Gaze freezes you briefly; snake-hair attacks. | `carnivorous_plant` |
| B9 | Necromancer boss | Summons skeletons, casts bolts, teleports. | new model: tall robed lamp-faced figure |
| B10 | Final wizard (multi-form) | Several phases: magic bolts, summon, a big monster form. | new model: tall star-hat ghost |

### Allies and the others

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | The other 3 knights in co-op (other players) | Bot: stays within a screen of you; attacks the nearest enemy; chains 3-hit combos; casts magic when its bar is full and 3 or more foes are close; blocks big windups; picks up food when under half health; revives you when standing next to you (about 2 seconds); never leaves the lane lock. | new models: three armoured heroes in different colours, plain unlicensed shapes (not the original's knights) |
| A2 | Animal-orb companions | Follow within 3 m, attack or give a small bonus; no health. | `bird`, `fish`, `rat` (as floating pets) |
| A3 | Shopkeepers, king, princesses, the wizard | Static NPCs with a dialogue bubble. | new model: plain stall keeper; new king model |

## 6. Goals and achievements

- **Goal**: clear stages, defeat each boss, win the final fight, save the royal people. **Lose**: all knights down; a downed knight is revived or the stage restarts from its start (memory).
- **Achievement kinds**: 1. clear first stage; 2. defeat a boss; 3. reach level 10, 25, 99; 4. use every magic type; 5. win without taking damage in a wave; 6. revive a partner; 7. earn a coin total; 8. buy a weapon; 9. own an animal pet; 10. finish a stage solo; 11. win arena; 12. unlock a hidden character; 13. eat a sandwich and open a door; 14. beat the last stage; 15. beat insane mode; 16. find all secret rooms; 17. juggle an enemy for many hits; 18. kill many enemies in one combo; 19. clear all boss stages without dying.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the four starting knights and their colours and magic names | Our own heroes and magic named in our own words (new models and `tune.json`) |
| Every enemy and boss name and look (barbarians, trolls, cyclops, Frost King, Evil Wizard, Troll Mother, sock-puppet dragon) | Section 5 replacements; our own names |
| Each named stage and its layout, boss arena, gags | Our own stages as style, rules and counts |
| Animal orb kinds and their exact bonuses | Our pets (section 5, A2) |
| Weapon list and stat values of each | Our own item list in `items.json` |
| Story, king, princesses, the ending gag | Our own story |
| Music, voices, art style | `sounds.json`; our PS1 style |
| Characters from cross-over games unlocked inside | Left out |

Not-allowed list for a building agent: no copy of a stage, enemy roster, boss, weapon or orb list, the ending, knight design, music or sound; keep only the mechanics: lane scroller, wave lock, combos, regenerating magic bar, four stats to level 99, boss per stage, 10x replay.

## 8. Match against what we already have

Base it would run on: **walking sim** (a fixed level of `items`, `cam.offset` to the side with `mover.lock`) for the lane, with combat, health and creature AI pulled across from the **block sandbox**. WHAT_WE_HAVE says combat, health and enemies exist only in the sandbox (first person), and no record uses a side-scroller.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side-scroll lane camera | side-scroller via `cam.offset` and `mover.lock` | 30 | Add look-ahead and bounds |
| M2 Run, jump on the lane | walking-sim mover | 55 | Lane lock, small depth |
| M3 Light/heavy combos | one swing kind in `_dig` | 20 | Combo state machine |
| M4 Air juggle, launch | creature knockback | 25 | Vertical launch, hold in air |
| M5 Magic bar and spells | none | 5 | Meter plus 4 attacks |
| M6 Block and guard break | none | 0 | Guard state |
| M7 Bow | `bow.cpp` | 45 | Side-view aim |
| M8 Weapons with stat trades | tools in `items.json` | 40 | Data plus stat fields |
| M9 Animal orb pets | taming `_pet` | 45 | Pet follows, bonus |
| M10 Food and sandwich buff | food item | 55 | Buff timer |
| M11 Health and Defense | health 20, armour | 40 | Scale |
| M12 Levels to 99 and four stats | experience level | 30 | Spend points |
| M13 Coins and shop | trading list | 25 | Currency, shop screen |
| M14 Revive partner | none | 5 | Revive action on AI |
| M15 Fixed waves with screen lock | none | 5 | Trigger records |
| M16 Insane x10 mode | creature traits in record | 60 | Multiplier data |
| M17 Arena mode | none | 10 | Wave script |
| M18 Overworld stage map | level chain `next` | 40 | Map screen |
| M19 Save per stage | sandbox save | 45 | Per-stage JSON |
| M20 Achievements | `achievements.cpp` | 70 | Data plus counters |
| M21 Pause and options | `pause_menu` | 85 | Data |
| M22 Co-op AI partners | sandbox pet AI | 25 | Partner bot |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Grunt | `goblin`, hostile melee | 55 | Windup via data attack |
| E2 Fast thief | `imp` hostile | 55 | Data speed |
| E3 Brute | `armoured_ogre`, boss slam | 55 | Data windup |
| E4 Ranged | `skeleton_warrior` ranged | 80 | Tune range, reload |
| E5 Skeleton tough | `wrapped_shambler` | 60 | Tune |
| E6 Ninja dash | `wraith` | 35 | Dash attack |
| E7 Fish-man | `crab` | 40 | Lunge |
| E8 Alien ranged | `security_drone` | 45 | Hover shooter |
| E9 Caster | `fire_sprite` | 40 | Spell attack |
| E10 Slime split | `slime` | 55 | Split on death |
| E11 Flyer | `jellyfish` | 45 | Swoop |
| E12 Crawler | `scorpion` | 60 | Tune |
| E13 Charger | `boar` | 55 | Charge attack |
| E14 Cold kinds | `ice_elemental` | 35 | Freeze attack |
| E15 Exploder | `hover_mine`, boomer area attack | 70 | Area self-destruct data |
| E16 Shielded | `haunted_armour` | 25 | Guard block |
| E17 Cyclops grunt | `stone_golem` | 50 | Stomp |
| B1-B10 Bosses | `_boss` slam and volley, dragon | 35 | Per-boss patterns, phases (no phases exist) |
| A1 AI knights | pet AI | 25 | Partner bot |
| A2 Orb pets | `_pet` | 45 | Bonus perks |
| A3 Shopkeeper/king | villager | 30 | Dialogue box (none exist) |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 About 12 stages | fixed level records | 40 | Build set of level records |
| F2 Overworld unlock chain | `next` | 40 | Map |
| F3 Boss at each end | `_boss` code | 40 | Boss arena trigger |
| F4 Bright cartoon look | PS1 renderer | 30 | Palette and outlines |
| F5 Co-op count 4 | none | 10 | Bots only |
| F6 Shops, weapons list | `items.json` | 40 | Data |
| F7 Arena stages | none | 10 | Waves |
| F8 Music and sound | sound ids | 50 | New tracks |

Counts: mechanics 22, AI 21, features 8 = 51 rows. At 80 or more: 3 of 51 (6%).

## 9. To build (everything under 80)

### Code
1. Side-scrolling lane with screen-lock waves and spawn triggers (lifts M1, M2, M15, F1, F3, E1-E17).
2. Combat core in a side view: combo state machine, juggle, block, health scaling (M3, M4, M6, M11).
3. Boss patterns with phases (B1-B10, F3).
4. Stat levelling screen and coin shop (M12, M13, F6).
5. Magic bar with 4 attacks (M5).
6. Partner AI bots with revive (M14, M22, A1).
7. Overworld map and per-stage save (M18, M19, F2).
8. Dialogue box for NPCs (A3).

### Model / art
- Three new hero models and two NPC models; a necromancer-like boss and a wizard boss.
- picture wanted: a side-view stage with a locked screen, for lane scale.
- Cartoon outline tune for the PS1 renderer.

## 10. Not verified

- Looked up: Wikipedia (dates, modes, stats, enemy kinds, insane mode); web-search summary for stat effects and 21 bosses; a ranking article for the order of stages 2-12.
- From memory: stage count (about 12), block and roll details, pet bonuses, shop contents, combo names, HP of foes, run length, save behaviour, the depth strip.
- Our project: only `WHAT_WE_HAVE.md` read; no code opened.
- For the owner: boss gimmicks (a stone-gaze boss, multi-form wizard) are close to trademarks; mechanics kept, look changed.
