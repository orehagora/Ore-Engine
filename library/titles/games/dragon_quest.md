# Breakdown: Dragon Quest (first game, 1986 Famicom / 1989 NES release, single player, one hero)

Facts: Wikipedia ("Dragon Quest (video game)"), dragon-quest.org (spell list, enemy table, hero stats, game article); the rest marked "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only. Numbers are the original NES values the wiki lists.

## 1. Core idea

One hero walks a tiled overworld with a few towns and caves, meets single monsters at random, and fights each in a
menu-driven turn battle (fight, spell, item, run). Winning gives experience and gold; gold buys better gear; levels
give spells and tougher stats. A king is the save point and the place you wake after dying. The goal is a chain of
key items, a bridge and a final dragon-king. Cannot be removed: random one-on-one menu battles, the grind of
levels against gold, towns that sell gear, and a map that grows from safe fields to deadly ones.

## 2. Mechanics

**Camera and view**
- **Overworld view**: top-down tile map, the hero in the middle, one screen scrolling (memory).
- **Battle view**: the monster fills the screen, the hero is off-screen (Wikipedia: first-person battle view).
- **Menus**: a command window with talk, status, stairs, search, spell, item, door (memory).

**Movement**
- **Tile walk**: four directions, one tile per step (memory).
- **Terrain cost**: grass, hills, forest, desert and swamp; swamp and barrier tiles hurt (memory); mountains and water block (memory).
- **Warps**: stairs between floors; spells that leave a cave or return to the first castle (dragon-quest.org spell list).
- **Light**: dark caves show only a small circle unless a torch is used or a light spell is cast (dragon-quest.org: light spell lights about four times a torch).

**Combat**
- **Battle**: one enemy at a time; enemies never come in groups (dragon-quest.org).
- **Commands**: fight, run, spell, item (Wikipedia).
- **Turn order**: the hero and monster act in turn; speed decides who goes first (memory).
- **Run**: success chance depends on speed and monster class (memory; wiki gives no odds).
- **Damage**: from attack against defence with a random spread (memory).
- **Monster special acts**: spells, fire breath, sleep, fizzle (dragon-quest.org enemy table: 17 spell users, 5 fire breathers).
- **Mini-boss**: a stone golem blocks a road: 70 HP, 120 attack, 60 defence, 255 attack speed, 5 xp, 10 gold (dragon-quest.org).
- **Final boss**: two forms; the first has 100 HP and casts a fire spell and a silence spell; the second has 130 HP and strong fire breath; neither gives xp or gold (dragon-quest.org).
- **Boss offer**: the dragon-king offers half the world; saying yes ends the game badly (Wikipedia: the player may decline).

**Resources and levels**
- **Level cap**: 30 (dragon-quest.org).
- **Experience needed**: level 2 at 7 points; level 10 at 2,000; level 20 at 26,000; level 30 at 65,000 (dragon-quest.org Hero page).
- **Max stats at level 30**: about 195 HP, 193 MP (two lists disagree: 177 and 178), 136 strength, 126 agility, 63 resilience (dragon-quest.org; sources conflict, see section 10).
- **Spells**: 10, learned by level: 3, 4, 7, 9, 10, 12, 13, 15, 17, 19; MP costs 2, 2, 2, 3, 4, 5, 6, 8, 10 (dragon-quest.org list). Kinds: small heal (25 HP, 4 MP), big heal (90 HP, 10 MP), small fire (about 15-20), big fire (about 60, 5 MP), sleep, silence, light, leave-dungeon warp (6 MP), return-to-castle warp (8 MP, outdoors only), fewer-encounters ward.
- **Gold**: dying costs half your gold (Wikipedia); items sell for half price (Wikipedia).
- **Items**: 15 item kinds in total (dragon-quest.org); limited carry (Wikipedia); stackable herbs, keys, torches, water, wings, and key items (a light orb, a rain staff, a sun stone, an emblem, a ring).
- **Equipment**: one weapon, one armour, one shield; helmets have no slot (dragon-quest.org); newer replaces older.
- **Keys**: magic keys break after use; sold at key houses in three towns (dragon-quest.org).
- **Shops**: weapons, armour, items, a holy-water shop, a key house, inns (dragon-quest.org, memory for inn price).
- **Hero stats**: the hero has no choices; stats come from a fixed level table (memory).

**World rules**
- **Random encounters**: steps trigger a monster; danger by map region (memory).
- **Regions by danger**: tiles near the first castle spawn weak monsters; far regions spawn the strongest (memory).
- **Bridge**: a rainbow bridge made from three key items crosses the water to the last island (dragon-quest.org: Sphere of Light, Staff of Rain, Sunstone).
- **Day and night**: none (memory).

