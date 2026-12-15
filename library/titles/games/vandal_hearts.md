# Breakdown: Vandal Hearts (1996, the first game, PlayStation, single player turn-based tactics)

Edition chosen: the first game, Konami, Japan October 1996, North America March 1997, Europe June 1997 (a Saturn port in 1997 and a Windows port in 1998 are the same game). The 1999 sequel and the 2010 prequel are different games and are not used. Facts came from the English encyclopedia article, a fan-made complete guide on GitHub pages, two reviews and a retro blog (section 10). Our side comes from `library/titles/WHAT_WE_HAVE.md`. All wording is our own.

## 1. Core idea

A small army of about a dozen named fighters marches through a war story, one battle after another. Each battle is a grid map seen from a rotatable isometric camera. You move all your units, the enemy moves all of theirs, and so on until the goal is met. Units belong to classes that beat each other in a rock-paper-scissors ring (spears beat bows, bows beat flyers, flyers beat swords, magic beats armour). Between battles you walk a town to shop, heal, promote and listen. The hero must survive every battle. Cannot be removed: the player-phase / enemy-phase grid battle, the class ring, movement that can be split, the hero-dies-you-lose rule, and the town between fights. Without these it is just a map with sprites.

## 2. Mechanics

**Camera and view**
- **Rotating isometric view**: the battlefield is true 3D with flat 2D character sprites on top; the camera turns in 90-degree steps and the review calls turning "nearly essential" to see behind walls.
- **Zoom**: a few fixed zoom levels and a flattened, reduced overview of the whole map.
- **Cursor**: a square cursor moves cell to cell; highlights show where a unit may move or hit.
- **Info windows**: unit name, class, level, HP, MP and stats on a panel when a unit is selected (stat list below).

**Turn and movement**
- **Phases**: the player always moves first, in any order; when every friendly unit has acted (or you end the phase) the hostile side moves all its units.
- **Move allowance**: each unit has a number of cells it may walk a turn; it may spend it all at once or split it across several short moves.
- **Move then act**: a unit can walk and then attack, but cannot walk after attacking.
- **Blocked cells**: water, trees and buildings cannot be entered by ground units; other units block cells; ground height matters (slopes help or hurt, memory on the exact numbers).
- **Flying units**: the flyer classes ignore water, walls and obstacles when moving.
- **Slow heavy units**: the armoured class moves very slowly and often cannot reach the fight.

**Combat**
- **Basic attack**: pick a cell next to the target (melee) or in line at range (archer); orthogonal directions only for archers (a reviewer complains archers cannot shoot diagonally).
- **Counterattack**: a unit that is hit counters if the attacker is inside its own reach, so melee on melee trades blows and bows at long range are not countered.
- **Class ring**: swordsman line and armour line beat archers; archers beat flyers; flyers beat swordsmen; mages hit armour especially hard; mages are fragile against anything physical.
- **Stats**: attack (damage dealt), defence (damage cut), agility (said to affect evasion and order; memory on how), HP, MP.
- **Direction and height bonus**: attacking from behind or from higher ground raises hit and damage (memory; no lookup found for this game).
- **Healing attacks and magic**: casters hit a group at range; healers restore HP; spells cost MP.
- **Spell shape**: each spell has a range in cells and a splash width: for example range 4 single target, range 5 with a 2-cell splash, self-centred with 1-cell radius, and one that covers the whole map.
- **Buffs and status**: spells that raise attack or defence, hold an enemy still, poison (item-taught spells exist: hold, poison, self-heal, perfect guard, healing circle, thunder ball, dagger storm, dark hurricane, rainbow storm; the full spell list was not read).
- **Ranged without counter**: long-range archers and mages strike from where a melee unit cannot answer.
- **Critical and miss**: hit chance exists (memory); no data found.

