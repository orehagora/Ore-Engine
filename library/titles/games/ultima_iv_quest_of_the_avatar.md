# Breakdown: Ultima IV: Quest of the Avatar (1985, original computer release, single player)

Facts looked up on Wikipedia (virtues, classes, companions, travel, shrines, ending), the Ultima Picture Maker wiki and a web-search summary (party size, monster-spawn stages, castles, eights, Abyss levels). Our side comes from `library/titles/WHAT_WE_HAVE.md`.
Anything marked "(memory)" was not confirmed. The NES port (party of four) was not used for numbers.

## 1. Core idea
An overland role-playing game with no evil lord to kill. The goal is to become a model of eight virtues: you act well in a living world (give, be honest, spare the weak, flee only when it is right), and a hidden score for each virtue rises or falls. You walk a big map from town to town, talk with typed keywords, recruit companions, fight tactical battles on small grids, cross dungeons, meditate at shrines, and finally descend to the deepest vault. Take away the virtue scores that react to what you do, the typed talk, or the quest for eight proofs and it stops being this game.

## 2. Mechanics
**Camera and view**
- **Top-down tile map**: the party is one marker on a scrolling overland tile map; towns and castles are smaller tile maps; battles are separate small arenas.
- **Dungeons**: first-person wireframe corridors, one square per step (memory for the exact look).
**Movement**
- **Overland walking**: on foot, horse, ship, or a flying balloon-like craft (looked up as a "lighter than air device"). Terrain and wind change speed.
- **Moongates**: gates that open at set phases of two moons and link places across the map (eight gates, one per city, looked up).
- **Ships**: sail on water; wind sets speed; ships can fight at sea (memory).
**Combat**
- **Tactical battle map**: contact with a monster on the overland starts a grid battle; each party member acts in turn: move, attack, cast, flee (memory for the rules in detail).
- **Valor**: rises when you win fights and do not flee; retreating is allowed but you should be the last one out (looked up).
- **Ranged and spells**: bows, thrown things and spells with reagents (memory: counts).
**Resources and economy**
- **Gold, food, torches, gems, keys**: bought in towns; food runs out while travelling (memory).
- **Reagents and spells**: spells need mixed reagents (memory: 8 reagents, 26 spells).
- **Weapons and armour**: sold in shops; some only wearable by some classes (memory).
**Virtues and progress**
- **Eight virtues**: Honesty, Compassion, Valor, Justice, Sacrifice, Honor, Spirituality, Humility, drawn from three principles: Truth, Love, Courage (looked up).
- **Class**: the starting class comes from a short opening story that uses a set of virtue choices (looked up: your highest virtue sets it, e.g. compassion gives a bard, honor a paladin, sacrifice a tinker; the full list of eight classes is memory).
- **Companions**: seven recruitable, each tied to one virtue (looked up); party size limit eight (looked up on the Ultima Picture Maker, original release).
- **Shrines**: eight; each needs the matching rune; you meditate and say the virtue's mantra three times to gain a step of enlightenment (looked up).
- **Stones, key, bell, book, candle**: eight coloured stones, one per dungeon, are used to find a three-part key; further artefacts open the final vault (looked up in part; bell, book, candle are memory).
- **Hawkwind**: a seer in the king's castle comments on your virtue state (looked up).
**World rules**
- **Time**: a clock runs during play; some things are only possible at certain times (looked up).
- **Monster spawn stages**: for the first 10,000 moves four monster kinds appear; next 10,000 moves eight kinds; later any kind (looked up).
- **Virtue penalties**: killing and stealing are discouraged (looked up); exact points per action (memory).
**Talk and UI**
- **Typed conversation**: you type single keywords (name, job, health, plus topics the character names); characters answer in short text (memory for the details; the box set also had a cloth map and a talisman looked up).
- **Status**: party list with HP, food, gold, gems, torches, moon phases, wind direction (memory).
**Saving**
- Save on disk by the player's own action (memory).

## 3. Themes and features
- A peaceful medieval-fantasy realm with an unusual moral theme: you win by being good.
- Eight towns of virtues, castles, monasteries, hidden shrines, eight dungeons, one deepest vault.
- Tone: earnest, gentle; music in short loops (memory).
- Big map with moons that change phase; ship and air travel; hidden items found by searching.
- Spoken keyword conversation instead of menus.
- Companions with their own virtue and class.