**Saving and UI**
- **Save**: talk to the king (dragon-quest.org); NES version has battery saves, the Japanese version had passwords (Wikipedia).
- **Death**: you wake at the king's castle with half gold; no game over (dragon-quest.org).
- **UI**: text boxes with typewriter lines; a status window with level, HP, MP, gold, xp (memory).
- **Sound**: a short fanfare on levelling; battle music; overworld music; town music (memory).

## 3. Themes and features

- Tone: gentle fairy tale with a hint of danger; a lone hero on a quest to retake a stolen glowing orb and a princess.
- Places: a home castle, four more towns and a ruined one, five dungeons including a final castle on an island (Wikipedia: five towns, five dungeons).
- One mode: single quest, one save slot.
- Features: random fights, a grind-and-shop loop, a sealed final island.

## 4. Level layout and count

- One overworld about 120 x 120 tiles (memory) ringed by water and mountains, with a small starting continent and an island across a bridge.
- Towns: 5 (Wikipedia). Dungeons: 5 (Wikipedia). Plus one castle at the start and one at the end.
- Connections: walkable paths; a cave tunnel that crosses a mountain; a boat-less bridge for the final island.
- Gating: danger and a road-blocking golem block the early region; a key item chain unlocks the final island; no door-to-door order.
- Pacing: 10-20 hours for a first run (memory); the early hour is grinding to level 5-7.
- Our version: same counts (5 towns, 5 dungeons, 2 castles) on a drawn map of our own with a different geography and a different key-item chain.

## 5. Everything with AI

The roster has 40 table rows (dragon-quest.org) grouped by behaviour into patterns. Numbers from the wiki's category ranges.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Weakest blob (1 kind) | HP 3, attack 5, 1 xp, 1 gold; melee only; fled from easily | **Spore puff** [`spore_puff`] |
| E2 | Early plain melee animals (about 5 kinds) | HP 3-20, attack 5-25, melee, no spells; early fields | **Rat** [`rat`], **Boar** [`boar`] kinds on the same stats |
| E3 | Early insects and flyers (3 kinds) | Melee, sometimes two attacks, low defence | **Giant beetle** [`giant_beetle`], **Bat** [`bat`], **Wasp swarm** [`wasp_swarm`] |
| E4 | Mid plain melee (about 5 kinds) | HP 20-70, attack 25-70; hit hard; slow | **Orc brute** [`orc_brute`], **Sewer gator** [`sewer_gator`], **Scorpion** [`scorpion`] |
| E5 | Skeleton and armour class (3-4 kinds) | Melee plus a spell on later ones; high defence | **Haunted armour** [`haunted_armour`], **Skeleton warrior** [`skeleton_warrior`] |
| E6 | Ghost and wisp casters (3 kinds) | Cast sleep, silence and small fire; dodge; low HP | **Ghost** [`ghost`], **Wraith** [`wraith`], **Fire sprite** [`fire_sprite`] |
| E7 | Cultist casters (4 kinds) | HP 15-90, cast fire and heal; defence 12-255 range for casters | **Goblin** [`goblin`] mage variants, **Imp** [`imp`] |
| E8 | Magic metal blob (1 kind) | Very high defence (255), tiny HP, flees often; casts | **Snow slider** [`snow_slider`] with a bright shell |
| E9 | Hybrid beasts with fire (2 kinds) | Melee plus a fire breath | **Wyrm** [`wyrm`], **Crab** [`crab`] |
| E10 | Wizard casters (3-4 kinds) | Cast stronger fire, sleep, heal; mid HP | **Ice elemental** [`ice_elemental`], **Floating eye** [`floating_eye`] |
| E11 | Knights (3 kinds) | Melee plus spells; high attack | **Knight enemy** [`knight_enemy`] colour variants |
| E12 | Big golems (3 kinds incl. mini-boss) | HP up to 160, attack up to 120, no spells; slow; some block a road | **Stone golem** [`stone_golem`], **Mech walker** [`mech_walker`] |
| E13 | Dragons (3 kinds) | Fire breath; red dragon casts sleep; HP 65-100, attack 88-120; 45-100 xp | **Wyrm** [`wyrm`], **Spider queen** [`spider_queen`], **Armoured ogre** [`armoured_ogre`] as three tough variants |
| E14 | Dragon-king form one | HP 100; casts fire and silence; offers half the world; no xp or gold | new model: tall robed horned lord on a throne |
| E15 | Dragon-king form two | HP 130; fire breath; no xp or gold | new model: huge coiled drake, the lord's true shape |
| E16 | Wandering king (quest giver) | Stands in the throne room; saves, restores, resets death | **Queen** [`s_queen`] |
| E17 | Town folk (many) | Stand or wander in towns; give hints, sell wares, rent beds | **Farmer** [`h_farmer`], **Builder** [`h_builder`], **Healer** [`h_healer`], **Granny** [`s_granny`] |
| E18 | Princess to rescue | Held in a cave; follows you once freed; picked up by the hero | **Maid** [`s_maid`] |
| E19 | Shopkeepers (weapons, armour, items, keys, holy water) | Stand behind a counter; sell and buy at half price | **Chef** [`s_chef`], **Worker** [`s_worker`] |
| E20 | Inn keeper | Heals HP and MP for a fixed fee | **Cosy man** [`s_cosy`] |

