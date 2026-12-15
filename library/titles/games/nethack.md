# Breakdown: NetHack (1987 first release; numbers from the 3.6 source, single player, turn-based)

Facts came from the public source on GitHub (NetHack 3.6 branch: `dat/dungeon.def`, `src/eat.c`, `src/pray.c`, `src/u_init.c`, `include/monsym.h`, `include/trap.h`, `include/rm.h`, `include/global.h`, `include/hack.h`), the 3.6 Guidebook text, and Wikipedia. NetHack Wiki gave only partial text. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.
Numbers marked "(memory)" could not be found. No page text addressed me.

## 1. Core idea

A turn-based dungeon crawl on a grid of text symbols. You pick a role, enter a dungeon of rooms and corridors with a new random layout each game, and descend through hundreds of kinds of monster and thousands of item interactions, hoping to fetch a special item from the bottom and carry it up and out. Every move is one turn; monsters take turns by speed; death is permanent. Its depth comes from rules that interact (food, prayer, luck, identification of unknown items, shops, altars, traps). Cannot be removed: turn-based grid play, a freshly random dungeon each run, unknown items you test at risk, hunger as a clock, permanent death, and a very large pool of monsters with special attacks.

## 2. Mechanics

### View and movement
- **Top-down grid map**: 80 columns by 21 rows per level (`global.h`: COLNO 80, ROWNO 21; the last read from the header, 21 rows from `global.h`). One symbol per square.
- **Turn-based movement**: eight directions, one square a turn; run and travel commands (Guidebook). Speed 12 is normal; faster or slower creatures move more or less often (memory for the exact scheme; `monst.h` shows slow and fast flags).
- **Levels persist** for the whole game (Wikipedia).
- **Terrain kinds**: 36 types: stone, walls and corners, tree, secret door, secret corridor, pool, moat, water, drawbridge up and down, lava, iron bars, door, corridor, room floor, stairs, ladder, fountain, throne, sink, grave, altar, ice, air, cloud (`rm.h`).
- **Traps**: 22 working kinds plus a vibrating square marker (`trap.h` TRAPNUM 24 including the no-trap slot and the marker): arrow, dart, falling rock, squeaky board, bear trap, land mine, rolling boulder, sleeping gas, rust, fire, pit, spiked pit, hole, trap door, teleport, level teleport, magic portal, web, statue, magic, anti-magic, polymorph.
- **Encumbrance**: six levels, from unencumbered to overloaded (`hack.h`); max carry cap 1000 (`MAX_CARR_CAP`).

### Combat
- **Melee**: walk into a monster to attack with the wielded weapon or bare hands (Guidebook). To-hit and damage depend on weapon skill, strength, luck and level; the formulas are in `uhitm.c` (not read: memory).
- **Ranged**: throw (t), fire (f) with a quiver, apply a bow or a sling; arrow range follows `BOLT_LIM` 8 for bolts (`hack.h`).
- **Spells and wands**: cast (Z), zap (z) (Guidebook); a spell costs energy (memory for costs).
- **Weapon skills**: a role-based skill cap per weapon type, advanced with training and slots (memory).
- **Armour**: slots for body, cloak, helm, gloves, boots, shield, shirt (memory); armour class lowers the chance to be hit.
- **Hit points and levels**: you start at experience level 1 (`u_init.c`); the cap is level 30 (memory); hit points rise per level by role and race (memory).
- **Special monster attacks**: poison, drain, steal, engulf, gaze, breath, level drain, rust, petrification (memory for the full list).

### Resources, crafting and items
- **Inventory**: up to 52 letter slots (memory).
- **Starting inventory**: 4 to 10 entry groups per role (`u_init.c`: Archeologist 8, Barbarian 4, Caveman 5, Healer 10, Knight 8, Monk 9, Priest 7, Ranger 6, Rogue 6, Samurai 5, Tourist 7, Valkyrie 4, Wizard 8).
- **Unidentified items**: potions, scrolls, wands, rings and amulets appear with random appearances each game; you learn them by use, price in shops, or scrolls (Guidebook; the count of each class is memory).
- **Curses**: items may be cursed, uncursed or blessed (`eat.c` shows rot and nutrition depend on it).
- **Enchantment, identify, enchant armour, remove curse**: scrolls and potions change this (memory).
- **Engraving and Elbereth**: an engraving scares most monsters (memory for the rule).
- **Crafting**: no crafting tree; some combinations exist (dip a weapon in a fountain, alchemy by dipping potions) (memory). Wand engraving identifies some wands.
- **Shops**: shopkeepers buy and sell; price depends on charisma and item (memory); a shopkeeper blocks the door if you carry a pick-axe (memory).
- **Altars**: sacrifice corpses for gifts; drop items to learn if cursed (memory).

