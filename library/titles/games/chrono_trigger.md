# Breakdown: Chrono Trigger (1995 SNES; single player turn-based RPG with time travel)

Facts came from the Wikipedia article on the game (gameplay part and header); the later parts of the page were not read.
Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A party walks across a 2D world and its dungeons, fights visible enemies on the same map in a turn-based battle with timers, learns skills that can be combined with other party members, and travels between seven eras through time gates and a time machine. What you do in the past changes later times. A very large story and 12 endings (13 in later versions) depend on when you finish the final fight. Cannot be removed: the timer-based battle on the field map, visible enemies, combined skills, time travel with consequences, and the many endings.

## 2. Mechanics

### View and movement
- **Overhead 2D view**: an overworld map plus scaled-down field maps for forests, towns and dungeons (Wikipedia).
- **Walk**: move around with the pad; talk to people, find chests, solve small puzzles (Wikipedia).
- **Vehicle**: a flying time machine reaches any era directly (Wikipedia, it can reach any era without the hub).

### Combat
- **Visible enemies**: no random encounters; many enemies are seen on the map or ambush; touch starts a fight (Wikipedia).
- **Battle on the map**: no separate battle screen (Wikipedia).
- **Timer-based turns**: each character acts when a personal timer, set by their Speed, runs out (Wikipedia). Active or wait setting (memory).
- **Enemy positions**: enemies often move during a fight, so area skills reward positioning (Wikipedia).
- **Skills (Techs)**: magic and special moves cost MP and often hit an area; each character has 8 (Wikipedia).
- **Double and triple Techs**: compatible Techs of two or three party members merge into a bigger one; the game offers it when MP allows (Wikipedia).
- **Party in battle**: three at once (memory).
- **Items in battle**: consumables usable in or out of battle (Wikipedia).
- **Stats**: HP, MP, Speed, power, magic, defence, evade, hit (memory).
- **Level and experience**: level cap 99 (memory), experience and tech points after battle (memory).
- **Party wipe**: returns to the last save, except in some story fights (Wikipedia).

### Equipment and economy
- **Gear**: weapon, armour, helmet and accessory slots (Wikipedia).
- **Shops, chests and finds**: items come from shops, field maps and chests (Wikipedia).
- **Gold**: earned from fights (memory).

### Time and story
- **Seven eras** reached by time gates and the flying machine (Wikipedia).
- **Cause and effect**: actions in the past change events in the future (Wikipedia).
- **Hub place**: a place outside time that links the gates (memory).
- **Twelve endings** (thirteen in DS, iOS, Android and Steam versions) depending on when and how the final battle is reached (Wikipedia).
- **New Game Plus**: after finishing, keep levels, Techs and gear but not money; some key items must be found again (Wikipedia).
- **Arena and extra areas**: the DS version adds an arena for fighting monsters and two new areas and an ending (Wikipedia).

### Saving and UI
- **Save**: at save points and on the map (memory).
- **UI**: battle menu on the field, party and gear menus, dialogue boxes (memory).
- **Music**: three-disc soundtrack, tracks about two minutes before looping (Wikipedia).

## 3. Themes and features

- Seven eras: a prehistoric age, a medieval kingdom age, a present-day age, a ruined future, a far-future age, a floating-island age and the hub outside time (memory for the flavours; era count from Wikipedia).
- Six playable characters plus one optional (Wikipedia).
- Tone: bright adventure with serious turns; a world-ending threat.
- Modes: single path; New Game Plus; a DS arena (Wikipedia).
- Optional side quests and optional bosses (memory).

## 4. Level layout and count

- Layout style: an overworld per era (for most), connected by gates and a vehicle; towns, forests, caves, castles and ruins as field maps (Wikipedia describes overworld and field maps).
- Counts: 7 eras; roughly 10 dungeons and 10 towns (memory).
- Pacing: a long opening in one era, then time travel opens the rest; the party grows to 6 characters.
- Order and gates: linear early on, then free to choose the order of several story branches (memory); gates and the vehicle are gated by story items.
- Run length: about 20-25 hours (memory).

## 5. Everything with AI

