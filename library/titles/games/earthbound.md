# Breakdown: EarthBound (1994 SNES; single player turn-based RPG)

Facts came from the Wikipedia article on the game (gameplay part) and web-search result summaries (fan wiki and review snippets). Fandom and GameFAQs were not read. Numbers marked "(memory)" could not be confirmed. Our side comes from `library/titles/WHAT_WE_HAVE.md` only. Edition: the 1994 SNES release; later re-releases are not covered.

## 1. Core idea

Four young friends walk a modern-day-like world seen from a slanted overhead view and meet enemies that are visible on the map, no random encounters. Touching an enemy starts a turn-based fight; who touches whom first decides who gets the first strike, and enemies much weaker than you are beaten automatically. In a fight, damage rolls the health counter down like an odometer, so you can heal or win before it reaches zero. Cannot be removed: visible, avoidable enemies, the rolling health meter, psychic skills that cost PP, a funny modern setting with odd enemies, and a money-by-phone-and-ATM economy.

## 2. Mechanics

### View and movement
- **Slanted overhead view**: oblique projection, seamless world with no overworld map (Wikipedia).
- **Walk**: pad movement; the party follows in a line (web results; memory for line).
- **Talk and check**: talk to people, check objects and chests (memory).
- **Vehicles**: a few later vehicles and travel by teleport skill (memory).

### Combat
- **Visible enemies**: no random encounters; groups are seen on the map and their make-up is rolled (Wikipedia).
- **First strike**: touching an enemy from behind (green swirl) gives the party the first move; an enemy catching you from behind (red swirl) gives it the first move, but you get a short window to dodge (Wikipedia).
- **Auto-win**: weaker enemies are beaten automatically on contact and weak monsters run away instead of chasing (Wikipedia). The level gap rule (memory).
- **Turn-based menu fights**: commands attack, psychic skills, goods, defend, spy, mirror, run (Wikipedia lists attack, spy, mirror, run; others memory). Turn order depends on speed plus randomness (Wikipedia).
- **Rolling health meter**: damage ticks the counter down over a short time; a deadly hit sometimes leaves a hero at 1 health; enemies fall at once (Wikipedia).
- **Psychic skills (PSI)**: cost PP; offence, healing (single target at low tiers, whole party at the top tier), defence, status (Wikipedia, web results). Multi-hit by level (web results).
- **Party of four**: four heroes, each with their own special skill set (Wikipedia names four).
- **Level and experience**: stats rise pseudo-randomly each level (Wikipedia); level cap 99 (web result, fan wiki).
- **Stats**: offence, defence, speed, guts, luck, vitality, IQ (memory).
- **Status ailments**: cold, poison, mushroom, sleep, feeling strange, crying, homesick (memory).
- **Party wipe**: continue from the last save at a cost of half the leader's money; the others stay knocked out (Wikipedia).

### Equipment and economy
- **Gear**: weapon, body, head and one other slot per hero (memory).
- **Shops and hospitals**: shops for weapons, armour, goods; hospitals heal for a fee (Wikipedia).
- **Money by account**: winnings go to a bank account; withdrawn at ATMs (Wikipedia).
- **Phone and father**: a father figure on the phone handles saving (Wikipedia) and the account.
- **Items**: found after fights, in presents and shops; hero inventories are limited (memory).

### Story structure
- **Eight melodies** collected at eight sanctuary places (Wikipedia: eight sanctuaries hold melodies).
- **Final fight**: not won by weapon strength (web result: won through prayer); the final enemy is shown as an indescribable force.
- **Anti-piracy checks**: the original game raised enemy counts and reset saves in a pirated copy (Wikipedia). Not to be copied.

### Saving and UI
- **Save**: by phone call or at save points (Wikipedia: handled by the father).
- **Text window UI**: nested menu windows, text with a typewriter reveal (memory).
- **Music**: many short tracks, per area and per enemy battle (memory).

## 3. Themes and features

- A modern small-town to big-city setting, with a strange invasion; deserts, a swamp, a snow town, a tropical resort, a dark cave (memory for the flavours).
- Tone: warm, silly and strange, with a very serious final.
- Modes: single path; no New Game Plus (memory).
- Four heroes with a boy, a girl, a boy with machines and a prince (names omitted; four count from Wikipedia).
- Humour in enemy kinds: harmless everyday things that fight (memory).

## 4. Level layout and count

- Layout style: a seamless world of towns, caves, fields and buildings with doors; no overworld screen (Wikipedia).
- Counts: eight sanctuaries (Wikipedia); about 10 towns and 10 dungeons (memory).
- Pacing: a calm hometown start; heroes join one by one; each sanctuary asks for a long trek.
- Order and gates: mostly linear with blocks removed by story items and events (memory).
- Run length: about 20-30 hours (memory).

## 5. Everything with AI

