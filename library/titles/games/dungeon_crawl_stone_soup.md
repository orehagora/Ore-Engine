# Breakdown: Dungeon Crawl Stone Soup (stable 0.34.1, 2026; single player, turn-based, tiles or text)

Facts came from Wikipedia (version, species/background/god counts, runes), the game's public source on GitHub (`branch-data.h`, `god-type.h`, `skill-type.h`, `dat/species/`, `dat/jobs/`, `dat/mons/` files for a few monsters) and the official blog (release state: 0.34 "Doomed Geometries" is the stable line, 0.35 is in development). The source `master` is a little ahead of 0.34.1: where a thing is new in 0.35 it is marked "0.35" and not counted. Fandom, the Crawl wiki pages and GameFAQs gave nothing usable (404 or refused).
Numbers marked "(memory)" could not be confirmed. Monster hit points below are the source's `hp_10x` field divided by 10 (that is the average; real monsters roll around it). Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

You pick a species and a starting background, then go down a randomly built dungeon one level at a time, one turn at a time. Everything you do (a step, a swing, a spell, reading a scroll) takes game time, and monsters act on that same clock, so the game is a long series of small tactical puzzles: fight here, retreat to the stairs, throw something, drink the unknown potion, pray at an altar. Nothing is levelled for you: skills rise only by the things you actually use, items are found, never bought into power, and death is permanent. The goal is to collect runes from the ends of side branches, enter the last realm, take the Orb and climb out. Cannot be removed: turn-based time with speed differences, random levels, permanent death, use-trained skills, one god at a time, and unknown items identified by risk. Take any away and it is a different game.

## 2. Mechanics

### View, time and movement
- **M1 Tile map, top-down**: the level is a grid of cells seen from above; moving is 8-way, one cell a step; a message log and a side panel with stats (hit points, magic points, armour, evasion, shield, strength, intelligence, dexterity, place). Line of sight is shown, remembered cells are drawn dimmer.
- **M2 Turn time with speed**: every action costs time units; a normal step is 10 units (memory); a monster's speed number says how many times faster or slower than 10 it acts (a jackal is 14, source); fast creatures get extra moves between yours. Haste and slow change the player's speed.
- **M3 Travel and auto-explore**: one key explores the level on its own until something appears; another travels to stairs or a remembered spot; a third attacks the nearest thing. These stop when a monster comes into view. (Wikipedia names auto-explore and travel.)
- **M4 Stairs and level persistence**: levels persist between visits (Wikipedia). Stairs up and down are both there on every level; monsters next to you follow you on stairs (memory).
- **M5 Doors, secret doors, mapping**: doors open by walking; some are hidden until found by walking past (memory); mapping scrolls reveal the layout around you (memory).
- **M6 Terrain**: deep water (drowns items and blocks heavy armour wearers, memory), shallow water, lava (death unless fire-proof or flying, memory), trees, glass walls, crystal, mould (0.35), clouds (flame, poison, fog) that drift and thin out.
- **M7 Traps and shafts**: arrow, dart, net, alarm, teleport, shaft (drops you a level) and Zot traps (memory); hidden until seen or stepped on.

