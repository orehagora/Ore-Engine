# Breakdown: RuneScape (Classic, 2001-2004 form, online multiplayer; other players are AI)

Edition: the original 2D "classic" game (beta 4 January 2001), not the 3D rewrite of 2004 or the 2007-style version. Facts looked up on Wikipedia and the Classic fan wiki (skills page and main page); combat rules were found only for the later game, so Classic combat numbers are "(memory)".
Our side comes from `library/titles/WHAT_WE_HAVE.md`; no project code was opened.

## 1. Core idea

A persistent online world where one avatar grows by doing: click to walk, click on a tree, rock, fish or monster and the avatar repeats the action while a skill level climbs. Eighteen skills (Classic) raise slowly, quests give story and rewards, and a PvP wilderness makes carried wealth risky. Other players fill towns, trade, chat and duel. What cannot be removed: click-to-act gathering loops that give experience, levels per skill to 99, automatic turn-style combat with a combat level, a bank and trade economy, quests, and a populated world.

## 2. Mechanics

### Camera and view
- **Isometric-style 2D world**: a flat angled view, the avatar and scenery are sprites or cut-out shapes; the camera can be turned a little (memory). Point and click for almost everything (Classic wiki).

### Movement
- **Click to walk**: a path is found to the clicked spot; running does not exist in Classic (memory). Doors, gates and stiles are click objects.
- **Distance and map**: the world is one large continent of tiles, divided into chunks, travel is on foot or by a few boats and spells (memory).

### Combat
- **Skills used**: Attack, Defence, Strength, Hits (hitpoints), Ranged, Prayer, Magic count towards combat level (Classic wiki).
- **Melee rounds**: both sides trade automatic rounds every couple of seconds until one dies or flees; each round rolls to hit then damage by level and gear (memory). The player picks a stance that shares experience between Attack, Strength and Defence (memory).
- **Attack styles**: melee, ranged with bows, magic with spells (the combat triangle exists in the later game; for Classic memory).
- **Combat level**: one number from the combat skills; the Wilderness gap rule uses it (memory for formula).
- **Starting hitpoints**: 10 (memory); food heals set amounts.
- **Fleeing**: a player may walk away after a few rounds; monsters follow a short way (memory).
- **Death**: the player respawns at the starting town, keeping 3 items of highest value (memory); the rest drops where he fell.
- **Prayer**: a points pool drained by active prayers; recharged at an altar (memory).

### Resources, gathering and crafting
- **Skills (18)**: Attack, Defense, Strength, Hits, Ranged, Prayer, Magic, Cooking, Woodcutting, Fletching, Fishing, Firemaking, Crafting, Smithing, Mining, Herblaw, Agility, Thieving (Classic wiki).
- **Level 99 cost**: 13,034,431 experience in one skill; a skill total tops out at 1782 (Classic wiki).
- **Gathering**: click a tree, rock or fishing spot; each swing rolls a chance by level and tool; the resource may run out and regrow after a wait (memory).
- **Production**: smelt ore at a furnace, forge at an anvil, cook raw food on a fire or range, fletch bows, craft leather and jewellery, mix herbs into potions (memory).
- **Fatigue**: a meter that rises with skill work and caps experience gain until the player sleeps (memory; Classic wiki links a fatigue page).
- **Tools**: pickaxe, axe, fishing rod and net; better metal tiers act faster (memory).

### World rules
- **Wilderness**: a northern zone where players may attack each other; the allowed level gap widens deeper in (memory); death drops everything but the kept items.
- **Free and paid**: free areas and skills, with paid membership for more (Wikipedia notes monthly membership began February 2002; the Classic split of areas is memory).
- **Safe spots**: banks and towns are safe from PvP; monsters stay in their own area (memory).
- **Respawn**: monsters and resources return after a delay (memory).

### Saving and UI
- **Bank**: a chest in towns holds extra items (memory).
- **Trading**: two players open a window, each offers items, both confirm (Wikipedia and Classic wiki mention players could trade and duel).
- **Duels**: staked fights between two players in a set arena (Classic wiki mentions duelling).
- **Chat**: public, private message, friends and ignore lists (memory; wiki says players on other worlds can private message).
- **Worlds**: five worlds at the end, each a separate copy of the map (Classic wiki).
- **Quests**: quest points per quest; the last released ended the list (Classic wiki).
- **Classes**: an early class choice gave slightly higher starting levels in related skills, later removed (Classic wiki).
- **Interface**: side menu tabs for stats, inventory (30 slots, memory), equipment, quest list, spells, prayers, friends.

