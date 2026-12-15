# Breakdown: Undertale (2015, the single player game on PC, three routes)

Facts looked up on Wikipedia (release, battle verbs, routes, reset rules) and on the community wiki undertale.wiki (areas,
battle menu, LV/HP/EXP numbers, save and reset rules). Fandom refuses automated reads. What is still from memory is marked.
Edition: the original 2015 game; the Switch, PS4 and Xbox ports (2016-2021) and the later sequel are not covered.

## 1. Core idea

A small top-down adventure about walking through an underground world of monsters, where every fight is a short
turn-based talk-and-dodge scene: you choose FIGHT, ACT, ITEM or MERCY, then your soul (a small heart) must dodge the
monster's attacks in a little box. Because almost every monster can be spared by the right ACT, killing is a choice the
game remembers and comments on: it changes the story, the dialogue and the ending. What cannot be removed: the heart-in-a-box
dodging, spare-by-acting, the world noticing how many you killed, jokes in every encounter, and a short walk (about 6-8
hours, memory).

## 2. Mechanics

**Camera and movement**
- **Top-down overworld**: you walk in four directions, one body, no jump (Wikipedia, memory). The camera is flat, fixed per room.
- **Interaction**: one button talks to or checks a thing; one opens a menu; one cancels (memory).
- **Running**: hold cancel to speed up in some versions (memory).
- **Puzzles**: floor patterns, switches, spikes, ice, sliding blocks (Wikipedia: "numerous puzzles").

**Battle (turn based)**
- **Turn structure**: you pick FIGHT, ACT, ITEM or MERCY; then the monster says a line and attacks while your soul dodges in a bullet board; skipping its dialogue is possible, holding cancel slows your soul in its turn (undertale.wiki, Wikipedia).
- **FIGHT**: a bar slides across a meter; pressing confirm near the middle deals the most damage; letting it cross misses; the weapon changes the speed and number of bars (undertale.wiki).
- **ACT**: choose a monster then one of its actions; "Check" works on almost every monster; many ACTs end a battle without violence; some must be done in order (undertale.wiki).
- **ITEM**: four per page, switch pages left/right; consumables restore HP and are used up; equipping swaps weapon or armour (undertale.wiki). Bag size is 8 (memory).
- **MERCY**: spare removes a monster whose name is yellow (the default spare colour); fleeing is 50% at first, +10% each turn; unavailable in the last boss fight (undertale.wiki).
- **Spare by damage**: attack a monster until it is low and it can be spared (Wikipedia).
- **Soul modes**: red is the default; some boss fights change its colour and its rules (blue = gravity, others) (undertale.wiki says the soul changes colour, names not given; modes themselves memory).
- **Invulnerable frames** after a hit, then a short flash (memory); damage is small; death returns to the last save (undertale.wiki).
- **Boss dialogue-survival**: some bosses are won by surviving until they finish talking (Wikipedia).

**Progression numbers (undertale.wiki)**
- Start: LV 1, HP 20. Max HP = 16 + 4 x LV up to LV 19 (92); LV 20 is 99. Max LV 20 (reached only in the kill-everything route).
- EXP for LV: 2 = 10, 3 = 30, 4 = 70, 5 = 120, 6 = 200, 7 = 300, 8 = 500, 9 = 800, 10 = 1,200; 15 = 7,000; 20 = 99,999.
- **Gold** is awarded after a fight; shops sell items; one currency (memory).
- **LV is "level of violence"** in story terms, not a skill level (memory, wording of the original is its own).

**World rules**
- **Random encounters**: encounters in some areas; in the kill-everything route each area has a set number to clear: at least 20 in the first area, 16 in the second, 18 in the third and 40 in the fourth (undertale.wiki; the page does not total them). The area then becomes empty and quiet.
- **Save points**: one shared save slot; touching a save point or an autosave overwrites it; HP is refilled there (memory). Death loads the last save (undertale.wiki).
- **Reset**: Reset in the menu erases LV and EXP but keeps your name; some characters notice. After the best route, a true reset erases most data. After the kill-everything route a world reset costs your soul, a permanent flag (undertale.wiki).
- **Route flags**: neutral, true pacifist and genocide (Wikipedia): decided by kills (none, some, all) and by actions.
- **Memory across runs**: boss dialogue changes by earlier runs (Wikipedia).
- **Hard mode** (after finishing, memory): enemies hit harder.