### Character
- **M8 Species choice**: 27 species in 0.34 (Wikipedia: 27 as of 0.33; the source `dat/species` lists 27 live ones with draconians counted once, Gale Centaur is 0.35 and replaces Armataur). Each has a fixed aptitude table (for example the minotaur: weapon and armour skills +1 to +2, every magic school -3 or worse, source) that changes how fast each skill trains; some have body rules (no armour for felids, flight for some, undead rules for mummies).
- **M9 Background choice**: 26 backgrounds in 0.34 (Wikipedia); the source lists 28, of which Mystic and Stalker are 0.35. A background decides only the starting kit and spell, not what you can learn later (Wikipedia).
- **M10 Experience levels**: killing monsters gives experience; levels raise hit points and magic points and every few levels a stat point; the top level is 27 (memory). Level-ups also give a species-flavoured mutation or trait at set levels.
- **M11 Skills by use**: 29 skills in the current source (fighting, six weapon groups plus ranged and throwing, armour, dodging, stealth, shields, unarmed, spellcasting, eleven spell schools counting alchemy and forgecraft, invocations, evocations, shapeshifting); skills gain from experience you earn while using them; you choose which to train and can freeze skills (Wikipedia: skills improve through use, funded by an experience pool).
- **M12 Stats**: strength, dexterity, intelligence, each raised every few levels or by potions; they scale damage, to-hit, armour penalties and spell power (memory).
- **M13 Mutations**: temporary or permanent body changes from potions, rituals, some gods and mutation-focused monsters; good and bad (memory).
- **M14 Status effects**: poison, confusion, slowed, hasted, paralysed, blind, slowed, weakened, drained, rot, charm (memory); many have timed counters shown on the side panel.
- **M15 Resistances**: fire, cold, poison, negative energy, electricity, corrosion and so on, shown in pips; will (resisting mental spells) has up to 5 pips (source `MAX_WILL_PIPS = 5`).
- **M16 No hunger clock**: food and hunger were removed from the game in an earlier release (memory); healing is by resting (a search key skips turns) and potions.

### Combat
- **M17 Melee**: attack by moving into a monster; damage and speed come from the weapon, its skill, strength and any brand (flaming, freezing, venom, and others); each weapon group has a different speed and reach (polearms hit the cell behind, memory).
- **M18 To-hit, evasion, armour, shield**: monsters hit or miss by a roll against your evasion; armour reduces the damage of a hit; a shield blocks a share of attacks (the manual describes all three stats, formulas not read).
- **M19 Armour and encumbrance**: body armour, helm, gloves, boots, cloak, shield; heavy armour hurts stealth, spellcasting and dodging (memory).
- **M20 Ranged**: launchers (bows, crossbows, slings) and thrown weapons; skills for each; a quiver key to select ammo and a fire-at-nearest key; ammo can be picked up again unless it breaks (memory).
- **M21 Spells**: spell levels 1 to 9 (memory); a learnt spell takes spell slots; casting costs magic points equal to the level, has a failure chance shown in percent, and has a power that rises with schools; there are 11 school skills in the current source; a spell needs a book to learn from.
- **M22 Evocables and wands**: wands with charges, evocation items that recharge by use (memory); fire a wand at a target.
- **M23 Stealth and noise**: monsters start asleep, wandering or hunting; stealth skill and armour set how far you are heard; noise (fighting, loud weapons, some spells) wakes things (memory).
- **M24 Allies and summons**: summon spells, hired and gift allies, ally commands for followers; allies follow through stairs; they gain their own levels (memory).
- **M25 Shapeshifting forms**: transform into a creature form for a set time with new attacks and body rules (skill is in the source; talismans carry the forms, memory).

### Items and economy
- **M26 Item kinds**: weapons, armour, jewellery (rings, amulets), wands, potions, scrolls, books, evocables, ammunition, gold, orbs of power; each has a random enchantment, curse-free in 0.34 (memory).
- **M27 Unknown items**: potions and scrolls start unidentified (shown by a random colour or label); using one identifies it for the rest of the run; bad ones exist (memory).
- **M28 Inventory**: 52 letter slots (memory), no weight limit; wielding and wearing swap items by turn cost.
- **M29 Shops and gold**: gold is found and spent in shops in the dungeon and in the bazaar portal (memory).
- **M30 Altars and gods**: 26 gods at altars (Wikipedia; the source lists 27 entries, one of them legacy). You worship one; each rewards a way of playing with piety, gives abilities at piety ranks, may gift items, and punishes leaving with penance (Wikipedia: abandoning angers the god).
- **M31 Temple and branch altars**: one temple level (4-7 deep, source) with altars for many gods so you can compare before choosing.