Enemies are visible on the map, notice you within short range, and walk toward you; weak ones flee. In a fight each side picks a command each turn; the enemy mostly picks at random among its set (memory). Roster is about 230 enemy kinds (memory), so grouped by pattern.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small everyday-object creatures | Visible, walk at you, one basic attack per turn; low health; flee when you are much stronger (Wikipedia for flee/auto-win). | **Small bands** [`rat`, `imp`, `goblin`, `bat`] |
| E2 | Animals (dogs, snakes, crows, bees) | Fast turns, bite or sting; some inflict poison (memory). | **Beasts** [`wolf`, `snake`, `boar`, `spider`] |
| E3 | Pests and insects | Weak swarms; bite with status (memory). | **Crawlers** [`giant_beetle`, `scorpion`, `wasp_swarm`] |
| E4 | Humans of the town (gangs, cultists, tourists) | Use a weapon, sometimes a status move or a call for help (memory). | **Roughs** [`s_punk`, `s_biker`, `s_pirate`, `s_gent`] |
| E5 | Ghosts and spirits | Hit-and-fade, status moves; weak to light (memory). | **Ghostly** [`ghost`, `wraith`, `ghost_pirate`] |
| E6 | Machines and robots | Strong defence, shock attacks, self-repair (memory). | **Machines** [`robot_guard`, `security_drone`, `mech_walker`, `turret`] |
| E7 | Plants and mushrooms | Slow; spores cause the mushroom and sleep effects (memory). | **Spore things** [`mushroom_walker`, `spore_puff`, `carnivorous_plant`] |
| E8 | Undead (zombies, skeletons) | Slow, heavy contact hit (memory). | **Undead** [`zombie`, `skeleton_warrior`, `wrapped_shambler`] |
| E9 | Aliens and psychics | Use psychic skills against the party (memory). | **Casters** [`fire_sprite`, `ice_elemental`, `floating_eye`] |
| E10 | Heavy field bruisers | One big hit per turn, high health (memory). | **Brutes** [`armoured_ogre`, `orc_brute`, `stone_golem`] |
| E11 | Sea and swamp things | Bite and soak; some call allies (memory). | **Marsh things** [`sewer_gator`, `crab`, `snapping_clam`, `sand_worm`] |
| E12 | Mid-bosses (one body, set of patterns, sometimes a gimmick weak spot) | Fixed scripted fights; many have a trick that makes them easy (memory). | **Bosses** [`spider_queen`, `wyrm`, `knight_enemy`, `gargoyle`, `yeti`] |
| E13 | Sanctuary guardians (eight) | One per place, theme fights, rewards a melody (Wikipedia: eight sanctuaries; fights memory). | **Guardians** [`stone_golem`, `ice_elemental`, `haunted_armour`, `hover_mine`] |
| E14 | The final enemy | Not a normal fight: attacks escalate and the win is by a non-weapon action (web result); form count (memory). | **Hollow star** (new model: layered glowing spiked sphere), win by a prayer-style action |
| E15 | Items stolen and mimic things | Look like objects until touched (memory). | **Mimics** [`treasure_mimic`] |
| E16 | Party members | You pick their commands; no AI (Wikipedia). | Not AI. |
| E17 | Shopkeepers, hospital staff, townsfolk | Stand or walk short loops, talk, sell, heal for a fee (Wikipedia: shops, hospitals). | **Folk** [`h_farmer`, `h_builder`, `h_healer`, `s_granny`, `s_chef`] |
| E18 | The caller on the phone (father) | Gives saves and the bank account (Wikipedia). | **Sage** [`s_wizard`], speaks through a prop phone (new model: wall phone) |

Count: 18 AI things.

## 6. Goals and achievements

Goal: gather the eight melodies and defeat the final force. Lose: all four heroes down returns you to the last save with half the money (Wikipedia).

Achievement kinds:
1. Win a first fight.
2. Get a first strike from behind.
3. Beat a weak enemy without a fight.
4. Win a fight at 1 health.
5. Heal with a psychic skill; use the party-wide heal.
6. Learn all psychic skills of one hero.
7. Recruit a second, third and fourth hero.
8. Use an ATM and the bank account.
9. Buy gear at a shop.
10. Defeat a first boss.
11. Collect a first melody; collect all eight.
12. Spy on an enemy; mirror an enemy.
13. Cure each ailment kind.
14. Reach a high level.
15. Win a fight before the rolling counter reaches zero.
16. Save by phone.
17. Finish the story.
18. Visit every town.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, all character names, enemy names, place names | New names (record) |
| The setting, towns, dungeons and maps | Our own set as style and counts (record `items`) |
| The story, dialogue, jokes, the final enemy and its scene | New short story and a different threat |
| The eight melodies and their places | Our own eight-goal structure |
| PSI names, item lists, shop lists, enemy lists | Our own lists of the same kinds |
| The swirl contact screens | Our own contact flash |
| The anti-piracy trick | Not used |
| Music and sound | New music |

Not-allowed list for a building agent:
- heroes, enemies, bosses, places, jokes and music by name or design;
- the story and the final scene;
- exact item and skill lists;
- any town or dungeon layout.

## 8. Match against what we already have