**Saving and UI**
- **Dialogue boxes**: typed text at the bottom, one letter at a time, a small sound per voice (memory).
- **Menu**: item, stat, cell phone (memory).
- **Endings**: three routes (Wikipedia) with variations (memory: about 12-16 distinct ones).

## 3. Themes and features

- **Setting**: an underground world where monsters live sealed away from people; areas: five main (undertale.wiki: ruins, snow town, waterfall cavern, a hot industrial zone with a power core, the capital) and a hidden lab.
- **Tone**: funny, warm and strange, with sudden sad and creepy turns; characters talk a lot and the game comments on you.
- **Moral hook**: you are given a choice not to kill; the game punishes and praises either.
- **Music**: a memorable chiptune-like theme per area and character (Wikipedia: Toby Fox). Left out.
- **Fourth-wall jokes**: save and reset used in story; the game remembers.
- **Modes**: three routes, a hard mode, a post-ending reset.

## 4. Level layout and count

- **Count**: 5 main areas (undertale.wiki) plus a hidden lab and a bonus ending corridor; about 100-130 screens (memory).
- **Order**: strictly one after another: the start area -> a snowy town -> a wet cave -> a hot factory -> the capital; the true pacifist route adds a lab revisit and a final area.
- **Gates**: each area ends with a boss or a puzzle; the way back is open; shops and inns in towns (memory).
- **Per area**: 3-7 puzzle rooms, 1 town or rest (not the first), 1-3 save points, 4-6 monster kinds, 1 boss or bigger fight (memory).
- **Pacing**: short; the first area teaches ACT and spare; each area adds one new fight twist (a slower dodge, a chase, a cooking minigame, a quiz).
- **Run length**: about 6-8 hours for a full first run (memory).
- **Layout style**: a corridor of rooms, each a small screen; no maze; fast to retrace.
- **Our scale**: 4 areas, 15-20 rooms each, one town, 6 boss fights, 3-4 hours.

picture wanted: a hand-drawn comparison of the bullet board: a small box with a heart and falling shapes, our own shapes.

## 5. Everything with AI

