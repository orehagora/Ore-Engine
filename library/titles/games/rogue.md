# Breakdown: Rogue (1980, single-player dungeon crawler, version 5.4 numbers)

Facts looked up on Wikipedia (gameplay and history), the NetHack Wiki Rogue page, and the public Rogue 5.4 C source (a GitHub mirror: constants, tables, level and monster code). Our own project facts come from `WHAT_WE_HAVE.md`.

## 1. Core idea

You are one adventurer dropped into a dungeon that is built new for every run. You go down level by level, fight with dice-rolled combat, eat before you starve, and use unknown potions, scrolls, rings and wands whose effects are hidden until you try them. The goal is to reach the bottom, take the amulet, and climb back out. One life only: death ends the run and you start again with a new character. What cannot be removed: a freshly built dungeon every run, one life, hidden item effects, a hunger clock, and monsters that get worse the deeper you go.

## 2. Mechanics

### Camera and view
- **Map view (top down)**: the whole level drawn from above in text characters on an 80 x 24 screen (24 lines, 80 columns). You see only rooms you have lit or walked through; the rest stays blank.
- **Remembered map (fog of war)**: places you have seen stay drawn; monsters out of sight are not shown.
- **Lit and dark rooms (new mechanic)**: some rooms are dark and show only squares next to you (chance not found in the sources read, memory).

### Movement
- **Turn-based step**: one action per turn on a square grid, eight directions (the original uses the vi letters `h j k l`). Time only passes when you act.
- **Run (sprint)**: a held-direction run that stops at doors, items, monsters.
- **Stairs (room graph)**: one down stair per level, placed on a random floor square; its position is hidden until seen. You cannot return to earlier levels until you hold the amulet (Wikipedia).
- **Trapdoors (new mechanic)** drop you one level (one of the trap kinds).

### Combat
- **Melee (melee attack)**: roll to hit against the target's armour class (AC; lower is better), then roll weapon damage dice. Exact to-hit formula (memory).
- **Weapon damage (wielded / thrown) (dice)**: mace 2x4 / 1x3, long sword 3x4 / 1x2, two-handed sword 4x4 / 1x2, dagger 1x6 / 1x4, spear 2x3 / 1x6, dart 1x1 / 1x3, shuriken 1x2 / 2x4, arrow 1x1 / 2x3, bow 1x1 / 1x1. Arrows need the bow wielded.
- **Throwing**: any item can be thrown; darts, daggers, shuriken and spears are made for it.
- **Starting kit**: ring mail (enchant -1), a mace +1/+1, a short bow +1, 25 to 39 arrows, one food ration. Start health 12 and strength 16 (memory).
- **Saving throws (dice)**: need = 14 + type - (monster level / 2) on a d20; used for traps, gaze and spells. A protection ring lowers the need.
- **Armour class**: eight suits; AC values 8 (leather), 7 (ring mail, studded leather), 6 (scale), 5 (chain), 4 (splint, banded), 3 (plate). Enchant scrolls improve it; rust damages it.
- **Monster experience and levels**: killing gives experience points; level thresholds start 10, 20, 40, 80, 160, 320, 640, 1300, 2600, 5200, 13000 and continue to level 21.

### Resources and items
- **Item mix per drop (loot drops)**: potion 26, scroll 36, food 16, weapon 7, armour 7, ring 4, wand/staff 4 (out of 100).
- **Items per level (loot drops)**: up to a cap, each attempt 36% likely to place an item (cap constant not read, memory).
- **Potions (14 kinds) (status effects)**: weights from 2 (raise level) to 13 (gain strength, healing, restore strength); mix of helpful and harmful.
- **Scrolls (18 kinds) (new mechanic)**: identify scrolls make up about 43 of 100 weight (five kinds), enchant armour and weapon 15, others rare.
- **Rings (14 kinds) (equipment)** and **wands and staves (14 kinds)**: worn on two hands; charges for wands.
- **Hidden identity (new mechanic)**: every potion has a colour name, scroll a nonsense title, ring a stone, wand a metal; true name shown after use or an identify scroll.
- **Curses and negative enchants (new mechanic)**: some items are bad; a remove-curse scroll fixes them.
- **Pack (inventory)**: 23 slots.
- **Gold (score)**: piles on floors, carried by some monsters; counts for the score.
- **Treasure rooms (new mechanic)**: 1 level in 20 gets a room with 2 to 10 treasures guarded by monsters (count rnd(spots)+2, at least treasures+2).