Ally: only the princess (E18). No companion party.

## 6. Goals and achievements

- Goal: beat the dragon-king; subgoals: reach levels, get the key item chain, build the bridge. Lose: none (death costs half gold).
- Achievements (our words): first fight won; level 5; level 10; level 20; level 30; first spell; learn all 10 spells; first town; visit all 5 towns; buy first armour; buy a shield; win with no item; win a fight at 1 HP; flee 10 fights; kill the road golem; defeat the first dragon; get all three key items; cross the bridge; reach the final castle; beat the lord; decline the offer; die once; die 10 times; finish under 5,000 steps (memory).

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Dragon Quest" / "Dragon Warrior" and "Erdrick" | Our own title from the typed prompt; our own hero legend |
| The hero, king, princess, dragon-king and their names | Section 5 characters, our names |
| The ten spell names (Heal, Sizz, Snooze, Glow, Fizzle, Evac, Zoom, Holy Protection, Midheal, Sizzle) | Our own words for the same ten kinds |
| The monster names and look-alikes (e.g. the blue teardrop slime) | Section 5 models and names |
| The three bridge key items and the emblem items | Three of our own key items |
| The map shape and town and dungeon positions | A newly drawn map with the same counts |
| Overworld, battle and town music | Our own music |
| The first-person battle screen layout | Our own layout |
| The orb and princess story and every line of dialogue | Our own story and text |

Not allowed for a building agent: the title; the hero's lineage; all spell names; all monster names and silhouettes; the key-item names; the tune; the map; the story.

## 8. Match against what we already have