### World and goal
- **M32 Random levels with hand-made vaults**: most levels are randomly generated with some hand-designed vaults and portal vaults (Wikipedia); special objective levels are scripted in Lua.
- **M33 Branches and depth**: see section 4 (15-level main dungeon, side branches with runes, hell branches, endgame).
- **M34 Runes and the Orb**: 15 runes (Wikipedia); at least 3 are needed to enter the last realm where the Orb lies; picking up the Orb and climbing to the top is the win (Wikipedia).
- **M35 Timed portal vaults**: bazaars, labyrinths, trove, sewers, ossuary and others appear as portals you can enter once, many of them with time limits (source branch list).
- **M36 Death and records**: death is permanent; a text file ("morgue") of the whole run is written; ghosts of other players' dead characters can appear in the dungeon (Wikipedia, online ghosts).
- **M37 Scoring and online play**: a score per run; online servers with sprint modes, high scores and tournaments (Wikipedia). Not needed in our game.

## 3. Themes and features

- **Setting**: one dungeon below a hill, sealed rooms, caves, lava seas, a flooded swamp, an ice-cold hell. Tone is grim and dry with jokes in the log.
- **Hub and side runs**: a safe temple, a lair of beasts that opens four animal-themed side branches, a mine of intruders and a hall behind it, a vault of guards and a crypt behind that.
- **Endgame**: depths, then a final realm; four hell branches reachable late (source: each one 7 levels, entrance on the hell hub).
- **Chaos zones**: the Abyss (7 levels, a rune at the end, source) and Pandemonium (one level at a time, five runes spread over its unique lord levels, source).
- **Challenge portal**: a tower of 27 floors that gets harder each floor (source `Ziggurat`, entrance on depths 1-4 of the branch).
- **Wizard labs, arenas, crucible, necropolis, gauntlet, desolation, ice cave, volcano, bailey**: one-level portal vaults each with a single theme (source branch list).
- **Modes**: normal; sprint (short custom map), tutorial, and arena (Wikipedia names sprint).

## 4. Level layout and count

- **Layout style**: rooms and corridors, cave blobs, lakes and rivers, set-piece vaults placed in the random layout; every level is one big screen-scrolled map of about 80 x 70 cells (memory). Levels are seeded and saved when you leave.
- **Main dungeon**: 15 levels (source `Dungeon depth 15`), entrance at depth 0.
- **Side branches, depth in levels and where they open** (source `branch-data.h`):

| Branch kind | Levels | Opens from | Entry depth | Rune |
|---|---|---|---|---|
| Temple | 1 | main | 4-7 | none |
| Mines | 2 | main | 9-12 | none |
| Elven-style halls | 3 | Mines | 2 | none |
| Lair | 5 | main | 8-11 | none |
| Swamp | 4 | Lair | 2-3 | yes |
| Shoals | 4 | Lair | 2-3 | yes |
| Snake pit | 4 | Lair | 2-3 | yes |
| Spider nest | 4 | Lair | 2-3 | yes |
| Slime pits | 5 | Lair | 4-5 | yes |
| Vaults | 5 | main | 13-14 | yes |
| Crypt | 3 | Vaults | 2-3 | none |
| Tomb | 3 | Crypt | 3 | yes |
| Forest | 5 | Vaults | 2-3 | none |
| Hall of blades | 1 | Vaults | 3-4 | none |
| Depths | 4 | main | 15 | none |
| Final realm | 5 | Depths | 4 | none |
| Hell hub | 1 | (main depth 27 slot) | 27 | none |
| Four hells | 7 each | hub | 1 | one each |
| Abyss | 7 | portals | none fixed | yes |
| Pandemonium | 1 at a time | portals | none fixed | five, unique levels |
| Challenge tower | 27 | Depths | 1-4 | none |
| Portal vaults, one level each | 1 | random doors | none | none |

- **Progression order** (gates): the main dungeon opens everything; the Lair and Vaults are required for four and one runes; three runes minimum to enter the final realm (Wikipedia). A typical full run takes 8 to 20 hours (memory) or about 100,000 turns (memory).
- **Pacing**: levels 1-3 are an easy start; the Lair and Mines around 8-12; Vaults and Depths are late; the hells are post-game (memory).
- **Run length**: a winning run is on the order of thousands of player actions per level; death in the first hour is common.

## 5. Everything with AI