### World rules
- **Level layout (procedural runs)**: up to nine rooms in a 3 x 3 grid joined by corridors; sometimes a dead end, fork or bend replaces a room; deeper levels may use a maze in place of a room.
- **Traps (new mechanic)**: 8 kinds (trapdoor, arrow, sleeping gas, bear trap, teleport, poison dart, rust, mystery). Count: with chance level/10 (certain from level 10) there are rnd(level/4)+1 traps, at most 10. Hidden until found.
- **Secret doors (new mechanic)**: hidden doors found by searching, or by a searching ring.
- **Monster depth rule (procedural runs)**: pick a monster index = depth + (random 0 to 9) - 6; below 0 take 0 to 4; above 25 take 21 to 25. Each of the 26 monsters has a place in a depth list (section 5).
- **Deeper than the amulet depth (26) (new mechanic)**: every extra level adds +1 monster level, -1 armour, +10 experience; haste after 29.
- **Wandering monsters (enemy waves)**: spawn over time on a floor square outside the room you are in.

### Survival and time
- **Hunger clock**: a ration gives 1300 turns (stomach capacity 2000); warnings at hungry, weak, faint (exact thresholds 300 / 150 / 50, memory), then starvation. The 150 value matches the "more time" constant in the source.
- **Natural healing (health regen)**: slow regain (a base of one heal period of 30 turns in the constants, memory on rate by level).
- **Status effects**: blind, confused, hallucinating, hasted, levitating, held, asleep, frozen; each lasts a few turns.

### Saving and UI
- **Permadeath**: death erases the run; the save file is deleted when reloaded.
- **Scoreboard (high score)**: score rises with depth reached and gold; carrying the amulet out is worth the most (Wikipedia).
- **Save and quit (save slots)**: one saved game, one slot.
- **Messages (new mechanic)**: a one-line message bar at the top, a status line (depth, gold, health, strength, armour, experience) at the bottom.

## 3. Themes and features

- **Plain stone dungeon**: rooms, corridors, doors, torches; nothing else.
- **Quest**: fetch the amulet from the lowest level, then climb out.
- **Wonder and risk of the unknown**: drinking an unmarked potion is a gamble.
- **Short runs**: one run is a few hours at most; death resets.
- **One-way descent** until the amulet is held.
- **Monster gallery** of 26 creatures, one per letter, from tiny to dragon.
- **Roguelike family**: the game named a whole genre (generated levels, permadeath, hidden items).

## 4. Level layout and count

- **Count**: 26 levels down to the amulet level; levels beyond are possible once you have the amulet and climb (monster scaling above 26).
- **Level size**: a rectangle 80 columns by 24 rows (about 78 x 22 usable).
- **Rooms**: up to 9, one per cell of a 3 x 3 grid; some cells are empty, some show a dead end or a bend instead of a room.
- **Connections**: each room links to a neighbour in the grid by corridors with doors; every level is fully connected, with a down stair somewhere.
- **Special levels**: deeper levels may use a maze room; 1 level in 20 has a treasure room; the amulet lies on the floor of level 26.
- **Traps and items**: traps by the level/10 rule above; items 36% per attempt; gold in rooms.
- **Pacing**: early levels are bats, snakes and rats; mid levels bring nymphs, trolls, wraiths; the last third brings the big three (griffin, jabberwock-class, dragon).
- **Gates**: no key gates; the only gate is the amulet rule (no return trip before it).
- **Run length**: a good run is 26 levels down and 26 up, an hour or two; most die in the first ten.