## 3. Themes and features

- Cheerful medieval-fantasy towns, forests, mines, swamps, a desert, a dark north, castles and dungeons.
- Silly-serious humour in quest text.
- A shared world: crowds in town, shouting, trading, begging.
- Long grind with small rewards: the loop is the point.
- Quests with riddles, fetches and small boss fights.

## 4. Level layout and count

- One big continent in a single map, joined by roads, rivers, bridges and doors; regions have a theme and a danger level that rises roughly outward from the starting village (memory).
- Count: about 10 towns, 3-5 dungeons, one wilderness, an island or two (memory). Ours: one map of 6 regions (start, farm, forest, mines, desert, wilderness), 3 dungeons and 3 towns.
- Pacing: new players level in the safe south; ore, trees and fish improve with distance; monsters of rising combat level guard each region.
- Quest count and size: roughly 50 in the Classic end state (memory); ours: 12.
- Gates: skill level or quest completion for doors, mines, and bosses; the wilderness has no gate but risk.
- Session length: endless; a quest takes 5-30 minutes.
- Never copied: any named town, quest, puzzle chain or the real map.

## 5. Everything with AI

All other players are AI. A bot "player" in our version has a persona, an activity list, and acts on a schedule.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Low animal and vermin (rats, chickens, cows) | Aggressive or passive, 1-5 health, weak hits, respawn after a minute (memory) | `rat`, `bird`, `boar` (`rat`, `bird`, `boar`) |
| E2 | Goblin-class humanoids | Attack players below a combat level, 5-15 health (memory) | `goblin` is the original's own name: use `imp` (`imp`) |
| E3 | Skeletons and zombies of dungeons | Slow, 20-40 health, aggressive in dungeon only (memory) | `skeleton_warrior`, `zombie` (`zombie`) |
| E4 | Giant spiders, scorpions | Poison bite, 25-40 health (memory) | `spider`, `scorpion` (`scorpion`) |
| E5 | Hobgoblin and ogre class | Strong melee, high health, 40-80 (memory) | `orc_brute`, `armoured_ogre` (`orc_brute`) |
| E6 | Knights and guards | Stand in town, attack thieves who steal (memory) | `knight_enemy` as town watchmen (`knight_enemy`) |
| E7 | Wizards, dark mages | Ranged magic bolts, teleport away (memory) | `wraith` with spell bolts (`wraith`) |
| E8 | Dragons and giants at top | 100+ health, fire breath or heavy slams, drops rare gear (memory) | `wyrm`, `stone_golem` (`wyrm`) |
| E9 | Quest bosses | Scripted fights with one trick and a drop (memory) | `spider_queen`, `ice_elemental` etc. per quest |
| E10 | Wilderness players | Other players kill and loot you (Wikipedia: wilderness is open PvP) | PvP bots, see below |
| E11 | Shopkeepers and traders | Sell and buy at set price, stock refills over time (memory) | `h_farmer`, `h_builder` as shopkeepers (`h_builder`) |
| E12 | Bankers | Open the bank on click (memory) | `s_gent` banker (`s_gent`) |
| E13 | Quest givers and townsfolk | Stand, wander, talk by clicking dialogue (memory) | `h_civilian`, `s_granny`, `s_wizard`, `s_pirate` (`s_wizard`) |
| E14 | Skill masters | Teach and sell skill capes at level 99 (memory) | `s_worker` as trade masters |
| E15 | Animals for pets or herding | Wander (memory) | `goat`, `woolly` (`goat`) |
| E16 | Fishing, mining, tree resource | Not creatures: regrow after delay (memory) | `tree_pine`, `ore_rock` props |

### Other players (AI)
Our bots must play like live players:
- **Roles**: gatherers (woodcutters, miners, fishers), fighters (levelling on monsters), merchants (stand near a bank and offer trades), skillers (smith, cook), and PKers (hunt weak players in the wilderness).
- **Daily loop**: a bot picks a goal (reach a level, finish a quest), walks to the place, repeats the action until done, banks, sleeps when tired (fatigue), logs out and in with a name and shout.
- **Chat**: short canned phrases by mood, a few trade shouts, replies to nearby messages; never a real person's name or a real brand.
- **Trade**: accepts a fair offer, haggles by a factor; asks for more when the other seems rich (memory).
- **Combat**: fights up to a health threshold then eats or flees; avoids monsters 10+ levels above.
- **Wilderness PKer**: attacks players weaker than it by combat level, retreats on lower health, loots drops.
- **Bot numbers**: 15-30 bots in town at once, scaled by the player's distance (our limit).
- Bots are also what makes the "other players are AI" rule: no network. Bots can be seen doing visible actions (swinging, mining).