Base: neither base. The walking sim has the overhead camera, fixed levels and wandering creatures; the sandbox has creatures but is first person and real time. Turn-based fights, party, PP and menu play have no equivalent (WHAT_WE_HAVE 0, 2, 6; turn-based play: none).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Slanted overhead view | `cam.offset` above and behind | 55 | Offset data |
| M2 Walk | `game.cpp _move` | 65 | Speed data |
| M3 Visible enemies | sandbox creatures wander | 30 | Move to walking sim |
| M4 First strike by contact side | none | 5 | Angle test on touch |
| M5 Auto-win and flee | none | 0 | Level compare |
| M6 Turn-based menu fight | none | 0 | Battle mode |
| M7 Rolling health meter | none | 0 | Counter animation |
| M8 Psychic skills with PP | none | 0 | Skill system |
| M9 Party of four | one body | 5 | Party data |
| M10 Level, stat growth | experience level number | 30 | Stats |
| M11 Status ailments | none | 0 | New |
| M12 Gear slots | one armour slot | 20 | Four slots |
| M13 Shops, hospitals | barter list | 25 | Gold shop |
| M14 ATM and bank account | none | 0 | Account menu |
| M15 Phone saving | save/sleep | 30 | Phone save |
| M16 Party wipe cost | death bundle, wake at bed | 35 | Half money rule |
| M17 Spy, mirror commands | none | 0 | Battle commands |
| M18 Eight goal places | achievements | 20 | Flags |
| M19 Dialogue text boxes | none | 5 | Text box |
| M20 Pause | pause menu | 85 | As is |
| M21 Music | two loops | 25 | New music |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Small bands | `rat`, `imp` models | 30 | Models done; battle AI new |
| E2 Beasts | `wolf`, `snake` | 30 | Same |
| E3 Crawlers | `giant_beetle`, `scorpion` | 30 | Same |
| E4 Roughs | `s_punk`, `s_biker` bodies | 30 | Same |
| E5 Ghostly | `ghost`, `wraith` | 30 | Same |
| E6 Machines | `robot_guard`, `turret` | 30 | Same |
| E7 Spore things | `mushroom_walker`, `spore_puff` | 30 | Same |
| E8 Undead | `zombie`, `skeleton_warrior` | 30 | Same |
| E9 Casters | `fire_sprite`, `ice_elemental` | 30 | Same |
| E10 Brutes | `armoured_ogre`, `orc_brute` | 30 | Same |
| E11 Marsh things | `sewer_gator`, `crab` | 30 | Same |
| E12 Bosses | `spider_queen`, `wyrm` | 25 | Scripts new |
| E13 Guardians | `stone_golem`, `ice_elemental` | 25 | Scripts new |
| E14 Final enemy | new model | 5 | Forms and prayer rule |
| E15 Mimics | `treasure_mimic` | 35 | Ambush trigger |
| E17 Folk | `h_farmer`, `h_healer` villagers | 40 | Walk loops exist |
| E18 Phone sage | `s_wizard` | 20 | Scene |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Seamless world | endless chunks | 40 | Fixed map |
| F2 Towns with doors and buildings | level pieces | 55 | Reuse pieces |
| F3 Dungeons | level pieces | 50 | Reuse |
| F4 Eight sanctuaries | fixed levels and `next` | 30 | Eight records |
| F5 Four heroes | none | 5 | Party data |
| F6 Achievements | `achievements.cpp` | 80 | Data list |
| F7 TV picture fit | 276 x 191 | 70 | Fits |
| F8 Sound | hit, magic_cast, chest | 70 | Reuse |
| F9 Auto-player | none for turns | 5 | New bot |

Counts: mechanics 21 + AI 17 + features 9 = 47 rows. At 80 or more: 2 of 47 (4%): M20, F6.

## 9. To build (everything under 80)

### Code
1. Turn-based menu battle started by touching a visible enemy, with first-strike by contact side, auto-win and flee: lifts M3-M7, M17, E1-E14.
2. PP skills, status ailments, stats and levels: M8, M10, M11.
3. Party of four with menus, gear, shops, hospitals, ATM account, phone save: M9, M12-M16, E17, E18.
4. Dialogue text boxes and eight-goal flag structure: M18, M19, F4.
5. Bot for the battle menu: F9.

### Model / art
- Final enemy (new: layered glowing spiked sphere); wall phone prop.
- Four party bodies from `h_*`/`s_*`; town and dungeon sets from existing pieces.
- picture wanted: the battle screen with the rolling counter at 276 x 191.
- New music per area.

## 10. Not verified

- Looked up: Wikipedia (oblique view, no random encounters, visible enemies, first-strike swirls, auto-win and fleeing, command list, speed order, rolling health, four heroes, levelling, shops, hospitals, bank and ATM, saving by the father, party wipe rule, eight sanctuaries, anti-piracy); web-search summaries (level cap 99, PSI heal tiers, final fight by prayer).
- Still from memory: stats list, ailments, gear slots, level-gap rule for auto-win, enemy roster size and behaviours, town and dungeon counts, run length, boss scripts, inventory limits.
- Flag for the owner: the rolling health meter and the visible-enemy first-strike swirl are the game's trademark; kept the mechanics, new look and name.
- Scores from WHAT_WE_HAVE only; no code opened.