## 4. Level layout and count
- Overland: one large tile map (looked up as sixteen times the size of the previous game; the exact tile size is memory), wrapping edges (memory).
- Four castles looked up (Ultima Picture Maker). Towns: seven listed by one source, a full count of virtue towns plus villages is memory.
- Eight shrines, eight moongates, eight dungeons including the deepest vault (looked up).
- The deepest vault has eight levels reached only after the three-part key (looked up).
- Progression: no fixed order, but gates are: runes (for shrines), stones (for the key), key and artefacts (for the vault), and eight virtue-enlightenments before the final descent.
- Run length: 30-60 hours (memory).
- Rule: building style is a ring of towns around a central hub, with shrines and dungeons at the map's edges (memory); never recorded as a specific map here.

## 5. Everything with AI
The roster is grouped by behaviour pattern. Health numbers are mostly (memory) and shown as classes: tiny 5-15, small 15-40, medium 40-90, large 90-200, huge 200+.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| 1 | Small land vermin (rat-like and bug-like), common on the overland, first stage of spawning | Charge nearest party member; melee only; tiny health; swarm in groups | **Hedge rats** [`rat`] |
| 2 | Giant insects and spiders | Melee plus a poison bite (memory); medium health | **Dusk beetles** [`giant_beetle`], spiders [`spider`] |
| 3 | Snakes and serpents | Melee, some poison; slow; ranged spit on bigger ones (memory) | **Bog adders** [`snake`] |
| 4 | Bandits, thieves and pirates (humanoid land groups) | Melee and thrown weapons; flee when hurt; can steal gold (memory) | **Rovers** [`goblin`] |
| 5 | Orc-like warrior groups | Melee, groups of 3-8; medium health | **Brutes** [`orc_brute`] |
| 6 | Skeleton and undead walkers | Slow melee, tough; ignore morale | **Rattle walkers** [`skeleton_warrior`], mummies [`wrapped_shambler`] |
| 7 | Ghosts, wraiths, spectres | Pass through walls (memory); drain or curse; medium health | **Wisps** [`ghost`], [`wraith`] |
| 8 | Archers and slingers | Keep distance, fire thrown projectiles; weak in melee | **Thorn archers** [`knight_enemy`] unhooded, bow-armed |
| 9 | Spell casters (mages, necromancers, druids) | Cast sleep, fire or lightning at the party from range; teleport away (memory) | **Rune weavers** [`s_wizard`] retinted |
| 10 | Wolves and big cats and boars | Fast melee, packs of 2-5 | **Grey packs** [`wolf`], [`boar`] |
| 11 | Giant and big brute monsters (trolls, ogres, giants) | Slow, huge health, heavy melee, can throw rocks (memory) | **Slabs** [`stone_golem`], [`armoured_ogre`] |
| 12 | Fire creatures (fire elementals, daemon-like) | Fire attacks that hit several; huge health | **Cinder sprites** [`fire_sprite`] |
| 13 | Water and sea creatures (sea serpents, squid-like, sharks) | Attack ships; ranged splash or ram; only on water | **Tide beasts** [`wyrm`] near ships, [`jellyfish`] |
| 14 | Pirate ships | Ship that chases, fires broadsides at ships | **Reefwolf vessels** [`boat_small`] with a cannon (`cannon`) |
| 15 | Gazers, floating eye-like monsters | Ranged magic gaze, can cast sleep; stationary | **Stare orbs** [`floating_eye`] |
| 16 | Hydra and multi-headed monsters | Multiple attacks per turn, regrow; huge | **Many-mouth bog beast** (new model, five blue-green heads) |
| 17 | Rogues in towns | Steal gold and run away | **Pickpocket scamps** [`imp`] (town only) |
| 18 | Dragons and lizard-giants (deep monsters) | Breath at range over a line; huge health | **Embers** [`dragon_red`] retinted, [`wyrm`] |
| 19 | Dungeon crawlers (slimes, acid oozes, mimics, rot grubs) | Slow melee, acidic touch or paralysis; stationary in rooms | **Gloop** [`slime`], [`treasure_mimic`] |
| 20 | Dungeon guardians and the final vault's fiends | Mixed ranged and melee; appear only in deep levels | **Deep keepers** [`haunted_armour`], [`gargoyle`] |
| 21 | Town people (merchants, guards, healers, innkeepers) | Wander on a daily loop; talk by keyword; sell services; guards attack thieves | Villagers [`h_farmer`, `h_builder`, `h_healer`]; guards [`knight_enemy`] |
| 22 | Seven companions | Follow the party, fight in battle, have a fixed class and virtue; AI picks the nearest target (memory) | **Companion set** from `h_*` presets, one per virtue (names new) |
| 23 | The king and the seer in the castle | Fixed talk giving hints; no combat | **Lord of the keep** [`s_queen`] retinted and an old seer [`s_granny`] |
| 24 | Animals (horses) | Mount for the party; no combat | New model: stocky pony |