**Units, classes and growth**
- **Starting classes**: soldier, archer, mage, healer (the fan guide); the encyclopedia article lists seven classes in play: swordsman, armour, archer, flyer, monk, mage, cleric. Both are written here; the replacement list is by role.
- **Promotion at a dojo in any town**: at level 10 one of two branches; at level 20 a final class; flyer and bowman branches come from the archer; guardsman and swordsman from the soldier; sorcerer and monk from the mage; bishop and monk from the healer.
- **Hero line**: the hero has his own promotion line with a hidden top class that needs all six prisms of the optional trials.
- **Experience**: each action earns experience; acting below the standard level earns more, at standard normal, above standard less; self-cast spells give a fixed amount.
- **Level up**: raises stats; no free point allocation (memory).
- **Equipment**: each unit wears weapon, armour and head gear (the retro blog says two items each; the three-slot count is memory); gear comes in cheap inferior and costly superior grades that differ only in damage; some map chests hold gear better than any shop.
- **Items**: healing items and magic-restoring items; the restoring item gives about one spell's worth and costs a turn; using an item takes the unit's action.
- **Shops and money**: iron gear about 500 gold a piece in the first act, steel about 1,800 in the second, great/master about 6,000 in acts three and four, dragon-grade about 7,000 and up in acts five and six; sell-only treasure of 1,000, 4,000 and 5,000 gold.
- **Unique items**: one-off named weapons from chests and a final-act key item.

**Battle goals and loss**
- **Win kinds**: defeat all enemies (most stages); defeat a boss; reach an exit cell; hold a position or defend structures for a number of turns; beat a time limit; stop the enemy from escaping; escort a non-fighter; kill some enemies and spare others.
- **Loss kinds**: the hero dies (always); a named ally dies; a defended object is destroyed; time runs out.
- **Party member death**: other units may fall; each costs gold and they return for the next stage.
- **Restart**: a lost battle is retried from its start.

**Town and between battles**
- **Town mode**: walk a small town; shops (weapons, armour, items), a dojo for promotion, an inn or healer, people who give advice.
- **Story scenes**: text and portraits between battles with set speakers.
- **Acts and stages**: 34 story battles over 6 acts (the guide), about 5 battles an act (the retro blog).
- **Optional trials**: 6 extra battles (the Trials of Toroah in the guide); finishing them unlocks the hero's top class and changes the ending.
- **Secret finds**: hidden items and hard-to-find secret stages.
- **Saving**: memory-card save in town and between battles (memory: no mid-battle save).

**UI and sound**
- **Menus**: command list on the selected unit (move, attack, magic, item, wait); cursor-driven.
- **Music and effects**: a set of stage themes and hit sounds (original music is never reused).

## 3. Themes and features

- **Tone**: dark medieval war drama: a republic slides into tyranny and a few outlaws push back; grim, with humour moments.
- **Modes**: story only: no free play, no versus.
- **Places**: forests, fortresses, villages, caves, bridges, castle halls, mountain passes, a temple of trials.
- **Party**: 12 named fighters joining over the story (the guide says 12; the retro blog says about a dozen).
- **Endings**: more than one, depending on the trials.
- **Look**: low-detail 3D maps, big 2D sprites, hand-drawn portraits.

## 4. Level layout and count

- **Layout style**: each stage is a rectangular grid (memory: about 12 x 12 to 20 x 20), several heights, cover by water, trees and walls; deployment boxes on one side for you, enemy start spread across the rest.
- **Counts**: 34 story battles over 6 acts; 6 optional trial battles (40 in all); about 5 battles per act; plus secret stages (count not found).
- **Order and gates**: strictly linear story: win a battle to reach the next; the trials open late (Act V or later, memory) and are optional.
- **Enemy force**: each stage places 6 to 20 units (memory); reinforcements appear in a few stages (memory).
- **Run length**: a battle takes 10 to 25 minutes; the whole game about 25 to 30 hours (memory).
- **Pacing**: tutorial-like first battles, one new rule or class per act, boss at the end of an act.
- **Our version**: 6 acts, about 30 stages plus 6 optional trials, each stage a grid of 12 to 18 cells a side with 2 to 4 height levels; layouts invented, recorded here only as counts and rules.