### Survival and time
- **Hunger**: you start with a nutrition of 900. Above 1000 satiated, above 150 normal, above 50 hungry, above 0 weak, 0 or less fainting (`eat.c`). Each move costs 1; regeneration, hunger-ring, conflict, rings and amulets cost extra on set turns (`eat.c`: rings on moves 4 and 12 of 20, amulet on 8 and 16). Choking risk begins at 2000, a warning at 1500 (`eat.c`).
- **Food**: food ration 800, lembas 800 (1000 for elves, 600 for orcs), cram 600 (700 for dwarves) (`eat.c`). A corpse's value is its monster's own nutrition; corpse rot value is its age divided by 10 + rn2(20) turns; above 5 it is tainted (deadly sickness in 10-19 turns), above 3 mild sickness likely (`eat.c`). Eating time for a corpse is 3 + weight/64 (`eat.c`). Lizards, lichens never rot (`eat.c`).
- **Prayer**: you start with a prayer timeout of 300 (`u_init.c`). A prayer is safe if the timeout is 0 with no trouble, under 100 with minor trouble, under 200 with major trouble, and luck is not negative and your god is not angry (`pray.c`). Success resets the timeout to rnz(350); praying too soon adds rnz(250), lowers luck by 3 and may anger the god (`pray.c`). Major trouble: stoning, slime, strangling, lava, sickness, starving, low hit points (HP at most 5 or under 1/5 to 1/9 of max, rising with level), lycanthropy, and others, 14 kinds; minor trouble: 11 kinds (`pray.c`).
- **Luck and alignment**: hidden values; many actions change them (killing peacefuls, praying too soon, breaking mirrors) (`pray.c`, memory for the list).
- **Poison, sickness, lycanthropy, stoning, sliming**: timed conditions with cures (memory).
- **Death and the game over**: one life; a high score list is kept (memory). An amulet of life saving gives one more life (memory).