Groups of look-alike enemies share patterns; patterns covered: vermin, melee humanoid, undead, poison crawler, heavy brute, guard, caster, dragon-class, quest boss, PK player, shopkeeper, banker, quest giver, skill master, pet, resource. 16 patterns.

## 6. Goals and achievements

Goal: no end; raise skills to 99, finish quests, make money. Lose: death costs items; no game-over.

Achievement kinds:
1. First tree chopped.
2. First ore mined.
3. First fish caught and cooked.
4. First monster killed.
5. First bar smelted.
6. First item crafted.
7. Reach level 10, 30, 50, 99 in a skill (four ach.).
8. Combat level 50.
9. First quest done.
10. All quests done.
11. Enter the wilderness and return alive.
12. Win a duel.
13. Trade with another player.
14. Fill the bank.
15. Cast a first spell.
16. Pray for the first time.
17. Defeat a dragon-class foe.
18. Earn a skill total of 500.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "RuneScape", "Jagex" | A new name in the record |
| Skill names that are trademarks (Herblaw, Runecraft) | "Brewing", "Weaving" etc. (record data) |
| Real quests and quest story, NPC names, towns, bosses | Our own quest list and map |
| The real world map | A generated map in our own style |
| Item lists (named swords, metals, runes), gear tiers | Generic tiers: copper, iron, steel in our naming |
| Monster names and designs (goblin, hobgoblin) | `imp`, `orc_brute`, etc. in section 5 |
| Character art, interface art, music | New models, 2D UI, new loop |
| Membership paid layer | Not carried; one free world |

Not-allowed list: the title, studio, skill names that are brand terms, any real quest, NPC, town, boss, rune or item list, the real map, the original's music and UI art.

## 8. Match against what we already have