**Units in play order** (the original's own units; sources in section 10). Every level is the same kind of generated dungeon level; they are grouped by the monsters the depth rule allows (index = depth + 0 to 9 - 6, from the 5.4 source):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Level 1: a dungeon level of up to 9 rooms in a 3 x 3 grid with corridors | 80 x 24 squares | about 2-5 minutes (memory) | Moving, melee, the first five monster kinds (flyer, rat-like, bat, snake, hobgoblin), food, unknown potions and scrolls, the down stair |
| 2 | Levels 2-5: the same layout, traps from now on by chance (level / 10) | 80 x 24 squares each | about 3-6 minutes each (memory) | Freeze touch, strength-draining bites, gold-greedy and gold-stealing monsters |
| 3 | Levels 6-12: dark rooms and the first maze rooms (memory: depth of mazes), certain traps from level 10 | 80 x 24 squares each | about 4-8 minutes each (memory) | Item thieves, armour rust, three-strike monsters, trolls that regrow |
| 4 | Levels 13-20: deeper levels, more traps (up to 10) | 80 x 24 squares each | about 4-8 minutes each (memory) | Level drain, invisible foes, mimics, confusing gazes, max-health drain |
| 5 | Levels 21-26: the deepest levels, the amulet on the floor of level 26 | 80 x 24 squares each | about 4-8 minutes each (memory) | The three deepest monsters and the fire breather; the amulet |
| 6 | The climb back up through levels 25-1 with the amulet | 80 x 24 squares each | about 1-3 minutes each (memory) | Up stairs open; the levels are made again (memory) |

**Unit 1 for our build**: unit 1, dungeon level 1, up to 9 rooms in a 3 x 3 grid on 80 x 24 squares (about 80 x 24 m at 1 m a square, or 9 rooms of 12 x 12 m on our generator), about 2-5 minutes first time (memory).

## 5. Everything with AI

Health class: monster hit points = level dice of 8 (level 1 = 1 to 8, level 8 = 8 to 64). Our unit: one point = one hit point in a block sandbox where the player has 20. "Mean" = starts chasing at about a 2 in 3 chance when it notices you; "greedy" = runs for gold. All AI is melee unless said; replacement models in brackets. Order below is the original depth order (shallow to deep). The original also shows a random 1-in-N asleep rule (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Kestrel (K, level 1) | Flies, mean, bite 1d4, AC 7, exp 1; first monster on level 1; may wander. | **Dart finch** [`bird`]: tiny brown bird that dives at your face. |
| E2 | Emu (E, level 1) | Mean, hit 1d2, AC 7, exp 2; wanders. | **Gutter rat** [`rat`]: low pear-shaped rat with a sniffing nose. |
| E3 | Bat (B, level 1) | Flies erratically, hit 1d2, AC 3, exp 1; wanders. | **Cinder mote** [`fire_sprite`]: a floating little flame spirit that jerks about. |
| E4 | Snake (S, level 1) | Mean, hit 1d3, AC 5, exp 2. | **Shell biter** [`giant_beetle`]: low domed beetle that snaps. |
| E5 | Hobgoblin (H, level 1) | Mean, hit 1d8, AC 5, exp 3. | **Pot imp** [`imp`]: pot-bellied imp with a stubby fist. |
| E6 | Ice monster (I, level 1) | Does not wander; touch freezes you for a few turns, no damage, AC 9, exp 5. | **Numb bell** [`jellyfish`]: drifting bell whose touch holds you still. |
| E7 | Rattlesnake (R, level 2) | Mean, bite 1d6 that can cut strength, AC 3, exp 9. | **Sallow spider** [`spider`]: round pale spider; each bite saps strength unless you save. |
| E8 | Orc (O, level 1) | Greedy: heads for gold in its room first; hit 1d8, AC 6, exp 5, carries gold 15%. | **Tusker** [`boar`]: heavy humped pig that roots for coins. |
| E9 | Zombie (Z, level 2) | Mean, hit 1d8, AC 8, exp 6. | **Wrapped trudger** [`wrapped_shambler`]: gaunt cloth-bound walker. |
| E10 | Leprechaun (L, level 3) | Does not wander; touch steals gold then it vanishes (memory on teleport), hit 1d1, AC 8, exp 10. | **Coin crab** [`crab`]: flat oval crab that snips your coin purse and scuttles off. |
| E11 | Centaur (C, level 4) | Three attacks 1d2 / 1d5 / 1d5, AC 4, exp 17, carries 15%. | **Plate scuttler** [`scorpion`]: low flat armoured creature with three strikes in a row. |
| E12 | Quagga (Q, level 3) | Mean, two attacks 1d5 / 1d5, AC 3, exp 15. | **Stamper** [`goat`]: barrel-bodied goat with a double kick. |
| E13 | Aquator (A, level 5) | Mean, no damage, touch rusts armour (lowers its AC), AC 2, exp 20. | **Verdigris puff** [`spore_puff`]: squat puffball whose spores corrode metal. |
| E14 | Nymph (N, level 3) | Does not wander; steals one carried magic item then teleports (memory on teleport), AC 9, exp 37, carries 100%. | **Pilfer ghost** [`ghost_pirate`]: gaunt spectral sailor with sticky fingers. |
| E15 | Yeti (Y, level 4) | Two attacks 1d6 / 1d6, AC 6, exp 50, carries 30%. | **Spine fist** [`cactus_creature`]: ribbed cactus walker with a two-punch hit. |
| E16 | Venus flytrap (F, level 8) | Does not wander; grabs and holds you, damage grows each turn it holds, AC 3, exp 80. | **Clamjaw** [`snapping_clam`]: giant clam that shuts on you. |
| E17 | Troll (T, level 6) | Mean, regenerates, three attacks 1d8 / 1d8 / 2d6, AC 4, exp 120, carries 50%. | **Moss golem** [`stone_golem`]: rough stone giant that regrows its moss. |
| E18 | Wraith (W, level 5) | Hit 1d6 and drains one experience level, AC 4, exp 55. | **Hollow plate** [`haunted_armour`]: empty armour suit that drains your level. |
| E19 | Phantom (P, level 8) | Invisible unless you can see invisible, hit 4d4, AC 3, exp 120. | **Glassback** [`lamplight`]: smooth eyeless beast you cannot see without a charm. |
| E20 | Xeroc (X, level 7) | Does not wander; looks like a random floor item until you step near, then hits 4d4, AC 7, exp 100, carries 30%. | **Lurk chest** [`treasure_mimic`]: a chest monster shown as a random item. |
| E21 | Black unicorn (U, level 7) | Mean, three attacks 1d9 / 1d9 / 2d9, AC -2, exp 190. | **Duskhound** [`shadow_hound`]: gaunt black hound with three savage bites. |
| E22 | Medusa (M, level 8) | Mean, gaze confuses unless you save, three attacks 3d4 / 3d4 / 2d5, AC 2, exp 200, carries 40%. | **Gaze orb** [`floating_eye`]: floating veined eyeball whose look confuses. |
| E23 | Vampire (V, level 8) | Mean, regenerates, bite 1d10 drains maximum health, AC 1, exp 350, carries 20%. | **Siphon drone** [`security_drone`]: hovering egg robot whose probe cuts your maximum health. |
| E24 | Griffin (G, level 13) | Mean, flies, regenerates, 4d3 / 3d5, AC 2, exp 2000, carries 20%. | **Perchwing** [`gargoyle`]: crouched stone demon that flies in short bursts. |
| E25 | Jabberwock (J, level 15) | 2d12 / 2d4, AC 6, exp 3000, carries 70%. | **Hollow ogre** [`armoured_ogre`]: huge round-bellied giant, slow big swings. |
| E26 | Dragon (D, level 10) | Does not wander; mean, ranged flame, 1d8 / 1d8 / 3d10, AC -1, exp 5000, always carries treasure. | **Furnace walker** [`mech_walker`]: giant war machine that vents a fire cone (flagged in section 10: signature monster). |

Other AI: none; there are no merchants, allies or animals in the original.

## 6. Goals and achievements

- **Goal**: go down to level 26, take the amulet and climb back out alive.
- **Win**: carry the amulet out to the surface. **Lose**: death (any cause) or starvation.

**Unit 1 must-complete** (each one a check can tell is done):
- Reach the down stair of level 1 and take it.
- Kill 3 monsters.
- Pick up gold and one unknown potion or scroll.
- Eat once or carry the food ration to the stair.
- Enter every room of the level (9 at most).
- **Score**: gold plus depth bonus; best runs listed on a scoreboard.

Achievement kinds (our words):
1. Reach level 5 / 10 / 15 / 20 / 26.
2. Pick up the quest item.
3. Climb back out with it.
4. Win without ever wearing armour.
5. Kill ten monsters without being hit.
6. Identify every potion kind in one run.
7. Identify every scroll kind in one run.
8. Survive a trap of each kind.
9. Reach experience level 10.
10. Reach level 5 with the starting gear only.
11. Win a treasure room.
12. Kill a wandering monster that carries gold.
13. Kill one of the three deepest monsters.
14. Go down 5 levels in under 5 minutes.
15. Eat 10 meals in one run.
16. Starve to the weak warning and recover.
17. Finish a run with more than 1000 gold.
18. Throw a thrown weapon through a doorway and kill with it.
19. Kill a mimic before it strikes.
20. Win after one death-free run in a row of three.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title "Rogue" and "roguelike" genre label | Our game name from the prompt; call the genre "one-life dungeon" (record) |
| The amulet of Yendor and its name | **Sunstone** (key item, `items.json`) |
| The 26 monsters and letters | Section 5 names and models; no letter-per-monster display |
| The exact lists of 14 potions, 18 scrolls, 14 rings, 14 wands | Our own sets with different kinds and names (data in `items.json`); generic effect words allowed |
| Colour/title/stone/metal naming scheme | Our own: flask colours, rune words, carved gems, wood types |
| Item names and ASCII glyph set (`@`, `%`, `*`, `!`, `?`) | PS1 models and 2D icons |
| The scoreboard layout and the "Rodney" joke | Our own results screen |
| Music and sounds | `assets/sounds` set (none in original) |

Not-allowed list for a building agent: no letter monsters, no amulet name, no copy of the original 14/18/14/14 item name lists, no reuse of the ASCII glyph art, no use of the original author names in game text.

## 8. Match against what we already have

Base it would run on: **walking sim** with the generated floors and runs base (`"run"`: seeded room floors, stairs, treasure rooms, permadeath, run summary), `"combat"`, `"top_down"`, the map's fog of war, status effects, the pack, loot rarity and the character build (WHAT_WE_HAVE sections 1-7; rescored 30 Nov 2026, changed from the block sandbox, which has no room generator). Rogue is turn-based on a 2D grid; our game is real time at 60 steps a second, so turn-based items score what is needed to reinterpret them. Player hunger lives only in the block sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Map view from above | top-down camera | 80 | Data |
| M2 Turn-based step | grid-step movement (real time) | 30 | Time passes only when you act |
| M3 Remembered map / fog of war | fog of war, minimap | 80 | Data |
| M4 Lit and dark rooms | `torch` light, stealth light zones (walking sim) | 50 | Dark rooms show only near squares |
| M5 Run | stances sprint | 80 | Data |
| M6 Stairs and level chain | run base stairs to floor n + 1 | 80 | `floors` 26 |
| M7 Trapdoor and 8 traps | level pieces spikes and plates, triggers, effects | 50 | Hidden traps and each effect |
| M8 Secret doors and search | flag doors | 10 | Hidden door, search action |
| M9 Melee dice combat | walking-sim combat hit, `critical_hits` | 50 | Dice damage and to-hit |
| M10 Armour class | character gear `taken` stat, loot affixes | 50 | Suits as gear |
| M11 Bow and thrown items | guns kinds, thrown frag | 60 | Bow and thrown daggers as kinds |
| M12 Experience levels | character build levels and stats | 80 | Data |
| M13 Hunger clock | hunger in the block sandbox only | 50 | Move to the walking sim |
| M14 Natural healing | regen status effect (walking sim) | 40 | A slow always-on heal |
| M15 Potions (14) | `healing_items`, status effects | 60 | Our own potion kinds |
| M16 Scrolls (18) | adventure `read`, effects as data | 30 | Read-and-use effects |
| M17 Rings (14) | character gear through the pack | 40 | Two ring slots |
| M18 Wands and staves (14) | guns kinds with an `effect`, `magic` | 50 | Charges |
| M19 Identify by use | none | 0 | Hidden names per run |
| M20 Curses / enchant | loot affixes | 30 | Negative bonuses, remove-curse |
| M21 Pack of 23 slots | pack `slots` | 80 | Data |
| M22 Gold and score | pack money, `score_counter`, high scores | 80 | Data |
| M23 Permadeath | run base (a combat death ends the run) | 80 | Data |
| M24 Amulet quest and climb out | run win on the last stairs, quests | 50 | Climb back out |
| M25 Depth-scaled monsters | run `spawn` kinds by floor | 80 | Depth table as data |
| M26 Item generation table | loot rarity tables | 80 | Data |
| M27 Treasure rooms | run `special` treasure rooms | 80 | Guarded treasures as data |
| M28 Status effects (8) | status effects base | 80 | Our own kinds |
| M29 Saving and score board | run summary, high-score table | 80 | Data |
| M30 Wandering spawns | combat `spawn` ring, waves | 80 | Data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Dart finch (flyer) | nav `fly` movers | 70 | Dive attack |
| E2 Gutter rat | hostile melee `rat` | 85 | creatures.json entry |
| E3 Cinder mote (erratic flyer) | nav `fly` movers | 60 | Random jitter |
| E4 Shell biter | hostile melee `giant_beetle` (has entry) | 85 | Tune |
| E5 Pot imp | hostile melee `imp` | 85 | New entry |
| E6 Numb bell (freeze touch) | bite `effect` stun | 80 | Data |
| E7 Sallow spider (strength drain) | bite `effect` weakness | 80 | Data |
| E8 Tusker (greedy) | hostile melee | 50 | Gold target |
| E9 Wrapped trudger | hostile melee `zombie`-like | 85 | New entry |
| E10 Coin crab (steals gold) | teleport trait, block carrier | 30 | Steal and vanish |
| E11 Plate scuttler (3 attacks) | data `attacks` | 75 | Three timed strikes |
| E12 Stamper (2 attacks) | data `attacks` | 80 | Two timed strikes |
| E13 Verdigris puff (rusts armour) | armour loses uses on hit | 45 | Touch cuts suit uses |
| E14 Pilfer ghost (steals item) | `takes_blocks`, teleport | 30 | Steal inventory item |
| E15 Spine fist | hostile melee | 85 | Two strikes |
| E16 Clamjaw (holds) | `cages` hold, toxin effect rising each turn | 40 | Grab on touch |
| E17 Moss golem (regen) | regen effect on a creature | 80 | Data |
| E18 Hollow plate (level drain) | xp loss at death only | 30 | Drain on hit |
| E19 Glassback (invisible) | none | 15 | Hidden model unless seeing |
| E20 Lurk chest (mimic as item) | `treasure_mimic` model, no behaviour | 35 | Disguise state |
| E21 Duskhound | hostile melee, 3 strikes | 80 | Data attacks |
| E22 Gaze orb (confusing gaze) | `looked_at`, status effects | 50 | A confusion kind |
| E23 Siphon drone (max-health drain) | none | 20 | Max-health drain |
| E24 Perchwing (flyer, regen) | nav `fly` movers, regen effect | 70 | Short bursts |
| E25 Hollow ogre | hostile melee, big stats | 80 | Tune |
| E26 Furnace walker (fire cone) | boss attacks (bolts, area) on any kind | 70 | A cone shape |
| E27 Pathing to hero | creature navigation (A* round walls) | 80 | Data |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 26 levels, one run | run base `floors` | 80 | Data |
| F2 Generated 3 x 3 room levels | run base seeded grid rooms (no corridors) | 70 | Corridors |
| F3 Maze levels | `maze` (extras_c, not wired) | 20 | Wire it as a room kind |
| F4 Corridors and doors | run base door gaps in walls | 50 | Corridors with doors |
| F5 Dungeon look | textures stone, brick, door, cobblestone; `torch_wall`, `stairs_block` | 75 | Retint only |
| F6 Item and gold placing per level | loot tables, `Run::spawner` | 70 | Floor items |
| F7 Trap placing | level pieces through `Run::spawner` | 40 | Hidden traps by rule |
| F8 Monster depth table | run spawn kinds by floor | 80 | Data |
| F9 Treasure room 5% | run `special` rooms | 80 | Data |
| F10 Scoreboard and run length | run summary, high-score table | 80 | Data |
| F11 Dungeon sounds | `ambience dungeon` | 90 | Record picks it |
| F12 One-life HUD (depth, gold, health) | HUD widgets, ui `floor` value, hearts | 80 | Data |
| F13 Unit 1 dungeon level of 9 rooms in a 3 x 3 grid | run base floor 1 (5 rooms by default) | 80 | `rooms` 9 |

Counts: 30 mechanics + 27 AI + 13 features = 70 rows. At 80 or more: 33 of 70 (47%): M1, M3, M5, M6, M12, M21-M23, M25-M30, E2, E4-E7, E9, E12, E15, E17, E21, E25, E27, F1, F8-F13.

## 9. To build (everything under 80)

### Code
1. **Item identity system**: hidden names, scrolls, rings, wands, curses (lifts M15 to M20).
2. **Dungeon extras**: corridors, mazes, secret doors, hidden traps, dark rooms (lifts F2, F3, F4, F7, M4, M7, M8).
3. **Thieves, drains and holds**: steal gold or items, level and max-health drain, rust, grabs, mimics, invisibility (E8, E10, E13, E14, E16, E18-E20, E22, E23).
4. **Dice combat with to-hit vs armour** (M9, M10, M11).
5. **Hunger and slow healing in the walking sim** (M13, M14).
6. **Turn-style step and the climb back out** (M2, M24).
7. **Flyers' dives and the fire cone** (E1, E3, E24, E26).

### Model / art
- New models: none required (every replacement uses a finished model); **Glassback** needs a see-through tint; **Lurk chest** needs a "looks like a floor item" variant.
- picture wanted: a floor plan sketch of a 3 x 3 room dungeon level in our style (for the generator).
- picture wanted: the PS1 look of a torch-lit stone corridor with a door.

## 10. Not verified

- Looked up: Wikipedia (26 monsters, 3 x 3 rooms, permadeath, scoring, Amulet rule), NetHack Wiki (monster table, kind counts), the Rogue 5.4 C source mirror (hunger 1300, stomach 2000, amulet level 26, trap rule, treasure room 1 in 20, monster depth lists, weapon, armour, item weights, xp table).
- Still from memory: start health 12 and strength 16; hunger warning thresholds 300, 150, 50; to-hit formula; leprechaun and nymph teleport after stealing; chance a room is dark; monsters asleep at creation; secret door chance; maximum items per level; healing rate.
- Read in our project: only `WHAT_WE_HAVE.md`.
- Unsure: the 26-level depth is stated by the source constant; Wikipedia reports a test run reaching level 26.
- Owner decision: the dragon's fire breath is signature; mechanics kept, look is a war machine.
- Deepen pass (30 Nov 2026): no new lookup; the unit groups come from the file's own depth rule, trap rule and level count (Rogue 5.4 source). From memory: every minute figure, the depth of the first mazes, whether levels are made again on the climb. Added the unit table, unit 1 line, a Goal line, unit 1 must-complete, row F13; tagged 29 section 2 names (19 mapped, 10 new mechanic). Moved the section 8 base from the block sandbox to the walking sim's generated-runs base and rescored 49 stale rows against WHAT_WE_HAVE (run base, top-down camera, fog of war, status effects, character build, loot, pack, navigation, high scores); M13 hunger fell to 50 because player hunger is only in the block sandbox: 16% -> 47%.