Enemies are visible on the field, wander or ambush, and contact starts a fight. In battle each acts on a timer. Roster is large (more than 100 enemy kinds, memory), so grouped by behaviour pattern. Numbers per enemy not found (memory); health scales with the era's level.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small field creatures (frogs, imps, rats, etc.) | Visible on the field; touch starts a fight; one basic attack per timer; low health (memory). | **Small bands** [`rat`, `imp`, `goblin`, `bat`]. |
| E2 | Slow heavy field enemies | Slow timer, big single hit (memory). | **Heavy brutes** [`orc_brute`, `armoured_ogre`]. |
| E3 | Flying enemies | Float, can hit anyone; weak to area skills (memory). | **Floaters** [`floating_eye`, `jellyfish`, `hover_mine`]. |
| E4 | Beasts and insects | Fast timers, bite or poison (memory). | **Beasts** [`wolf`, `giant_beetle`, `spider`, `scorpion`]. |
| E5 | Undead and ghosts | Weak to fire or light; some drain MP (memory). | **Ghostly** [`ghost`, `wraith`, `ghost_pirate`, `skeleton_warrior`]. |
| E6 | Machines and robots | Strong to some elements, weak to lightning (memory). | **Machines** [`robot_guard`, `security_drone`, `turret`, `wheel_sentry`, `mech_walker`]. |
| E7 | Elementals and sprites | Elemental attacks and counters (memory). | **Elementals** [`fire_sprite`, `ice_elemental`, `spore_puff`]. |
| E8 | Ambush enemies | Appear when you step on a trigger, surround the party (Wikipedia: ambush). | **Ambushers** [`treasure_mimic`, `carnivorous_plant`, `sand_worm`]. |
| E9 | Mid-bosses with parts | Several body parts each acting separately; weak spots (memory). | **Part-bosses** [`spider_queen`, `stone_golem`, `mech_walker`]. |
| E10 | Dragon-like bosses | Big breath, tail swipes, phase changes (memory). | **Wyrms** [`wyrm`, `dragon_red`]. |
| E11 | Story bosses with counters | Hit-back rules (counterattack when struck in a state), one-time fights (memory). | **Counter-guards** [`knight_enemy`, `haunted_armour`, `gargoyle`]. |
| E12 | The final world-ending boss | Multi-form fight (forms count not found, memory); the ending depends on how and when it is reached (Wikipedia). | **Hollow star** (new model: spiked glowing sphere in layers) with forms shown as layers. |
| E13 | Optional hidden bosses | Hard single fights outside the story (memory). | **Hermits** [`yeti`, `shadow_hound`]. |
| E14 | Party members (AI-controlled in battle?) | You choose actions on each timer; no AI (memory). | Not AI. |
| E15 | Town people and shopkeepers | Walk small loops, talk, sell items (memory). | **Folk** [`h_farmer`, `h_builder`, `h_healer`, `s_granny`]; shopkeeper stands behind a counter. |
| E16 | Gate guardians and time-travel guides | Appear in story scenes (memory). | **Gate keeper** [`s_wizard`]. |

Count: 16 AI things.

## 6. Goals and achievements

Goal: follow the story to stop the world-ending threat, collecting party members and travelling through time; finishing gives one of twelve endings. Lose: a party wipe returns you to the last save.

Achievement kinds:
1. Win a first battle.
2. Learn a first Tech.
3. Perform a first double Tech.
4. Perform a first triple Tech.
5. Open a first chest.
6. Reach a second era.
7. Reach all seven eras.
8. Recruit a fourth, a sixth party member.
9. Recruit the optional character.
10. Defeat a first boss.
11. Defeat every optional boss.
12. Change an event in the past.
13. See the first ending.
14. See all twelve endings.
15. Start New Game Plus.
16. Reach a high level.
17. Win a battle without damage.
18. Fill all gear slots.
19. Finish all side quests.
20. Ride the time machine.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, all character names, enemy names | New names (record) |
| The seven eras and their kingdoms, towns, dungeons and maps | Our own seven periods as style (record `items`) |
| The story, plot twists, dialogue, the world-ending villain | New short story and a different threat |
| The specific Tech names and effects, and each combo | Our own skill list and combo rules |
| Equipment, item and enemy lists, drops | Our own lists of the same kinds |
| The twelve endings as scenes | Our own set of endings |
| Music, sound, art style | New music; PS1 models |
| The time machine, gates as designed | Our own gate and vehicle |

Not-allowed list for a building agent:
- characters, enemies, bosses, eras, towns, maps and music by name or design;
- the story and its twists;
- tech names and combos, item lists;
- the ending list;
- cutscenes.

## 8. Match against what we already have