Battle behaviour has two parts: the **attack pattern** (a set of shapes crossing the board) and the **spare condition**
(ACT sequence or low HP). Health/damage class: light = 1-2 FIGHT hits, medium = 3-6, boss = a long bar. All
replacements are new creatures (the owner said never copy). Patterns grouped, since the original has about 50 monster kinds (memory).

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small first-area monsters with an easy spare (a frog-like, a fly-like, a ghost-like, a slime-like) | Weak attacks: 1-2 shapes per turn, one dodge lane; ACT calms them in 1-2 tries; low HP; spare when its text says it is shy or tired. | **Pip frog** [`snow_slider`]: round little bird that hops; spared by waving. |
| E2 | Chatty monsters with a joke ACT | Pattern changes after you choose a certain ACT (compliment, threaten, flirt); 3 ACTs needed. | **Chatterkin** [`goblin`]: small hunched goblin, talks. |
| E3 | Cursed monsters that can't be hurt except with a trick | Always misses on FIGHT until a condition is met. | **Pale drift** [`ghost`] (reuse). |
| E4 | Vegetable and plant monsters with a "buddy" mechanic | Bring healing items with the monster; spare by eating together. | **Bulb nibbler** [`mushroom_walker`]. |
| E5 | Dog guards that detect motion | Only hit you if you move (or stay still); the rule is the pattern; ACT is petting or throwing a stick. | **Hush hound** [`wolf`]: a calm wolf; hits only when you move. |
| E6 | Armoured pair (two guards that complement) | Two bodies fight as one pattern; spared by a joint ACT. | **Pair of shieldbacks** [`giant_beetle` x2]. |
| E7 | Monster with a puzzle ACT (a cooking, a dance, a quiz) | A mini-game ACT; the correct sequence ends the fight. | **Quiz crab** [`crab`]. |
| E8 | Large first-boss parent (fire and talk) | Pattern of fire shapes; refuses to fight; dies if you keep attacking; spare after surviving a set time. | **Hearth owl** (new model: big warm-grey owl-matron). |
| E9 | Skeleton rival brothers (a "boss" that jokes) | Pattern of bones and a blue-soul gravity trick; spared by ACT; sparing is easy, killing is unsatisfying. | **Rattle twins** [`skeleton_warrior`, two]. |
| E10 | Armoured fish-captain pursuit | A chase through a corridor, then a boss fight with arrows from four sides; the soul becomes green and holds a shield. | **Reed spearer** (new model: heron with a halberd). |
| E11 | Spider pastry boss | Rows of strings the soul hops on (purple soul mode); bribed by buying. | **Silk baker** [`spider_queen`]. |
| E12 | Robot host with a quiz and a body change | A quiz that shifts to a dance fight and then a performance; ratings. | **Showbot** [`robot_guard`]. |
| E13 | Royal guards (pair that take off helmets) | Fight pair; ACT options reveal they are nervous. | **Gate watchers** [`haunted_armour` x2]. |
| E14 | Flirty or timid flyer monsters | Move in patterns across the board; ACT calms them. | **Moth dancer** [`wasp_swarm`]. |
| E15 | Elite magician monsters | Spell cards that change the board edge. | **Card caster** [`imp`]. |
| E16 | Shadow-puppet last guard | A walk-and-talk judge; fights with light waves. | **Light judge** [`gargoyle`]. |
| E17 | Final king (tragic) | A trident-like pattern; heart changes to blue/orange; spare impossible in the last fight; refuses to fight. | **Hearth king** [`yeti`]. |
| E18 | Secret boss (a mighty skeleton who waits at the end of the kill route) | Dodges nearly every hit, one attack = lethal; the fight is only one pattern; you die often. | **Last guard** (new model: pale lantern puppet). |
| E19 | Friendly shopkeepers and townsfolk (bear, cat, rabbit-folk, a dog-couple) | Fixed; sell, talk, give; no combat. | **Shopkeepers** [`h_farmer`, `h_builder`, `h_healer`]. |
| E20 | Wandering ghost friend | A single optional friend; can be spared by a joke. | **Teakettle ghost** [`ghost`, retinted]. |
| E21 | Flower guide who turns on you | Appears at the start, then becomes the last boss on neutral; a chat-style battle with hidden rules. | **Weedcap** [`carnivorous_plant`]. |
| E22 | Memory-based boss on the pacifist route | The fight changes your soul and menu (FIGHT and ACT), then you refuse. | **Hearth child** (new model: small ember sprite). |

## 6. Goals and achievements

- **Goal**: leave the underground world by crossing five areas and reaching the final choice.
- **Win**: end the story (any of three routes). **Lose**: HP 0 -> reload; no permadeath.
- **Meta**: a perfect route needs spare everything and a reload (Wikipedia: reload save to reach the True Pacifist).