## 6. Goals and achievements
Goal: show all eight virtues in practice, finish the eight shrines, gather the stones and key, and descend into the deepest vault to read the final text. Lose: only by party death (memory) or running out of food; no game over screen otherwise.
1. Speak to ten town people. 2. Recruit a first companion. 3. Recruit all seven. 4. Win a battle without fleeing. 5. Give gold to a beggar. 6. Return an overpayment. 7. Spare a fleeing monster. 8. Finish the first shrine. 9. Finish all eight shrines. 10. Find the first stone. 11. Find all eight. 12. Cross the sea by ship. 13. Use a moongate. 14. Fly or glide over mountains. 15. Reach the deepest vault. 16. Finish a dungeon level without a fight. 17. Reach each virtue's top rank. 18. Survive 10,000 moves. 19. Win a sea battle. 20. Put your own name on the final answer.

## 7. What must be renamed or redesigned
| The original's own | Our replacement (where it lives) |
|---|---|
| The names "Ultima", "Britannia", "Avatar", "Picture Maker", "Lord British", Hawkwind, the Abyss and all character names | Our own world name, hero title, keep, seer, vault (new, one line each in the build brief) |
| The eight virtue names, principles, mantras, runes and stone colours | Our own eight virtues with our own words and glyphs; generic words kept only where common |
| The overland map, every town, castle, shrine, dungeon map and its place on the map | Newly generated layouts (rules and counts only recorded here) |
| The specific companions, their names and classes | Our companions (section 5 row 22) |
| The specific spell names and reagent list, the class list as printed | Our own spell and class lists of similar counts |
| The box-set items, ankh symbol and moon-phase gate words | Own symbols |
| Title music and town tunes | New tunes |
| The monsters by their original names and art | Section 5 replacements |

Not allowed for a builder: any original name, the ankh, the maps, the keyword lists, the virtue-to-city pairing, the original mantras and spell names.

## 8. Match against what we already have
Base: block sandbox for combat, creatures, spawning, saving; walking sim for travel. Neither has a tile map, typed talk, virtue scores or turn-based battle grids.

**Mechanics**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down overland tile map | `cam.offset` above, endless chunks | 35 | Top camera on endless world |
| M2 First-person dungeons, one square per step | Sandbox first person, smooth | 20 | Grid stepping rule and dungeon pieces |
| M3 Overland walking, horse, ship, air | Walking; no ride, no ship | 15 | New mounts and ship |
| M4 Moongates | Realm gateways (arch, lamp) | 45 | Phase-timed gate on `realms.cpp` |
| M5 Tactical turn-based battle map | None (real-time only) | 5 | New turn mode and arena |
| M6 Valor, no-flee rating | None | 0 | Counters for virtue points |
| M7 Ranged and spells with reagents | Bow, bolts; no spells or reagents | 25 | New spell and reagent data |
| M8 Gold, food, torches | Hunger, torches; no gold | 40 | Add gold and shops |
| M9 Eight virtue scores | Achievements stats | 20 | New hidden score store |
| M10 Class from opening quiz | None | 0 | New opening scene |
| M11 Companions (up to 8) | Pets follow and fight | 40 | Extend to a group of 8 with classes |
| M12 Shrines, runes, mantras, meditation | Key items only | 20 | New shrine interaction |
| M13 Stones, key, vault gating | Key items open realms | 35 | Chain of item gates |
| M14 Typed keyword conversation | Trade list only | 10 | New dialogue input |
| M15 Time of day clock and moon phases | Day length in sandbox | 40 | Add moon phases |
| M16 Monster spawn stages by move count | Spawner by light and distance | 40 | Stage table in data |
| M17 Weapons, armour by class | Swords and armour slot | 45 | Class limits as data |
| M18 Saving by the player | Sandbox save | 70 | Wider data |
| M19 Status panel (HP, food, gold, gems) | Hearts, hunger | 35 | New HUD pieces |