Base it would run on: neither base. A menu battle needs a turn screen with a monster picture and command window; the walking sim supplies a world and one text label; the sandbox supplies hero stats, hunger-like numbers, an inventory and saving.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Overworld tile view | third person camera | 20 | A tile-step mode is new |
| M2 Battle view | none | 0 | Model picture and window |
| M3 Command menus | sandbox screens, mouse driven | 40 | Keyboard menu list |
| M4 Tile walk | walking (continuous) | 25 | Step movement |
| M5 Terrain cost | none | 5 | Tile data |
| M6 Warps | gateways in realms | 30 | Spells and stairs |
| M7 Torch and light | torches, light level | 50 | Light radius |
| M8 Turn battle | melee only, real time | 15 | New turn loop |
| M9 Run chance | creatures flee | 10 | Formula |
| M10 Damage formula | creature damage | 25 | Data and formula |
| M11 Monster spells and breath | `attacks` data shapes | 35 | Per-monster list |
| M12 Mini-boss golem | boss code | 35 | Fixed stats |
| M13 Final boss in two forms | dragon, one phase | 20 | Two stage fight |
| M14 Boss offer | none | 0 | Dialogue choice |
| M15 Level cap 30 and xp table | xp and levels, no stats | 40 | Stats and table |
| M16 Stat growth | none | 10 | Table |
| M17 Ten spells | none | 5 | Spell list and MP |
| M18 Gold and half-loss | death bundle | 30 | New rule |
| M19 Items and key items | `items.json`, key items `opens` | 55 | Data |
| M20 Equipment slots | one armour slot | 35 | Weapon, shield |
| M21 Keys that break | none | 15 | Use counter |
| M22 Shops, half price | trading list | 55 | Gold prices |
| M23 Random encounters | spawning | 15 | By step and region |
| M24 Region danger | spawn pools | 35 | Region table |
| M25 Bridge from three items | gateways with `opens` | 35 | Chain data |
| M26 King save | sandbox save | 60 | Place and rule |
| M27 Death at the king | death and bed | 55 | Gold loss |
| M28 Text boxes | text label | 30 | Typewriter box |
| M29 Sound | `level_clear`, `hit`, `magic_cast`, music | 60 | New tunes |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Weakest blob | `spore_puff` | 55 | Stats only |
| E2 Early animals | `rat`, `boar` | 55 | Stats |
| E3 Insects and flyers | `giant_beetle`, `bat`, `wasp_swarm` | 55 | Stats |
| E4 Mid melee | `orc_brute`, `sewer_gator`, `scorpion` | 55 | Stats |
| E5 Armour and skeletons | `haunted_armour`, `skeleton_warrior` | 50 | Stats and spell |
| E6 Casters, ghosts | `ghost`, `wraith`, `fire_sprite` | 50 | Spells |
| E7 Cultists | `goblin`, `imp` | 50 | Spells |
| E8 Magic blob | `snow_slider` | 40 | Defence data |
| E9 Fire hybrids | `wyrm`, `crab` | 45 | Breath |
| E10 Wizards | `ice_elemental`, `floating_eye` | 45 | Spells |
| E11 Knights | `knight_enemy` | 55 | Stats |
| E12 Golems | `stone_golem`, `mech_walker` | 55 | Stats |
| E13 Dragons | `wyrm`, `spider_queen`, `armoured_ogre` | 45 | Breath and sleep |
| E14 Lord form one | no model | 5 | New model |
| E15 Lord form two | no model | 5 | New model |
| E16 King | `s_queen` | 50 | Save and talk |
| E17 Town folk | `h_farmer` and others | 60 | Text lines |
| E18 Princess | `s_maid` | 35 | Follow rule |
| E19 Shopkeepers | `s_chef`, `s_worker` | 55 | Counters |
| E20 Inn keeper | `s_cosy` | 55 | Heal rule |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Overworld 120 x 120 | endless smooth world | 30 | Fixed map data |
| F2 5 towns | village (one) | 30 | More town records |
| F3 5 dungeons | caves in voxel | 25 | Fixed levels |
| F4 Two castles | none | 15 | Level pieces exist |
| F5 Key item chain | gateways | 35 | Data |
| F6 Pacing and grind | none | 15 | Tuning |
| F7 Main menu | `game.cpp _menu` | 90 | Title only |
| F8 Achievements | `achievements.cpp` | 50 | New counters |
| F9 Pause and options | `hud.cpp pause_menu` | 85 | Reuse |
| F10 Auto-player | both bots | 5 | Battle brain |

Counts: mechanics 29 + AI 20 + features 10 = 59 rows. At 80 or more: 2 of 59 (3%) (F7, F9).

## 9. To build (everything under 80)

**Code**
1. Turn battle: one monster, four commands, run chance, damage, xp and gold (lifts M2, M3, M8-M10, M15, M16, M18, M27).
2. Spells and monster special acts, two-form final boss (lifts M11, M13, M17, E5-E15).
3. Tile overworld with step encounters and region tables (lifts M1, M4, M5, M23, M24, F1).
4. Towns, shops, inns, king save, dialogue (lifts M14, M22, M26, M28, E16-E20, F2).
5. Dungeons, keys, key-item chain and bridge (lifts M6, M20, M21, M25, F3-F5).
6. A battle-menu bot (lifts F10).

**Model / art**
- Two new boss models (lord, true shape); a battle backdrop; picture wanted: the battle screen at 276 x 191 with the monster centred and the window below.

## 10. Not verified

- Looked up: Wikipedia "Dragon Quest (video game)" (1986/1989 release, one hero, four battle commands, ten spells, five towns and five dungeons, half gold lost on death, half price selling, save by the king, passwords in Japan); dragon-quest.org (spell levels, MP, effects; 40 enemy rows grouped 16 plain, 17 spell users, 5 fire breathers; golem and dragon stats; final boss stats; xp for levels 2, 10, 20, 30; max stats; 15 items; key items for the bridge; helmets no slot).
- Conflict: max stats at level 30 appear as 195 or 177 HP and 193 or 178 MP in two lists; one other guide gave 70,000 xp at level 30 against 65,000 here.
- Conflict: wiki spell-cost list gives heal 4 MP; I took the table as shown.
- From memory: map size, battle speed order, run odds, damage formula, encounter rates, no day and night, music, terrain damage, inn price, hero stats being fixed.
- Project: only `WHAT_WE_HAVE.md`.
- The roster has 20 grouped patterns here because the original has 40 enemies, not a very large roster.
- Owner decision: the final lord's offer of half the world is a signature behaviour; kept, look and words changed.