Achievement kinds (our words):
1. Finish the first battle.
2. Spare a monster by ACT.
3. Spare a boss.
4. Win a fight without taking a hit.
5. Finish an area without a fight.
6. Reach LV 5 (a non-violent joke).
7. Spare every monster in an area.
8. Kill every monster in an area.
9. Solve each of three puzzle kinds.
10. Reach each ending.
11. Visit every shop.
12. Pass the quiz boss with full marks.
13. Reset and play again.
14. Load a save after dying.
15. Make friends with every optional ghost.
16. Find a secret room.
17. Beat the hardest pattern.
18. Finish with a kill count of zero.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, logo, the author's name | An original title, our font |
| The underground world, areas and place names, the capital, the barrier | Four original areas named from our biomes |
| Every character: the flower, the goat parent, the skeleton brothers, the fish captain, the spider baker, the robot host, the king, the child, the dog guards, the ghost friend and all others | Original characters (section 5) |
| The soul as a red heart, soul colours as story code | A small coloured bead or ember shape |
| Monster names and looks; the temmie-style cat-dog creature | Section 5 replacements |
| The mercy-yellow name rule (in the specific colour) | Our own: a pale-green glow on a spare-ready name |
| The story: the human fall, the barrier, the six souls, the true lab | An original story in four areas |
| All dialogue, jokes, character voices (typed blips), the fourth-wall script | Our own lines |
| Every song and sound | Our sounds (`assets/sounds`) |
| Specific item and weapon names (a stick, a bandage, a toy knife, a glove) | Our own names |
| Ending text and the three-route structure with the same twist | Our own structure and ending lines |
| Specific puzzles in order (a floor of switches, the spike maze, the ice puzzles, the XO tile puzzle) | New puzzles of the same kinds (switches, ice, spike path) |
| Easter-egg rooms, the dummy, the dog that sleeps | Our own |

**Not-allowed list for a building agent:** no original character, no original dialogue line, no original puzzle,
no original song, no heart-and-box UI copy that looks the same (use our bead and our box), no kill-count-judges-you joke text
identical to the original; report each to the owner with its replacement and where it lives.

## 8. Match against what we already have

**Read first:** the walking sim is closest (single body, top camera possible by `cam.offset` straight above, fixed levels,
no enemies). There is **no turn-based battle, no menu combat, no bullet board, no dialogue boxes** (WHAT_WE_HAVE section 6:
"turn-based or cursor-only: none outside the sandbox screens"). Creatures in the walking sim wander only. Every battle
row is a new build; the sandbox's mouse screens are the only cursor UI.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down overworld camera | `cam.offset` straight above; no record uses it | 55 | A record with a high camera and WASD |
| M2 Four-direction walking | walking sim mover, WASD world-relative | 70 | Lock to 4 directions and no jump |
| M3 Interact button (talk, check) | pickups, lever (`game.cpp`) | 40 | Context prompt at 1.5 m |
| M4 Dialogue boxes, typed text | none | 5 | New 2D text box with blip sound |
| M5 Overworld puzzles (switches, ice, spikes) | `pressure_plate`, `spike_trap`, `lever` models; no logic | 25 | Plate and lever events |
| M6 Random encounters | sandbox spawn pool (not turn based) | 20 | Step counter -> battle scene |
| M7 Battle menu FIGHT/ACT/ITEM/MERCY | sandbox screens are cursor-driven but no battle | 10 | New screen |
| M8 FIGHT timing bar | none | 0 | 2D bar mini-game |
| M9 ACT lists and spare conditions | none | 0 | Data table per monster |
| M10 Bullet board, soul dodge | none | 0 | 2D arena on the HUD layer, bullet patterns as data |
| M11 Soul modes (gravity, shield) | none | 0 | Per-fight rule sets |
| M12 Invulnerable flash after a hit | `hurt()` single dead gate | 20 | Timer |
| M13 HP, LV, EXP numbers | `survival.cpp` hp 20, level formula | 55 | Change tables to the numbers above |
| M14 Items in four per page | sandbox bag | 35 | Menu page |
| M15 Gold and shops | trades (no money) | 30 | Currency + prices |
| M16 Save points, reload on death | bed and death bundle, `sandbox_world.cpp save` | 40 | Save pad object |
| M17 Reset rules and permanent flags | NEW GAME deletes the block world | 30 | Keep a flag file |
| M18 Route flags by kill count | stats kills per kind exist | 45 | Read kills -> route |
| M19 Memory across runs (boss lines change) | `achievements.json` keeps who earned | 15 | A flag read by dialogue |
| M20 Hard mode | none | 10 | A multiplier |
| M21 Per-area kill minimums | stats per kind | 35 | Counter per area |
| M22 Endings by route | none (`win` event only) | 15 | Text screens |
| M23 Music per area | `music`, `ambience` per record | 70 | Add tracks |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Easy first monsters | `passive` wander + `flee` | 25 | Turn-based body in a battle |
| E2 Chatty ACT monsters | none | 5 | Data |
| E3 Un-hittable until a trick | `dragon` `air_damage` | 25 | Condition on FIGHT |
| E4 Buddy plant | none | 5 | |
| E5 Motion-sensing dog | `neutral` rules | 30 | Hits only when you move (needs a speed read) |
| E6 Armoured pair | `group` | 25 | |
| E7 Puzzle ACT | none | 0 | |
| E8 Parent boss | `boss` slam, volley | 25 | Pattern as bullets; refuse-to-kill rule |
| E9 Skeleton brothers | `skeleton_warrior`, `ranged` | 25 | Pattern + gravity mode |
| E10 Pursuit then spear boss | `hostile` chase | 30 | Chase scene; shield mode |
| E11 Silk baker (purple rows) | `spider_queen` model, `boss` | 25 | Row mode |
| E12 Quiz showbot | none | 5 | Quiz screen |
| E13 Gate watchers | `haunted_armour` model, `hostile` pair | 25 | |
| E14 Flyer patterns | flyer animation set | 25 | |
| E15 Card caster | `ranged` | 20 | |
| E16 Light judge | `boss` | 20 | |
| E17 Final king | `boss` | 25 | |
| E18 One-hit-lethal hidden boss | boomer's `lethal` attack | 30 | |
| E19 Shopkeepers | villager trades | 60 | Fixed, sell for gold |
| E20 Ghost friend | `neutral` | 40 | |
| E21 Flower guide turn | `neutral` + boss | 20 | |
| E22 Menu-eating final fight | none | 0 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Five-area linear chain | `next` level chain, fixed levels | 65 | A chain of records |
| F2 Room-by-room screens | fixed levels | 50 | Small levels |
| F3 Per-area monster pool | realms spawn by name | 40 | |
| F4 Town with shops | village.json | 45 | |
| F5 Cave, ice, hot factory art | `rock_face`, `snow`, `slag` textures; many props | 55 | |
| F6 Funny writing | none | 0 | Our lines |
| F7 Creature models (22 groups) | 40+ finished models | 80 | Most exist |
| F8 Title, menu, loading | exist | 85 | |
| F9 Achievements | `achievements.*` | 80 | Data |
| F10 Streamer reactions | `stream REACTS` | 80 | |
| F11 Auto-player for this game | walking-sim bot, no battle | 10 | Battle bot |
| F12 Pause and options | exists | 80 | |