Source and wiki list several hundred monster kinds (the `dat/mons` folder holds well over a hundred files on its first page alone); they are grouped here by behaviour pattern, 22 patterns, every boss pattern covered. Numbers are from the source where given. Replacements keep the behaviour exactly; shapes use finished models from WHAT_WE_HAVE.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Fast small animals (jackal speed 14, hp 5.5, AC 2, EV 12, bite 3, comes in packs of several) | Notice you, run in a straight line, surround; bite for little; flee when low (memory); cheap experience | `rat` swarm (new fast variant: speed from `creatures.json`) |
| E2 | Slow big brutes (ogre hp 27.5, AC 1, EV 6, one hit 18) | Walk at you, hit hard once a turn; no ranged; stupid; can be kited with ranged items | `armoured_ogre` is too close in name; use `orc_brute` re-skinned bulky grey, or `yeti` |
| E3 | Pack warriors (goblin, orc and gnoll bands with an officer) | Groups spawn together; follow a leader; weaker members hang back; many have bows or spears (memory) | `goblin` pack with `orc_brute` leader |
| E4 | Archers and slingers | Keep range, shoot when line is clear, retreat if you close (like our `ranged`) | `skeleton_warrior` ("bone archer") |
| E5 | Spell casters, bolt kind (conjure bolts, fire, ice, venom) | Cast at distance when line of sight; flee or blink when hurt (memory); some cast only at low health | `wraith` (new casting variant) and `ice_elemental` |
| E6 | Summoners (summon swarms, demons, animals) | Stand back, spend a turn to bring in minions around you, then keep summoning on a timer | `ghost` summoning `imp` minions |
| E7 | Breath and dragon kinds | Breath cone/beam on a cooldown; flies or walks; strong melee; the largest has hp 71-109 range (hydra hp 71.5, bite 18, source) | `wyrm`, `dragon_red` stays only if the owner approves its look (it resembles the original) |
| E8 | Hydras (many heads, each head cut grows two more; heads shown in the name) | Bite per head each turn; cutting a head by a sharp weapon grows two unless the stump is burned (memory); fast swimmer (swim energy 6, source) | `sewer_gator` pack as one body, new model "many-necked pond serpent" |
| E9 | Plants, fungi and stationary things | Never move; attack what stands adjacent; some spit or release spores; burn well | `carnivorous_plant`, `spore_puff` |
| E10 | Jellies, oozes and blobs | Slow or normal speed; corrode or drain armour; some split when hit into several; absorb items | `slime` (needs a splitting rule) |
| E11 | Undead (zombies, mummies, skeletons, wights, wraiths, liches; ancient lich hp 108, AC 20, EV 10, touch 20 draining, can see invisible, source) | Immune to poison and negative energy; drain levels or max health on touch; liches cast a long spell list; some rise again after death | `zombie` for walkers, `haunted_armour`, `wrapped_shambler`, `wraith` |
| E12 | Bats and erratic flyers | Move randomly most of the time and swoop; fast (memory); hard to pin | `bat`, `wasp_swarm` |
| E13 | Swarm insects (bees, wasps, ants) | Many weak bodies, poisonous stings; come in groups of 5-12 (memory) | `wasp_swarm` |
| E14 | Water lurkers (eels, krakens, alligators) | Live only in deep water; ambush adjacent cells; submerged until you step next to the water | `sewer_gator`, `snapping_clam` |
| E15 | Blink and teleport kinds (blink frogs, imps, shadow things) | Blink short distances around the player, hit and jump away | `imp`, `shadow_hound` |
| E16 | Constructs, golems and statues | Immune to many effects; heavy hit points, no stealth; some are guardians that only wake when you pick something up (memory) | `stone_golem`, `mech_walker`, `robot_guard` |
| E17 | Demons and fiends (minor imps up to the lords of the hells) | Often flying or fast; ranged fire and torment; summoned by their own lords | `imp`, `gargoyle`, `fire_sprite` |
| E18 | Mimics and lurkers | Look like items or doors; only attack when you touch them | `treasure_mimic` |
| E19 | Orb and vault guardians (statues, sentinels, magic ward things) | Fixed positions; hit what steps adjacent or in view; the orb guardian wakes when you lift the Orb | `turret`, `security_drone` |
| E20 | Uniques (named monsters with gear, spells and a pack; for example the lord of the last hell has hp 651, AC 30, EV 8, a 60 melee hit, source) | Fixed per run in some branch; carry good items that drop on death; enemy casters and bruisers with special spell lists | new named replacements per unique, each a recoloured `knight_enemy`, `orc_brute`, `wraith` or `goblin`; list in section 7 |
| E21 | Branch end bosses (spider queen, slime lord, snake king, chaos lord) | A guard of the same kind as the branch around them; unique abilities per branch | `spider_queen`, `slime` (large), `snake` (large), `alien_crawler` |
| E22 | Allies and ancestors (a god's follower, a gift, a summoned thing) | Follows within 3 cells, fights what you fight, can be told to hold (memory) | `wolf` (our `_pet` rules: follow, fight within 10 m) |
| E23 | Shopkeepers and altar priests | Do not move; sell or trade by menu; angry only if you rob (memory) | new model "stall-keeper" from `h_farmer` re-skinned |
| E24 | Players' ghosts (online) | A dead player's character appears with their name and best gear | Skip; no online play in our build |

## 6. Goals and achievements

- **Goal**: collect the required runes (3 of the 15), enter the final realm, take the Orb, and climb out alive (Wikipedia). Win is escaping. Lose is dying, once, for good.
- **Side goals**: clear a branch, find all runes (15), win with every species, win with every god, win without a god, win with a very low level (memory), win with few turns.
- **Achievement kinds, in our words**:
  1. First kill; 2. first potion drunk; 3. first scroll read; 4. first spell learnt; 5. reach a given character level;
  6. reach each depth tier; 7. find each branch entrance; 8. clear a branch; 9. take a rune; 10. pick three runes;
  11. defeat a named enemy; 12. defeat a branch end boss; 13. enter a timed portal vault and leave alive;
  14. pray at an altar; 15. reach top piety with a god; 16. win; 17. win without being hit by a ranged weapon (invented);
  18. win with only unarmed attacks; 19. use every school of magic; 20. never use stairs backwards (stair-scum free).

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The game's title, "Orb of Zot", "Realm of Zot", "Runes of Zot" | "the Core", "the Final Vault", "keystones" (game name and a `catalog` entry) |
| Every species name (human, minotaur, mummy, etc.) | Our own fantasy-neutral species list, same aptitude tables, own names (data file) |
| Every background name (fighter, conjurer, etc.) | Rename to our own job names; keep start kit rules |
| All 26 gods and their names, titles, abilities as listed | New pantheon with same mechanics (piety, penance, abilities) renamed; no named gods |
| All unique monster names and their specific gear/spell lists | Fresh names with similar role |
| Branch names (Lair, Vaults, Crypt, Tomb, Hells, Abyss...) | Our own: "Den", "Strongroom", "Ossuary Wing", "Burial Chamber", "Four Pits" |
| Specific vault designs, map layouts and puzzle chains | Not copied: use generic room templates (style, rules, counts only) |
| The exact book, spell and item lists | Our own spell list by school with similar power |
| The exact monster list (hundreds) | The 24 patterns above, each with several of our own models |
| Music and tiles | Ours (PS1 style) |

Not-allowed list for a building agent: no original monster names, no original god or species names, no copy of a vault map, no copy of a spell or item list, no tile art, no text from the manual, no copied level layout, no "Zot" naming.

## 8. Match against what we already have

Base: the block sandbox (first-person, real time, real health) is the only base with combat. DCSS is a top-down, turn-based, grid game; no base fits.

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Tile map top-down | `cam.offset` straight above (top-down base, no record uses it) | 15 | A grid view is a new camera and cell rules |
| M2 Turn time with speed | Real-time 60 steps/s; creature speed numbers | 5 | A turn clock is new code |
| M3 Travel and auto-explore | Walking-sim bot explores with A* over 96 m cells | 40 | Reuse for auto-explore on a grid |
| M4 Stairs, persistence | `next` level chain; sandbox saves | 20 | Add up and down stairs between saved levels |
| M5 Doors, secret doors, mapping | Placed doors in sandbox | 25 | Secret doors and a map memory are new |
| M6 Terrain | Flowing water, lava `harms`, light | 25 | Deep water and clouds are new |
| M7 Traps and shafts | `harms` blocks; spike_trap prop | 15 | A hidden trigger grid is new |
| M8 Species choice | Streamer presets; `creatures.json` traits | 20 | A data table of aptitudes; new character select |
| M9 Background choice | Starting-kit data | 10 | Data plus a start screen |
| M10 Experience levels | Sandbox xp level and bar | 35 | Add level-ups for hp/mp |
| M11 Skills by use | None | 0 | New: 29 skills with counters |
| M12 Stats | None | 0 | New |
| M13 Mutations | None | 0 | New |
| M14 Status effects | None (no poison, none on player) | 5 | New |
| M15 Resistances | None | 0 | New |
| M16 No hunger | Sandbox hunger exists | 50 | Turn it off |
| M17 Melee | Sandbox melee (one swing kind, dmg by item) | 30 | Per-weapon speed and brands are new |
| M18 To-hit, evasion, armour, shield | Armour points take a % off; no evasion | 25 | Add a hit roll |
| M19 Armour and encumbrance | One armour slot | 20 | Multi-slot and penalties new |
| M20 Ranged | Bow, arrows (first person) | 40 | Needs grid targeting |
| M21 Spells | Creature `magic_cast` sound only | 5 | New system |
| M22 Evocables, wands | `magic_staff` pickup, no charges | 10 | New |
| M23 Stealth and noise | Notice 16 m, no hearing | 15 | New |
| M24 Allies and summons | Tamed pets fight within 10 m | 45 | Add summons and orders |
| M25 Shapeshifting | Head/hair/hat swaps only | 5 | New |
| M26 Item kinds | `items.json` weapons, armour, food | 30 | Add jewellery, wands, scrolls |
| M27 Unknown items | None | 0 | New: random labels |
| M28 Inventory | 36 slots, 64 stacks | 60 | Raise to 52, drop stacks of 64 rule |
| M29 Shops, gold | Village barter trade list | 30 | Add gold and prices |
| M30 Altars and gods | None | 0 | New |
| M31 Temple | Village hut generator | 10 | New |
| M32 Random levels with vaults | Worldgen chunks (no rooms) | 10 | Needs a room-and-corridor builder |
| M33 Branch structure | Two realms | 15 | Branch graph new |
| M34 Runes and Orb win | `win` event; goal block | 25 | Item-collect goal |
| M35 Timed portal vaults | Realm gateways | 25 | Add timers |
| M36 Death and records | Death bundle; no permadeath | 15 | Permadeath and record file new |
| M37 Scoring and online | None | 0 | Skip |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Fast pack animals | `shadow_hound` packs 3.0 speed | 55 | Move to the turn clock |
| E2 Slow brutes | `zombie`/`skeleton` hostile | 55 | Same, grid steps |
| E3 Pack warriors with leader | None (no group behaviour) | 25 | Leader/follower rule new |
| E4 Archers | `ranged` skeleton | 55 | Keep range |
| E5 Bolt casters | `ranged` bolts | 35 | Spell list new |
| E6 Summoners | None | 5 | New |
| E7 Breath and dragons | Dragon `breath`, `dive` | 40 | Dragon is flyer only |
| E8 Hydras | None | 0 | New |
| E9 Stationary plants | `static` motion set | 40 | Stationary attack needs data |
| E10 Splitting jellies | `slime` blob hop | 20 | Splitting new |
| E11 Undead drains | `zombie` | 20 | Drain and revive new |
| E12 Erratic flyers | Wasp swarm flyer set | 25 | Erratic movement new |
| E13 Swarm insects | `wasp_swarm` model | 25 | Groups spawn |
| E14 Water lurkers | None (no swimming) | 5 | New |
| E15 Blinkers | Teleport `when` | 70 | Data change |
| E16 Constructs, guardians | `stone_golem` model, no AI | 25 | Guardian wake rule new |
| E17 Demons | `imp` model | 25 | Ranged fire exists |
| E18 Mimics | `treasure_mimic` model | 20 | Disguise rule new |
| E19 Vault guardians | `turret` model | 25 | Stationary shooter |
| E20 Uniques | `boss` code only | 20 | Named gear and spells new |
| E21 Branch end bosses | `dragon` realm boss | 25 | Boss bar exists |
| E22 Allies | Pet taming | 55 | Orders new |
| E23 Shopkeepers | Villager barter | 45 | Shop UI exists |
| E24 Ghosts of players | None | 0 | Skip |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 15-level main dungeon | Fixed level chain via `next` | 25 | Needs random level builder |
| F2 Side branches graph | None | 10 | New |
| F3 Rune collection and gate | Achievements, gates found in walking sim | 25 | New counter |
| F4 Final realm win | `win` event | 25 | New |
| F5 Timed portal vaults | Gateways | 25 | New |
| F6 Hand-made vaults | Level editor palette | 10 | Place prefab rooms |
| F7 Unlimited unique runs (seeds) | Seeds exist in worldgen | 30 | Seed per run |
| F8 Message log and side panel | One text label HUD | 15 | New |
| F9 Tile art (PS1 style) | PS1 renderer | 50 | Re-draw tiles as 3D cells |
| F10 Sound | 54 sounds incl. dungeon ambience | 60 | Reuse |
| F11 Auto-player for it | Walking-sim bot, sandbox bot | 15 | New bot needed |

Counts: 37 mechanics + 24 AI + 11 features = 72 rows. At 80 or more: 0 of 72 (0%). The nearest are M28 (60), E15 (70), E2 (55) and F10 (60).

## 9. To build (everything under 80)

### Code
1. **Grid and turn clock** (lifts M1, M2, M3, M4, M5, M6, M7, E1-E24, F8): a cell map with turns and speeds; everything else sits on it.
2. **Random room-and-corridor level builder with stairs and branch graph** (lifts M4, M32, M33, F1, F2, F5, F6).
3. **Character data: species, background, stats, experience levels, skills by use** (lifts M8-M12).
4. **Hit roll, evasion, armour slots, shield** (M17-M19, M23).
5. **Status effects and resistances** (M14, M15, M13).
6. **Spell system and magic points** (M21, E5, E6, M22).
7. **Items: unknown potions/scrolls, jewellery, wands, shops, gold** (M26-M29).
8. **Gods and altars** (M30, M31).
9. **Monster AI: packs and leaders, summons, splitters, hydra heads, lurkers, erratic flight, guardians** (E3, E6, E8, E10, E12, E14, E16, E18, E19).
10. **Rune collection, final realm, permadeath, run record** (M34, M36, F3, F4).
11. **A bot that plays a turn-based grid** (F11).

### Model / art
- **Cell tile set**: floor, wall, door, stairs, altar, water, lava (picture wanted: a 3D tile sheet in PS1 style).
- **Replacements**: a many-necked pond serpent, a stall-keeper, a splitting jelly, new uniques (recoloured existing models).

## 10. Not verified

- **Looked up**: Wikipedia (version, counts, win condition, online features); GitHub source: `branch-data.h` (all branch depths, entries, runes), `god-type.h` (god list), `skill-type.h` (skills), `dat/species` and `dat/jobs` folders (species and background lists), `dat/mons` for jackal, ogre, hydra, ancient lich and the last-hell lord (hp, AC, EV, attacks); the official blog (0.34 stable, 0.35 trunk changes).
- **From memory (marked above)**: normal move time 10, top level 27, spell levels 1-9, inventory 52 slots, hunger removal release, map size, run length, most trap kinds, stealth rules, secret doors, brands, ally commands, item identification rules.
- **Not read**: combat formulas, spell lists, item tables, the full monster list (the source has far more entries than the 24 patterns listed), piety numbers. The monster hit points are averages from `hp_10x`.
- **Edition**: 0.34.1 stable. 0.35 items (Gale Centaur, Mystic, Stalker, Gulch, new Xom, new Abyss entrance depth) are not counted.
- **Our code**: nothing opened; all from `WHAT_WE_HAVE.md`.
- **Owner decisions**: `dragon_red` resembles a classic western dragon and the original's dragon kinds; a hydra's head-regrow rule is an original trademark mechanic (kept as behaviour, new look).