### World rules
- **Dungeon structure**: see section 4.
- **Random level generation**: up to 40 rooms per level (`global.h` MAXNROFROOMS 40), joined by corridors, with doors, stairs, features, items and monsters placed at random (memory for the placement rules).
- **Special levels**: fixed, hand-made levels in the main dungeon and branches (Oracle, big room, Medusa, Castle, Valley, wizard's tower, quest, Sokoban, etc.) (`dungeon.def`).
- **Peaceful monsters**: a monster of your alignment is often peaceful (Guidebook).
- **Pets**: a starting pet follows, fights, steals from shops (memory); you may tame others.
- **Shapeshifting and polymorph**: you can polymorph into monsters (memory).

### Saving and UI
- **Save**: save and quit (S); one save per player name (memory).
- **Interface**: text map, status lines at the bottom (hit points, power, armour class, level, hunger, burdened), a message line, menus, a help key (Guidebook).
- **Score**: gold and valuable gems carried out add to score (Guidebook); full formula (memory).
- **Options**: dozens; autopickup, number pad, symbol sets (memory).

## 3. Themes and features

- A fantasy underworld of caves, mines, towns, temples, a puzzle vault, a jungle of fighting monsters, a hellish lower realm, and a plane-crossing end game; playful jokes and references, fountains and wishes.
- Tone: darkly funny, harsh, a sandbox of rules; many deaths come from silly causes.
- Modes: normal, explore (practice, no score) and wizard (debug) (memory); a challenge-style conduct system (no killing, vegetarian) (memory).
- Version: 3.6 here; a newer major 5.0 exists (Wikipedia: May 2026) and was not read.

## 4. Level layout and count

- Dungeon layout rule: the Dungeons of Doom is a stack of random rooms and corridors levels, 25 plus a random span of 5 (`dungeon.def`: base 25, range 5).
- Branches (`dungeon.def`):
  - Gnomish Mines: base 8, range 2, entered from level 2 to 4 of the main dungeon (branch at base 2, range 3). A mining-town level at 3 to 4 into it and a final level at the bottom.
  - Sokoban: 4 levels, entered upward from the level just below the Oracle's level.
  - The Quest: 5 plus up to 2 levels, entered by a magic portal on a level 6 to 8 below the Oracle's.
  - Fort Ludios: 1 level, entered by a portal on a level at 18 plus a range of 4.
  - Gehennom: 20 plus up to 5 levels, entered through the Castle; starts with the Valley; its bottom is the sanctum; mid special levels include a demon lord's lair and a wizard's three-level tower; fake wizard towers near the bottom.
  - Vlad's Tower: 3 levels, up from Gehennom.
  - The Elemental Planes: 6 slots (a dummy one), entered from the bottom of the main dungeon, with astral, water, fire, air and earth.
- Main-dungeon special levels with set slots: a rogue-tribute level (15 + 4), the Oracle level (5 + 5), a big room (10 + 3, only sometimes), Medusa (5 up from the bottom plus a range of 4), the Castle (the last main level) (`dungeon.def`).
- Pacing: levels one to four are easy; the Mines and Sokoban are side tracks; the Oracle at about level 5-9; from there it gets steeper; the Castle ends the main dungeon; the Gehennom run is longest.
- Progression and gates: no keys are needed to go downstairs; a wand or a trapdoor can skip levels; the Castle needs a drawbridge crossing; Gehennom needs the Castle trapdoor; the amulet is behind the Gehennom levels; the final ascent goes back up with the amulet through the planes (Wikipedia: fetch the amulet from the lowest level and offer it).
- Run length: a win takes tens of thousands of turns and many hours (memory); a typical death run is 30 minutes to a few hours (memory).
- Never copied: specific special-level maps (Sokoban puzzles, the Castle, Medusa's island, the quest levels). Record only the rule: a hand-made fixed layout at a data-given depth.

## 5. Everything with AI

The roster has 60 monster classes (`monsym.h`: 60 symbols counting the invisible marker and the class list) and about 380 kinds (memory). Because the roster is very large it is grouped by behaviour pattern. Every replacement keeps its pattern's mechanics (senses, speed, attack type, damage class, special effects, where it appears) and is a different thing. Per-kind numbers come from `monst.c`, not read: memory.

Shared rules: monsters generate at level creation and then at random while you play (about 1 chance in 70 each turn, 1 in 50 below the Castle; memory); each has a level, speed, armour class, attacks list and flags; they notice you by line of sight, noise and smell flags (memory); most chase, some flee when hurt, some are always peaceful for your alignment.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Ants and bees (class a) | Fast (about 18), small, bite with poison or sting; swarm in groups | **Spore wasps** [`wasp_swarm`] |
| E2 | Blobs, jellies, puddings, fungi (b, j, P, F) | Never move or move slowly; passive damage when you hit them (acid, cold, shock, sleep, rust) or a stinging touch; some split when hit with iron | **Wobble drops** [`slime`] splitting; **Puffballs** [`spore_puff`] static |
| E3 | Dogs, cats, other four-legged beasts (d, f, q, u) | Fast, bite, charge; packs; can be tamed with food | **Pack hounds** [`wolf`], **Dusk hounds** [`shadow_hound`], **Scrub boars** [`boar`] |
| E4 | Floating eyes and other gaze monsters (e) | Never attack by touch; passive gaze paralyses if you hit it while seeing; some gaze actively | **Veined eye** [`floating_eye`] |
| E5 | Gremlins, imps, minor demons (g, i, &) | Small, fast, steal, curse, tamper with items; some multiply in water | **Pot imps** [`imp`] |
| E6 | Humanoids (h) | Mixed: dwarves dig and hit hard; hobbits weak; mind flayers eat brains | **Cave goblins** [`goblin`], **Slab diggers** [`stone_golem`, `orc_brute`] |
| E7 | Kobolds (k) | Weak, slow, ranged with darts; levels 0-2 | **Pit scouts** [`rat`, bipedal tint] |
| E8 | Orcs (o) and Ogres (O) | Groups; weapon users; some are heavy hitters | **Mud raiders** [`orc_brute`], **Boggy giants** [`armoured_ogre`] |
| E9 | Gnomes (G) | Weak groups in the Mines, carry candles and pick-axes; peaceful to gnomish or dwarvish characters | **Lantern tinkers** [`goblin`, green tint] |
| E10 | Giants (H) | Slow, large, hit hard, throw boulders | **Hill colossus** [`stone_golem`, large] |
| E11 | Spiders and centipedes (s) | Poisonous bite, some weak, one giant that is fast and deadly | **Web crawlers** [`spider`], **Hive queen** [`spider_queen`] |
| E12 | Rodents (r), lizards (:) | Fast bite, small, low levels; lizards never rot | **Tunnel rats** [`rat`], **Marsh lizards** [`snake`, short] |
| E13 | Snakes and nagas (S, N) | Poison bite, coil, some hide under objects | **Flat serpents** [`snake`], **Scale wyrm** [`wyrm`] |
| E14 | Zombies, mummies, ghosts, wraiths, vampires, liches (Z, M, ' ', W, V, L) | Undead: slow shamblers; wraiths and vampires drain levels; liches cast spells | **Shamblers** [`zombie`, `wrapped_shambler`], **Hollow wraith** [`wraith`, `ghost`], **Bone mage** [`skeleton_warrior`, robe] |
| E15 | Dragons (D), winged angels (A) | Large, fly, breathe or cast; guardian level | **Wyrm kings** [`wyrm`, `dragon_red` recolour]; **Watchers** [`gargoyle`] |
| E16 | Nymphs (n), leprechauns (l) | Steal an item or gold and teleport away; leprechaun dodges | **Pickers** [`goblin`, `imp` tinted] |
| E17 | Mimics, piercers, trappers (m, p, t) | Hide as an item or in the ceiling; attack when touched or stepped under; sticky grip | **Chest mimic** [`treasure_mimic`], **Drop jaws** [`snapping_clam`] |
| E18 | Rust monsters, xorns, umber hulks (R, X, U) | Rust or eat metal armour; phase through walls; confusing gaze | **Rust crawlers** [`scorpion`], **Burrowers** [`sand_worm`] |
| E19 | Bats and birds (B), vortices (v), lights (y) | Erratic flight; vortices engulf; lights explode into blindness | **Cave bats** [`bat`], **Whirl sprites** [`fire_sprite`], **Glow wisps** [`ghost`, bright tint] |
| E20 | Elementals and golems (E, ') | Heavy single-element bodies, a damage type, no senses to fool | **Ice elemental** [`ice_elemental`], **Flare sprites** [`fire_sprite`], **Slag mannequins** [`haunted_armour`, `stone_golem`] |
| E21 | Trolls, yetis, apelike (T, Y) | Strong hitters; trolls revive after death | **Shaggy brutes** [`yeti`], **Bog hulks** [`orc_brute`, reviving] |
| E22 | Human and "@" monsters (watchmen, guards, shopkeepers, priests, player monsters, quest leaders) | Peaceful by default; become hostile if you steal or break rules; a shopkeeper is very strong; a priest heals or sells protection | **Town keepers** [`s_gent`, `s_worker`], **Temple keeper** [`h_healer`]; quest NPCs left out |
| E23 | Demons and demon lords (&) | Summoned or Gehennom natives; strong, regenerate; lords with gifts | **Pit lords** [`imp`, `gargoyle`, enlarged], new boss look |
| E24 | Eels and sea monsters (;), jabberwocks (J), cockatrices (c) | Water-bound drowners; a cockatrice's touch petrifies; jabberwock fast and deadly | **Reef eels** [`fish`, long tint], **Stone-gazer** [`snake`, crest], **Wild Wyrmling** [`wyrm`] |
| E25 | Quantum mechanics (Q), zruties (z), mind flayers variants | Odd teleport or strange attacks | **Phase lurkers** [`ghost`] |
| E26 | Kops (K) | Appear when you break shop rules; groups with weapons | **Night guard** [`knight_enemy`, blue] |
| E27 | Unique bosses (quest nemesis, the wizard, major demons, the Riders) | Hand-placed, tough, special spells; the wizard steals the amulet and returns | **Final warden** (new model: tall robed lamp-headed keeper), others [`stone_golem`, `wyrm`, `armoured_ogre`] |
| E28 | Player pets | Follow, fight, eat, steal, grow; tamed with food or by spell | **Pet wolf** [`wolf`] (taming exists) |
| E29 | Shopkeeper, priest, guard role AI | Fixed-role non-combat AI: charge for goods, block the door, heal | New role logic with [`h_farmer`, `h_healer`] |
| E30 | Player role (13 roles, 5 races) as the avatar | Starting kit and skills; races give intrinsics (infravision, poison resist) | New avatar with a role table [people bodies] |

Count: 30 rows. Behaviour-pattern groups: swarm (E1), passive splitter (E2), pack chaser (E3), gaze (E4), stealer (E5, E16), group weapon user (E6-E9), ranged thrower (E7, E10), poison biter (E11-E13), life drainer (E14), breather (E15), ambusher (E17), eater of metal (E18), erratic flier (E19), element body (E20), reviver (E21), peaceful role (E22, E29), summoned lord (E23), water-bound (E24), teleporter (E25), law enforcer (E26), unique (E27), pet (E28). That is 22 patterns.

## 6. Goals and achievements

Goal: descend, fetch the amulet from the lowest level and carry it up through the planes to offer it (Wikipedia). Lose: you die; there is no second try.

Achievement kinds (our words):
1. Reach the second level.
2. Enter the mines.
3. Finish the puzzle branch.
4. Visit the oracle.
5. Reach level 10 depth.
6. Win a pet fight.
7. Eat without getting sick for a whole game.
8. Pray successfully.
9. Identify ten unknown things.
10. Buy from a shop.
11. Survive past turn 10,000.
12. Reach character level 10.
13. Kill a boss.
14. Enter the quest.
15. Cross the castle.
16. Enter the hell realm.
17. Get a gift from an altar.
18. Win by retrieving the amulet.
19. Win without killing anything.
20. Win with the weakest role.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and logo | New name such as "Lamp Pit" (record) |
| The 13 role names, their deities, quest leaders, nemeses and artifacts | Our own 8 roles with our own gods and items (record) |
| The five race names (some are generic words) | Generic fantasy races, our names |
| The Amulet of Yendor and its lore | The Warden's Lamp, new lore |
| Named special levels (Oracle, Sokoban, Medusa, Castle, Valley, Fort Ludios, Vlad, planes) and their maps | Our own special levels; style only (fixed hand-made layout), new puzzles |
| Sokoban puzzle chain | Our own block puzzle, new layouts |
| The exact item lists, spell lists, potion colours and scroll labels | Our own lists; keep mechanics (identify by use) |
| Monster names and looks | Section 5 names and models |
| Deity names, alignments' titles, ranks (the Rogue's title list etc.) | Our own rank titles |
| The Oracle's lines, shop names, in-jokes, death messages | Our own text |
| Soundless; ASCII symbols as the look | Our 3D PS1 models |

Not-allowed list for a building agent:
- role, deity, artifact and monster names and lists;
- special-level maps and puzzle boards;
- exact item, spell, scroll and potion lists;
- rank titles, in-game jokes and quote text;
- the Amulet story.
Generic words (sword, dwarf, hunger, prayer) may stay.

## 8. Match against what we already have

Base: block sandbox, because it has hunger, items, monsters with data attacks, taming, saving and a bot; but it is first person and real time with 1 m blocks, not turn-based on a grid. No base has a turn system, a 2D map view, unidentified items, prayer or a dungeon of rooms. A top-down grid view would be a new drawing mode on the walking-sim camera.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down grid map view | top-down `cam.offset` (no record uses it) | 25 | Fixed top view, grid snap |
| M2 Turn-based movement | none (real time at 60 steps) | 5 | Turn stepper: one action then monsters act |
| M3 Eight-way grid step | sandbox walking | 15 | Snap to cells |
| M4 Random rooms-and-corridors levels | voxel caves and `worldgen.cpp` | 25 | New level generator, 80 x 21, up to 40 rooms |
| M5 Level persistence and stairs | realm gateways | 25 | Per-level saves, stairs |
| M6 Terrain kinds (walls, doors, water, lava, altar, fountain) | blocks, `harms` lava, doors | 40 | Block kinds per cell |
| M7 Traps (22 kinds) | `harms` blocks only | 15 | Trap table |
| M8 Melee, bare hands and weapons | melee, `dmg` per item | 45 | Turn-based hit rolls |
| M9 Ranged: throw, fire, quiver | bow, arrows | 40 | Throw and fire commands |
| M10 Spells and wands | none | 5 | Energy and wand charges |
| M11 Weapon skills | none | 0 | Skill table |
| M12 Armour slots and armour class | one armour slot, % reduction | 30 | More slots, AC rule |
| M13 Hit points and experience levels | health 20, xp levels | 45 | Per-role growth tables |
| M14 Hunger (900 start, 5 states) | hunger 20 pips | 55 | Retune to nutrition 900 and thresholds |
| M15 Food and corpse rot | food items, no rot | 30 | Corpse items with age |
| M16 Prayer (timeout 300, luck, trouble) | none | 0 | Prayer state machine |
| M17 Luck and alignment | none | 0 | Hidden counters |
| M18 Unidentified items | none | 0 | Randomised appearances per game |
| M19 Curses and blessings | none | 0 | Item state |
| M20 Inventory of 52 letters | 36 slots | 55 | More slots, lettering |
| M21 Shops and shopkeepers | villager trade list | 25 | Pricing and door-block AI |
| M22 Altars and sacrifice | none | 0 | Altar block with rules |
| M23 Engraving and scare effects | none | 0 | Floor engrave state |
| M24 Special levels at set depths | realms (two) | 25 | Fixed layouts by depth data |
| M25 Branches with depth rules | realm gateways | 30 | Branch table |
| M26 Pets that follow and fight | taming | 65 | Add eating and stealing |
| M27 Peaceful monsters by alignment | neutral group | 25 | Alignment rule |
| M28 Polymorph | none | 0 | Body swap |
| M29 Permanent death and high score | death bundle, no game over | 15 | Delete the save, record the score |
| M30 Saving and quitting | per-record save | 55 | Per-level save |
| M31 Status lines and message line | sandbox HUD | 40 | Text rows |
| M32 Pause | pause menu | 80 | Works |
| M33 Achievements | data lists, new counters need code | 45 | Depth, turn counters |
| M34 Poison, sickness, stoning conditions | none | 0 | Status effects |
| M35 Dig and tunnel | mining blocks | 45 | Dig by tool in a wall cell |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Spore wasps | `wasp_swarm`; flyer | 50 | Poison sting |
| E2 Blobs, jellies | `slime`, `spore_puff` | 45 | Passive damage, split |
| E3 Hounds, boars | `wolf`, `shadow_hound`, `boar`; pack AI | 55 | Turn timing |
| E4 Veined eye | `floating_eye` | 30 | Paralysis gaze |
| E5 Pot imps | `imp` | 35 | Steal |
| E6 Cave goblins, diggers | `goblin`, `stone_golem`, `orc_brute` | 40 | Dig through walls |
| E7 Pit scouts | `rat` | 40 | Thrown darts |
| E8 Mud raiders, boggy giants | `orc_brute`, `armoured_ogre` | 45 | Groups |
| E9 Lantern tinkers | `goblin` | 40 | Peaceful rule |
| E10 Hill colossus | `stone_golem` | 35 | Boulder throw |
| E11 Web crawlers, hive queen | `spider`, `spider_queen` | 40 | Poison |
| E12 Tunnel rats, lizards | `rat`, `snake` | 50 | Data traits |
| E13 Flat serpents, scale wyrm | `snake`, `wyrm` | 40 | Hide and poison |
| E14 Shamblers, wraiths, mages | `zombie`, `wraith`, `skeleton_warrior`, `ghost` | 40 | Level drain, spells |
| E15 Wyrm kings, watchers | `wyrm`, `dragon_red`, `gargoyle`; dragon code | 35 | Breath exists as a fan of bolts |
| E16 Pickers | `goblin`, `imp` | 30 | Steal and teleport away |
| E17 Chest mimic, drop jaws | `treasure_mimic`, `snapping_clam` | 35 | Hide as a prop |
| E18 Rust crawlers, burrowers | `scorpion`, `sand_worm` | 25 | Metal rust, wall phase |
| E19 Bats, whirls, wisps | `bat`, `fire_sprite`, `ghost` | 35 | Erratic flight |
| E20 Elementals, golems | `ice_elemental`, `fire_sprite`, `haunted_armour` | 40 | Damage type |
| E21 Shaggy brutes, bog hulks | `yeti`, `orc_brute` | 40 | Revive |
| E22 Town keepers, temple keeper | people bodies, villager AI | 30 | Role logic |
| E23 Pit lords | `imp`, `gargoyle` | 30 | Regeneration |
| E24 Reef eels, stone-gazer, wyrmling | `fish`, `snake`, `wyrm` | 25 | Swim, petrify |
| E25 Phase lurkers | `ghost`; `teleport` ability | 40 | Random teleport |
| E26 Night guards | `knight_enemy` | 30 | Called by crime rule |
| E27 Bosses and the final warden | boss code, one new model | 25 | Spells, amulet theft |
| E28 Pet wolf | `wolf` taming | 65 | Eating and growth |
| E29 Shopkeeper, priest, guard AI | villager | 25 | Non-combat roles |
| E30 Player roles and races | people bodies | 35 | Role table |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Main dungeon of 25-29 levels | none | 15 | Stacked level records |
| F2 Mines branch (8-9 levels) | realm | 30 | Branch |
| F3 Puzzle branch (4 levels) | none | 0 | New puzzle record, own layouts |
| F4 Quest branch (5-7 levels) | none | 0 | Own quest, own story |
| F5 Fort and portal level | none | 10 | Portal |
| F6 Gehennom (20-25 levels) | Kilnlands realm | 20 | Lower realm chain |
| F7 Vlad-style tower (3) | none | 0 | Own tower |
| F8 Elemental end (6 planes) | none | 0 | Own end game |
| F9 Shops, temples, fountains, thrones | villager hut, chest | 25 | Room types |
| F10 Special levels at set depths | none | 20 | Data |
| F11 Roles, races, alignments (13, 5, 3) | people bodies | 25 | Character select |
| F12 TV picture fit | 276 x 191 | 85 | Fits; a text map needs a big font |
| F13 Sound | hit, pickup, door, chest | 60 | Reuse |
| F14 Auto-player | sandbox bot | 10 | New turn-based bot |
| F15 Story and ending | none | 5 | Text |

Counts: mechanics 35 + AI 30 + features 15 = 80 rows. At 80 or more: 2 of 80 (3%): M32 pause, F12 picture fit.

## 9. To build (everything under 80)

### Code
1. Turn core: a turn stepper, speed system, one action per turn, monsters act after: lifts M2, M3, M8, M9, E1-E30.
2. Dungeon generator: rooms (up to 40), corridors, doors, stairs, features, depth-based monster and item tables, persistence: M4, M5, M6, M24, M25, F1-F10.
3. Survival rules: hunger retune to 900, corpse rot, prayer, luck, alignment, conditions: M14-M17, M34.
4. Items: unidentified items, curses, shops, altars, engraving: M18-M23, M21.
5. Roles, skills, armour slots, spells, wands: M10-M13, F11, E30.
6. Monster specials: steal, drain, gaze, split, poison, rust, engulf, revive, hide: E2, E4, E5, E11-E18, E21, E24.
7. Branch and special-level data, quests, end game: F2-F8.
8. A turn-based bot: F14.

### Model / art
- Our map tiles or a top-down view of blocks; item icons (hundreds).
- The final warden model and the Lamp; role bodies for eight roles.
- Trap and altar props; sounds for new actions.
- picture wanted: a top-down map frame at 276 x 191 with hero, three monsters and a status strip.

## 10. Not verified

- Looked up: NetHack 3.6 source on GitHub (`dungeon.def` all dungeon sizes and branch placements; `eat.c` hunger start and thresholds, rot formula, food values; `pray.c` trouble lists and thresholds and timeout resets; `u_init.c` prayer timeout 300 and starting inventory rows; `monsym.h` 60 classes; `trap.h`; `rm.h` 36 terrain types; `global.h` 80, 21, 40 rooms; `hack.h` carry cap); the 3.6 Guidebook (13 roles, 5 races, 3 alignments, hunger states, commands); Wikipedia (about fifty levels, goal, 5.0 release).
- Still from memory: the monster count (about 380), monster generation rates, combat formulas, speed system details, weapon skill rules, level cap 30, inventory 52, shop pricing, Elbereth rule, luck list, score formula, spell costs, run lengths, wizard mode, the exact depth of Sokoban entry, monster special attacks per kind (all rows E1-E30 numbers).
- Not read: the full source of `monst.c`, `uhitm.c`, `mklev.c`; NetHack Wiki gave partial text only.
- Flag for the owner: the amulet quest and Sokoban are trademark features of the game; mechanics kept (fixed puzzle branch, an item at the bottom carried up) but names and boards replaced. Version 5.0 exists and was not read.
- Scores from WHAT_WE_HAVE only; the grid and turn systems are scored as absent.