**Counts:** Mechanics 23 rows, AI 22 rows, Features 12 rows = 57 total. At 80 or more: F7, F8, F9, F10, F12 = 5 of 57 (9%).

## 9. To build (everything under 80)

**Code**
1. **Battle scene** (lifts M6-M12, E1-E22): menu, FIGHT bar, ACT/spare table, bullet-board arena, pattern data.
2. **Dialogue and text boxes** (M4, F6): a typed line box with blips.
3. **Route and memory flags** (M17-M22): kill count per area, route, endings.
4. **Overworld object logic** (M3, M5, M16): interact, plates, levers, save pad.
5. **Currency and shops** (M15, E19, F4): money, prices.
6. **Tuning**: the LV/HP table (M13).
7. **Battle bot** (F11).

**Model / art**
- A few new models: hearth owl, reed spearer, last guard, hearth child (E8, E10, E18, E22).
picture wanted: one bullet-board layout in our own shapes.

## 10. Not verified

- Looked up: Wikipedia (release, battle verbs, routes, save/reset, route description), undertale.wiki (areas, battle page, LV/HP/EXP table, kill minimums, save/reset, spare colour rule, flee chance).
- From memory: monster groupings, boss list and roster size (about 50 kinds), bag size 8, soul mode names, endings count, hard mode, run length, rooms per area, shops, gold, invulnerable frame length, typed-text details, "Fandom-only" facts.
- Our code not opened; WHAT_WE_HAVE trusted.
- The owner should decide whether a "route that remembers" story gimmick stays; here it is flagged as the original's trademark and kept only as mechanics.
- The 94-encounter sum is an inference from the wiki page, not a figure it states.