**AI things (numbered per section 5)**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Vermin swarm | `rat`; hostile groups | 60 | Data and group size |
| A2 Insect poison melee | `giant_beetle`, no poison | 45 | Poison status |
| A3 Snakes | `snake`, static | 25 | Move and poison |
| A4 Rovers (steal, flee) | `goblin` model, no steal | 25 | Steal and flee |
| A5 Orc groups | `orc_brute` | 55 | Group data |
| A6 Undead walkers | `skeleton_warrior`, `zombie` | 70 | Data |
| A7 Ghost pass-through | Flyer set, no pass-through | 25 | Wall pass |
| A8 Archers | Ranged creature | 75 | Data tuning |
| A9 Casters | None | 10 | New spell attacks |
| A10 Packs | `wolf`, `boar` | 70 | Pack data |
| A11 Giants | `stone_golem` | 60 | Throw rocks |
| A12 Fire creatures | `fire_sprite` | 40 | Area fire |
| A13 Sea creatures | None, no swimming | 5 | Ship and water AI |
| A14 Pirate ships | None | 0 | New vessels |
| A15 Gazers | `floating_eye` model | 40 | Gaze attack |
| A16 Many-headed | None | 10 | New model and multi-attack |
| A17 Town thieves | None | 10 | New |
| A18 Dragons | `dragon_red` flyer with breath | 65 | Retune data |
| A19 Ooze and mimic | `slime`, `treasure_mimic` | 60 | Poison and paralysis |
| A20 Deep guardians | `haunted_armour` | 55 | Dungeon placement |
| A21 Town people | Villagers with day loop | 60 | Add keyword talk |
| A22 Seven companions | Pets | 40 | Group AI |
| A23 King and seer | None (no dialogue boxes) | 10 | Dialogue UI |
| A24 Horse mount | `rideable` flag only | 10 | New mount code |

**Features and layout**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Huge overland | Endless chunks | 40 | Fixed big map |
| F2 Towns and castles with insides | Village huts; no interiors in walking sim | 35 | New tile town builder |
| F3 Eight dungeons plus final vault | Cave template | 25 | New dungeon builder |
| F4 Shrines | None | 10 | New props |
| F5 Moon-gate network | Realm gateways | 40 | Reuse |
| F6 Free order with gates | Achievement list | 25 | Data |
| F7 Achievements | Achievement lists | 70 | New list |
| F8 Retro look and sound | PS1, sounds | 75 | Data |

Counts: 19 + 24 + 8 = 51 rows. At 80 or more: 0 of 51 (0%).

## 9. To build (everything under 80)
**Code**
1. Top-down tile overland with towns and castles that have interiors (lifts M1, F1, F2).
2. Virtue score system and shrine and meditation loop (lifts M6, M9, M12, F4, F6, F7).
3. Typed keyword dialogue system and UI (lifts M14, A21, A23).
4. Turn-based battle arena (lifts M5, M7, A9, A22).
5. Gold, shops and class limits (lifts M8, M10, M17).
6. Group party of up to eight with orders (M11, A22).
7. Ships and horse mounts (M3, A13, A14, A24).
8. Dungeon generator with grid movement (M2, F3).
9. Poison, steal, gaze, pass-through effects (A2, A3, A4, A7, A15).
**Model / art**
- Many-mouth bog beast, pony, reef-wolf ship variant (new).
- Town and castle tile sets, shrine props (new).
- picture wanted: a top-down tile sheet for the overland and a keyword-dialogue panel.

## 10. Not verified
- Looked up: Wikipedia (virtues, principles, classes by virtue, companions, travel modes, shrines, ending), Ultima Picture Maker (party of eight, spawn stages, castle names), a web-search summary (eights, Abyss levels, towns).
- From memory: map size, town count, battle rules, spell and reagent counts, health values, per-action virtue points, class list, run length, how many tiles per step.
- Our side from WHAT_WE_HAVE only; no code read.
- Flag for owner: the virtue-and-shrine structure is the core mechanic; kept in mechanics, renamed and reskinned. Platform differences (NES party of four) not used.