Base: neither base. The block sandbox has creature AI and stats but is first person; the walking sim has a 3rd-person camera but no combat. A turn-based battle on the map, a party, skills and menus have no equivalent (WHAT_WE_HAVE 0, 2, 6; turn-based play: none).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Overhead map | third person `cam.offset` above | 40 | Offset straight above |
| M2 Walk | `game.cpp _move` | 65 | Speed data |
| M3 Field enemies visible | sandbox creatures wander | 25 | Move to walking sim |
| M4 Contact starts fight | none | 10 | Trigger |
| M5 Fight on the map | none | 0 | Battle mode |
| M6 Timer-based turns | none (real-time only) | 0 | Timer bars |
| M7 Party of three | one body | 5 | Party model |
| M8 Techs with MP | none (no MP) | 0 | New skill system |
| M9 Double and triple Techs | none | 0 | Combo rules |
| M10 Items in battle | food, no menu in battle | 15 | Battle menu |
| M11 Stats, levels, experience | experience levels exist in sandbox | 30 | Stats on level |
| M12 Gear slots | one armour slot | 20 | Four slots |
| M13 Shops, gold | barter list in village | 25 | Gold shop |
| M14 Chests and finds | chest | 45 | Reuse |
| M15 Time gates | `next` chain | 20 | Gate trigger |
| M16 Time machine | no vehicles | 0 | Teleport menu |
| M17 Cause and effect across eras | none | 0 | Flags in save |
| M18 12 endings | achievements only | 15 | Ending data |
| M19 New Game Plus | NEW GAME deletes | 5 | Keep stats |
| M20 Save points and wipe return | save, wake at bed | 30 | Save spots |
| M21 Dialogue boxes | none | 5 | New text box |
| M22 Pause | pause menu | 80 | As is |
| M23 Music | two loops | 25 | New music |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Small bands | `rat`, `imp`, `goblin`, `bat` models | 30 | Models done; battle AI new |
| E2 Heavy brutes | `orc_brute`, `armoured_ogre` | 30 | Same |
| E3 Floaters | `floating_eye`, `jellyfish` | 30 | Same |
| E4 Beasts | `wolf`, `giant_beetle` | 30 | Same |
| E5 Ghostly | `ghost`, `wraith` | 30 | Same |
| E6 Machines | `robot_guard`, `turret` | 30 | Same |
| E7 Elementals | `fire_sprite`, `ice_elemental` | 30 | Same |
| E8 Ambushers | `treasure_mimic` | 30 | Ambush trigger |
| E9 Part-bosses | `spider_queen`, `stone_golem` | 25 | Parts new |
| E10 Wyrms | `wyrm`, `dragon_red` | 30 | Phases new |
| E11 Counter-guards | `knight_enemy`, `haunted_armour` | 25 | Counter rules |
| E12 Final boss | new model | 5 | Forms |
| E13 Hermits | `yeti`, `shadow_hound` | 30 | Same |
| E15 Folk | `h_farmer`, `h_healer` villagers | 40 | Walk loops exist |
| E16 Gate keeper | `s_wizard` | 25 | Scene |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Seven eras | fixed levels and `next` | 30 | Seven records |
| F2 Overworld | endless chunks | 30 | Fixed map |
| F3 Towns, dungeons | level pieces | 60 | Reuse pieces |
| F4 Six party members | none | 5 | Party data |
| F5 Side quests | none | 5 | Flags |
| F6 TV picture fit | 276 x 191 | 70 | Fits |
| F7 Sound | hit, swing, magic_cast, chest | 70 | Reuse |
| F8 Auto-player | none for turns | 5 | New bot |
| F9 Arena | none | 5 | Battle list |

Counts: mechanics 23 + AI 15 + features 9 = 47 rows. At 80 or more: 1 of 47 (2%): M22.

## 9. To build (everything under 80)

### Code
1. Turn-based timer battle on the map with party, skills, MP and menus: lifts M4-M10, E1-E13.
2. Skill combos (double and triple): M9.
3. Stats, levels, gear, gold, shops: M11-M13.
4. Time gates and the flying machine; eras as records; flags for cause and effect: M15-M17, F1, F2.
5. Dialogue boxes and cutscene slides; endings; New Game Plus; save points: M18-M21, F5.
6. Bot for the battle menu: F8.

### Model / art
- Final boss model (new: spiked glowing sphere in layers).
- Era sets from existing pieces; character set of six party bodies from `h_*` and `s_*`.
- picture wanted: battle screen on the field at 276 x 191 with timer bars.
- New music for each era.

## 10. Not verified

- Looked up: Wikipedia only (timer battle, field battles, 8 Techs each, double and triple Techs, no random encounters, 7 eras, 6 + 1 characters, 12 or 13 endings, New Game Plus rule, DS arena, 3-disc soundtrack).
- Still from memory: party size in battle, stats, level cap, enemy numbers and roster size, boss forms, side quest count, dungeon and town counts, run length, save rules, shop behaviour.
- Flag for the owner: time travel with consequence is the game's trademark; kept the mechanic, new setting and look.
- Scores from WHAT_WE_HAVE only; no code opened.