Base: the walking sim is the closest base (third-person, click or key walk, props), but it has no combat, no inventory, no HUD but one text label. The block sandbox has combat, inventory, gathering, crafting and saves but is first person with blocks. A hybrid of the two is needed. WHAT_WE_HAVE says no multiplayer, no click-to-walk, no cursor play outside sandbox screens, and no vehicles.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Click-to-walk with path | walking-sim bot A* pathing | 35 | Mouse clicks to ground, reuse A* |
| M2 Isometric/third-person view | walking-sim follow camera | 55 | Higher fixed pitch |
| M3 Click on object to act | `Sandbox::looked_at`, use press | 35 | Mouse-pick in 3D |
| M4 18 skills with levels | stats and xp level in sandbox | 20 | New skill table |
| M5 XP table to 99 | xp level formula (single) | 25 | Per-skill |
| M6 Gather by repeated rolls | mining hold-to-dig | 40 | Roll per tick |
| M7 Resource regrow | sapling regrow, spawn | 40 | Timer |
| M8 Smelt, cook | furnace smelting | 60 | More recipes |
| M9 Smithing, fletching, crafting | crafting grid | 35 | Station recipes |
| M10 Herb brewing | none | 10 | New |
| M11 Auto-combat rounds | melee hold and hit | 45 | Auto rounds with rolls |
| M12 Combat stances | none | 5 | Stance choice |
| M13 Combat level | none | 5 | Formula |
| M14 Ranged and magic | bow, bolts | 40 | Spells, runes |
| M15 Prayer pool | none | 5 | New |
| M16 Hitpoints and food | health, hunger, food heal | 70 | Retune |
| M17 Death keeps 3 items | death bundle | 55 | Keep rule |
| M18 Inventory 30 slots | 36 slots | 80 | Retune |
| M19 Bank | chests (27 slots) | 65 | Bank item |
| M20 Trade window | trade list with villagers | 25 | Two-sided window |
| M21 Duels | none | 5 | New |
| M22 Fatigue | hunger drain | 45 | New meter |
| M23 Shops | villager swaps | 40 | Prices and stock |
| M24 Quests with state | achievements, events | 25 | Quest records |
| M25 Wilderness PvP zone | none | 10 | Rule plus bots |
| M26 Chat and friends | none | 0 | Text and bubbles |
| M27 Saving of character | one sandbox save | 55 | Per-skill save |
| M28 Prayer, spells UI tabs | pause menu, sandbox screens | 25 | Tabs |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Vermin | `rat`, `bird`, `boar` models, passive AI | 75 | Data |
| E2 Goblin class | `imp` | 70 | Data |
| E3 Undead | `zombie`, `skeleton_warrior` | 80 | Data |
| E4 Poison crawlers | `spider`, `scorpion`, no poison | 55 | Poison |
| E5 Brutes | `orc_brute`, `armoured_ogre` | 75 | Data |
| E6 Town guards | `knight_enemy`, no guard AI | 40 | Guard rule |
| E7 Casters | `wraith`, ranged AI | 45 | Spells |
| E8 Dragon-class | `wyrm`, dragon AI | 55 | New |
| E9 Quest bosses | boss code | 40 | Scripts |
| E10 PvP players | none | 5 | New bot |
| E11 Shopkeepers | villagers | 50 | Shop UI |
| E12 Bankers | villagers | 45 | Bank UI |
| E13 Townsfolk and quest givers | villagers, no talk | 30 | Dialogue |
| E14 Skill masters | villagers | 40 | Data |
| E15 Pets and animals | `goat`, `woolly`, passive | 80 | Data |
| E16 Resources | props | 70 | Interactable |
| E17 Player bots (gatherer, fighter, merchant) | sandbox auto-player | 20 | New bot set |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Big open continent | endless worldgen | 50 | Fixed map from tiles |
| F2 Towns with buildings | level pieces (`house_small`, `shop_front`) | 55 | Assemble |
| F3 Dungeons | none (no caves in walking sim) | 20 | Interiors |
| F4 Rivers and bridges | `bridge_segment`, water sheet | 50 | Place |
| F5 Region danger rules | biome rules | 40 | Level bands |
| F6 Quests (12) | none | 15 | Data |
| F7 Achievements | `achievements.cpp` | 60 | Skill counters |
| F8 HUD tabs | sandbox HUD | 35 | Tabs |
| F9 Pause | both bases | 80 | Works |
| F10 TV picture fit | 276 x 191 | 55 | Small icons |
| F11 Sound | pickup, hit, door | 65 | Reuse |
| F12 Many characters on screen | creatures capped at 12 wild | 35 | Raise caps |
| F13 Auto-player | walking-sim bot | 20 | Skill-grind bot |

Counts: mechanics 28 + AI 17 + features 13 = 58 rows. At 80 or more: 4 of 58 (7%): M18, E3, E15, F9.

## 9. To build (everything under 80)

### Code
1. Click-to-walk and click-to-act with a 3D mouse pick: M1, M3.
2. Skill and XP system with 18 skills: M4, M5, M6, M7, M22.
3. Auto-combat, stances, combat level, death rule: M11-M13, M17, M21.
4. Inventory screens, bank, trade, shops: M19, M20, M23, M28, E11, E12.
5. Production stations: M8-M10.
6. Magic, ranged and prayer: M14, M15.
7. Player-bot population with roles, chat and PK: E10, E17, M26, M25.
8. Quest and dialogue system: M24, E13, F6.
9. Fixed continent with towns and dungeons: F1-F5.
10. Guard, poison, boss logic: E4, E6, E7, E8, E9.

### Model / art
- New models: guild shop signs, bank booth, anvil, furnace (have `anvil`, `furnace_stone`), rune stones, three armour tiers, ten npc outfits.
- picture wanted: a town square mock with 6 bots at work, for the crowd look (F12).
- Music: two looping town and dungeon themes.

## 10. Not verified

- Looked up: Wikipedia (4 January 2001 beta, 2004 rewrite, Wilderness PvP, membership from February 2002, trade and Wilderness limits in 2007); the Classic fan wiki (18 skills and names, 13,034,431 experience to level 99, 1782 total, classes at creation, five worlds, point-and-click 2D, trade and duel, quest points); an Old School wiki read gave later-game facts which were not used for Classic.
- Still from memory: starting hitpoints, combat round rules, stances, combat level formula, 3 items kept on death, fatigue rule, Wilderness level ranges, bank and inventory size, map counts, quest count, monster stats, drop kinds.
- Skills page note: the later game has 24 skills; Classic has 18, which is what is used.
- Scores are from WHAT_WE_HAVE only; no project code opened.
- Flag for owner: the multi-skill grind economy is this game's trademark; mechanics kept, names changed.