## 5. Everything with AI

Notes: enemies follow one general rule: they go for the unit they can reach with the lowest HP; bosses use the same logic as soldiers but with low HP so they fall in a few hits (retro blog). In combat the AI also must follow the class ring.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Foot soldiers (sword line) | Melee; move allowance average; pick the lowest-HP reachable target; counter when hit; beat archers, lose to flyers. | **Bog goblins** [`goblin`]. |
| E2 | Heavy armour units | Very slow; high defence; weak to magic; beat nothing but archers; rarely reach the fight. | **Plate husks** [`haunted_armour`]. |
| E3 | Archers | Ranged, no counter at long range; cannot shoot diagonally; beat flyers; lose to melee; keep a gap. | **Bone archers** [`skeleton_warrior`]. |
| E4 | Flyers (bird riders) | Move over water and walls; hit ground units hard; die in one arrow volley; weak to archers. | **Wasp riders** [`wasp_swarm`]. |
| E5 | Mages | Long-range area spells; beat armour; fragile; vulnerable to flyers and archers; can target the whole map with the biggest spell. | **Cinder sprites** [`fire_sprite`]. |
| E6 | Healers and clerics | Heal allies, buff attack and defence, decent range magic; stay behind the line. | **Moss shamans** [`mushroom_walker`]. |
| E7 | Monk-type brawlers | Mixed melee and healing; average everything. | **Cave brawlers** [`yeti`]. |
| E8 | Bosses | Same decision rule as soldiers; low HP; a signature big attack with a set move; end of an act. | **Act wardens**: new model per act (a huge stone idol; a rock giant [`stone_golem`]; a hulking brute [`orc_brute`]; a spider queen [`spider_queen`]; a dune worm [`sand_worm`]; a winged dragon [`wyrm`]). |
| E9 | Escort or guest NPCs (to protect) | Do not attack; move on set paths; losing them ends the battle. | **Pilgrim travellers** [`h_trainer`, `h_farmer` actors in new colours]. |
| E10 | Fleeing or escaping enemies | Run toward an exit cell; the player must stop them in time; do not fight back. | **Slinking rats** [`rat`]. |
| E11 | Defenders of towers (hold-out stages) | Attack a structure or approach it each turn; the player defends it for N turns. | **Siege crawlers** [`mech_walker`]. |
| E12 | Reinforcement waves (memory) | A group appears at an edge or gate on a set turn. | **Gate spawns** [`giant_beetle`] on a turn number. |
| E13 | Spared-enemy stages (do not kill certain units) | Some units are marked allies in disguise: harming them fails the stage. | **Masked pilgrims** [`h_civilian` actor in the enemy's colours]. |
| E14 | Trial guardians (optional battles) | Single tough unit per trial with a set gimmick; defeat grants a prism. | **Shrine sentries** [`wheel_sentry`, `turret`, `treasure_mimic`, `ghost`, `ice_elemental`, `wraith`]. |
| E15 | Player-side allies (the dozen named fighters) | Controlled by the player; classes and growth as in section 2. | **Our dozen**: [`h_swordsman`, `h_mage`, `h_healer`, `h_hunter`, `h_fighter`, `h_soldier`, `h_survivor`, `h_adventurer`, `h_explorer`, `h_marine`, `h_rookie`, `h_agent`] with new names. |
| E16 | Town people | Stand and give advice lines; some sell. | **Villagers** [`h_farmer`, `h_builder`, `h_healer`]. |

## 6. Goals and achievements

**Goals**: win every battle with the hero alive; grow the dozen; promote them; find the secret stages; clear the trials; see the best ending.
**Win and lose**: the story ends when the final battle is won. Loss on a battle: hero dies, a key ally dies, a defended thing falls or time runs out. There is no game over: you retry.

Achievement kinds (our words):
1. Win the first battle. 2. Win a battle without losing a unit. 3. Win a battle in fewer than 10 turns. 4. Promote a unit for the first time. 5. Reach the final class on a unit. 6. Buy a top-grade weapon. 7. Find a chest with better gear than a shop sells. 8. Use each class once. 9. Win by reaching an exit cell. 10. Defend a position for the full number of turns. 11. Stop every escaping enemy. 12. Win a spare-the-others stage. 13. Finish an act. 14. Finish all six acts. 15. Finish one trial. 16. Finish all trials. 17. Defeat a boss in one turn. 18. Have a flyer kill a mage. 19. Win a stage with a unit under level 5. 20. See each ending.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The game's title, logo and tagline | Our own title in `library/prompts.json` |
| The hero and the eleven other named party members, their portraits and personal stories | Twelve new named fighters, new faces on `h_` actors, new short backstories |
| The republic, the emperor, the coup, the rival general, every plot twist and the final reveal | An invented war story with different names and a different arc (a flooded valley kingdom) |
| The vandal heart item and the temple trials with their named prisms | A "tide stone" item and "six lamps" trials, new look |
| Named unique weapons and spells | Generic gear names (iron, steel, dragon) are allowed as words; unique items get invented names |
| Class names: soldier/swordsman/guardsman, archer/bowman/sniper/hawknight/sky lord, mage/sorcerer/enchanter, healer/bishop/archbishop, monk, hero/champion/paragon | Our names by role: spear-walker line, bow line, flyer line, mage line, cleric line, hero line |
| Specific stage maps and their goals in order, boss positions | New maps; only counts and rules above kept |
| Town maps and shop lists | Our own towns and item lists |
| Music, sound effects, cut-scene text and sprites | Ours; no music reused |
| The class ring picture on the manual and the menu art | New art in `hud.cpp` |

**Not-allowed list for a building agent**: no original names (hero, party, places, items, spells, classes); no original maps or their goal order; no original dialogue; no original music; no sprite redrawn from the originals; no copy of the shop list or item list; no copy of the story.

## 8. Match against what we already have

**Base it would run on**: neither base fits. Both are real time at 60 steps a second; WHAT_WE_HAVE says turn-based and cursor-only play are only in the sandbox screens, and board, strategy and puzzle games score low everywhere. The walking sim has an endless sheet, a fixed-level mode with solid boxes and a goal, and an A* grid over 1 m cells the bot uses. The block sandbox has HUD, health, cursor screens and creatures with traits. A tactics game is a new mode on the fixed-level base with a grid, a camera and a turn manager.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Rotating isometric camera | third person fixed `cam.offset`; no orbit | 25 | A camera on a ring in 90-degree steps; data only |
| M2 Zoom levels and overview map | none | 10 | Camera distance stops and a flat map drawn in 2D |
| M3 Grid cursor and highlights | `hud.cpp` rectangles; sandbox crosshair | 30 | Cell cursor and tinted floor squares |
| M4 Player phase then enemy phase | none; real time only | 5 | Turn manager state |
| M5 Move allowance, split moves | walker with 4 m/s | 10 | Cell budget per unit; path steps |
| M6 Move then act, no move after | none | 5 | Per-unit state flags |
| M7 Blocked cells and heights | fixed level boxes solid; A* grid in `game.cpp _map` | 35 | Cell grid from level boxes |
| M8 Flying movement | dragon flies; wasp_swarm flyer set | 20 | Flag that ignores blocks |
| M9 Basic attack and range lines | melee 3.5 m and bow in sandbox | 25 | Cell ranges as data |
| M10 Counterattack | creatures hit back when hurt (neutral/hostile) | 20 | Counter if in range after a hit |
| M11 Class ring | none | 10 | Multiplier table in data |
| M12 Stats (ATK, DEF, AGL, HP, MP) | creature traits `damage`, `health`; armour points | 35 | Per-unit record in data |
| M13 Direction and height bonus | none | 5 | Facing and height check |
| M14 Area spells with range and field | creature `area` attacks (radius) | 40 | Cell splash from the area attack |
| M15 Healing and buffs | food heals; pets; no buffs | 20 | Heal and timed modifier |
| M16 Status effects (hold, poison) | none | 5 | Status list on unit |
| M17 Ranged without counter | bolts and bow, first person | 35 | Cell range check |
| M18 Promotion at a dojo | repair costs an experience level | 20 | Class record swap at levels 10 and 20 |
| M19 Experience by relative level | `survival.cpp add_xp` level numbers | 30 | Level difference rule |
| M20 Level up stats | xp level only; no stats | 20 | Stat gains table |
| M21 Equipment slots and grades | armour slot (4 grades), tools | 35 | Weapon, armour, head slots as data |
| M22 Items used as an action | eating takes 1.2 s | 25 | Item as a turn action |
| M23 Shops and gold | `village.json` swaps, no money | 25 | Prices and gold counter |
| M24 Unique chest items | loot chest in `village.cpp` | 40 | Chest cells per map |
| M25 Win kinds (all dead, boss, exit, hold N turns, time, escape, escort, spare) | fixed level goal only | 15 | Goal types as data per stage |
| M26 Loss kinds (hero dies, ally dies, object lost, time) | KNOCKED OUT death bundle | 15 | Fail conditions list |
| M27 Death cost and return | death bundle; xp loss | 20 | Gold penalty rule |
| M28 Town mode | village with huts and barter in sandbox | 25 | Walkable town scene with shops |
| M29 Story scenes | text label only; no dialogue boxes | 10 | Portrait and text box |
| M30 Acts, 34 stages, trials, secrets | level chain `next` (unused), no level select | 35 | Chain of records; unlocked list |
| M31 Save between battles | sandbox JSON save | 40 | Save party, gold, items |
| M32 Menus with command list | pause menu, sandbox screens | 45 | Per-unit command menu |
| M33 Retry after loss | none | 40 | Reload stage record |
| M34 Auto-player | walking-sim and sandbox bots | 10 | A turn bot (must prove a stage can be won) |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Foot soldiers | `goblin`, `zombie` hostile walkers; real time | 25 | Grid mover with lowest-HP targeting |
| E2 Heavy armour | `haunted_armour` model; no armour trait | 25 | Slow move, high DEF record |
| E3 Archers | `skeleton_warrior` ranged trait, keeps 6-11 m | 40 | Keep range in cells |
| E4 Flyers | `wasp_swarm`, `dragon_red` flyer set | 35 | Ignore blocks while moving |
| E5 Mages | `fire_sprite`; area data attack | 30 | Splash by cell |
| E6 Healers | none (villager healer is trade only) | 10 | Heal action for allies |
| E7 Brawlers | `yeti` model | 25 | Mixed record |
| E8 Bosses | `_boss` code, no data user; dragon | 35 | Boss record with signature attack |
| E9 Escort NPCs | villagers wander | 15 | Path follower, fail on death |
| E10 Fleeing units | passive flee 2.2x for 4 s | 30 | Flee toward exit cell |
| E11 Siege crawlers | creature attack to structure; none | 10 | Target an object |
| E12 Reinforcement waves | spawner pools | 30 | Spawn on a turn |
| E13 Spare-the-others units | none | 10 | Marked allies and fail check |
| E14 Trial guardians | `wheel_sentry`, `turret`, `treasure_mimic` models | 30 | One-unit stage records |
| E15 Player party of 12 | `h_` actors; pets follow | 20 | Party records, no player AI needed |
| E16 Town people | villager strolls and trades | 45 | Stand and talk |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Grid stage with 2-4 height levels | fixed level of boxes and `.glb` items | 30 | Stage records with grid and heights |
| F2 Deployment zones | `start` point only | 15 | Zone list |
| F3 Forests, water, walls on a map | props `tree_*`, `water_ripple`, `stone_wall_segment` | 70 | Place by hand |
| F4 Fortress and village scenes | `tavern_front`, `house_small`, `gate_tower` | 70 | Compose |
| F5 Temple-of-trials scene | `temple_pyramid`, `altar` | 75 | Compose |
| F6 Six acts with a boss each | none | 25 | Act records |
| F7 Optional trials | none | 20 | Unlock flag |
| F8 Several endings | `win` event | 15 | Ending flags |
| F9 Achievements | `achievements.cpp` | 65 | New list; needs turn counters |
| F10 Pause and settings | pause menu | 75 | Add camera step |
| F11 Sprites on 3D maps | actors in 3D | 45 | Use actors, no sprites |

Counts: 34 mechanics + 16 AI + 11 features = 61 rows. At 80 or more: 0 of 61 (0%). Closest: F5 and F10 at 75.

## 9. To build (everything under 80)

**Code**
1. **Tactics mode on the fixed-level base**: cell grid with heights, turn manager (player phase, enemy phase), per-unit move allowance and action state, cursor and highlights. Lifts M3-M7, M33, F1, F2.
2. **Combat rules in data**: attacks with range lines, counterattack, class ring, stats, direction and height bonus, area splash, heal, buffs, status. Lifts M9-M17, E1-E7.
3. **Camera**: 90-degree steps, zoom stops, overview. Lifts M1, M2.
4. **Stage goals and losses**: win and loss kinds, escort, spare, hold-out, reinforcement, time. Lifts M25-M27, E9-E13.
5. **Party growth and shop**: levels, experience, promotion, gear slots, gold, shop, chests. Lifts M18-M24, M28.
6. **Boss and trial records**: data. Lifts E8, E14, F6-F8.
7. **Story and saves**: portrait text boxes, party save, retry. Lifts M29-M31, M34.
8. **Turn bot**: auto-player that plays and wins a stage so the stage check can run. Lifts M34.

**Model / art**
- A dozen new fighter faces on existing `h_` actors with class gear (spear, bow, wings, staff).
- Six act-warden models; flyer rider; plate husk.
- Floor tile highlight art; portrait frames; class icons.
- picture wanted: one stage sketch in isometric view showing heights and deployment boxes, for the map style.
- picture wanted: the command menu layout beside a selected unit.

## 10. Not verified

- **Looked up**: the English encyclopedia article (classes, rock-paper-scissors ring, turns, hero-dies-you-lose rule, release dates); a fan-made complete guide on GitHub pages (6 acts, 34 story battles, 6 optional trials, 12 party members, promotion levels 10 and 20 at a dojo, class lines, spell range notation, shop price tiers, victory and defeat kinds, experience rule); a review on RPGFan (counterattack when in range, move then act, archers not diagonal, 90-degree camera turns); a retro blog (enemy targeting rule, about five battles per act, gear grades, two promotions); web search summaries of guides. Sites that refused or were not tried: the game's own fandom wiki, GameFAQs, Giant Bomb.
- **Still from memory**: hit chance and critical rules; direction and height bonus; exact map sizes; unit counts per stage; how agility works; the equipment slot count (two or three); the list of spells and their MP costs; save rules; run length; trial unlock point; reinforcement and spared-enemy stage details.
- **Source conflicts**: the encyclopedia article names seven base classes (swordsman, armour, archer, flyer, monk, mage, cleric); the guide names four start classes (soldier, archer, mage, healer) with the rest as promotions. Both are written in section 2; the guide's list was used for growth.
- **Read in our project**: `WHAT_WE_HAVE.md` only.
- **Flag for owner**: the class ring (spear beats bow beats flyer beats sword) is the game's trademark rule; kept as mechanics, renamed in look and name. Whether to keep the hero-dies-you-lose rule as is (it is the same as the original) is the owner's choice.
- **Edition note**: the first game only. The guide may blend later-game class names; none from sequels was knowingly used.
