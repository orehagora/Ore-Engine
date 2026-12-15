# Breakdown: Sid Meier's Pirates! (1987 original, single player)

Facts looked up on Wikipedia (eras, nations, ranks, retirement) and the C64 Wiki (duels, land battle, treasure, crew, difficulty), plus web-search summaries. Our side comes from `library/titles/WHAT_WE_HAVE.md`.
Anything marked "(memory)" was not confirmed. The 1993 remake and the 2004 remake were not used.

## 1. Core idea
An open-ended career as a sea-going captain in a colonial island sea. You pick a nation and a start year, then sail between ports, fight ships, duel with swords, raid or visit towns, dig for buried treasure, and grow rich, titled and famous until age forces you to retire; your final standing is judged on wealth, land, rank and more. The game is a string of small arcade scenes (sea, duel, land fight) inside a free-roaming map and a trade-and-politics layer. Take away the free roaming, the wind-driven ship fights or the retire-and-rate ending and it is no longer this game.

## 2. Mechanics
**Camera and view**
- **Overview sea map**: ship marker on a large top-down sea map; towns as icons.
- **Ship battle view**: top-down close view of two ships under wind (memory for the exact view).
- **Town view**: still pictures with menus (governor, tavern, merchant, shipyard (memory)).
- **Duel view**: side-on pair of fencers.
- **Land battle view**: small top-down terrain with unit squares.
**Movement**
- **Sailing**: ship moves with the wind; wind direction decides speed and which way a ship can turn; bigger ships are slower and clumsier (looked up).
- **Sail limit**: an invisible barrier stops you leaving the map (looked up).
**Combat**
- **Ship battles**: aim and fire broadsides, close to board; the right ship matters; a frigate chasing a faster small ship needs the wind in its favour (looked up).
- **Boarding to duel**: boarding leads to a sword duel with the enemy captain (memory).
- **Sword duel**: pick rapier (longest, fastest, weakest hit), longsword, or cutlass (slowest, hardest hit); attack and parry in three heights (high, middle, low); a fighter wins by breaking the enemy's morale (looked up).
- **Land battle**: lead your crew to an enemy fort with few losses; the crew can split; forests and towns hide you from patrols (looked up).
- **Forts**: hostile forts fire on ships that approach (looked up).
**Resources and economy**
- **Crew**: hire sailors in towns; mutiny when supplies are low, too many men, too little fighting or too little plunder (looked up).
- **Plunder share**: the loot is split with the crew (memory: number of shares).
- **Treasure**: map fragments come from tavern sailors, captured nobles, or governors' daughters; the maps are vague; digging with a search action takes several days (looked up).
- **Trade**: buy and sell goods in port; town wealth and population change over time (looked up).
**Politics and progress**
- **Nations**: four to join: Spain, the Dutch Republic, England, France; relations shift at random; wars reward attacks on the enemy (looked up).
- **Ranks**: hold rank with several nations or turn pirate at any time (looked up); rank ladder runs from cadet to admiral and then noble titles from baron to duke (looked up).
- **Start year**: 1560, 1600, 1620, 1640, 1660 or 1680 (looked up); earlier starts have Spain dominate, later starts have more colonies and busier seas (looked up).
- **Difficulty**: four levels, can be raised during play; they change crew loyalty and battle toughness (looked up).
- **Special skill**: one main talent chosen at the start, fixed all game (looked up).
- **Ageing**: fights get harder as you grow older; failing health forces retirement (looked up).
- **Dancing with a governor's daughter**: a social mini-game (memory).
- **Copy-protection**: a wrong treasure-fleet arrival time leaves the game on a much higher difficulty (looked up on Wikipedia).
**Score and UI**
- **Retirement report**: wealth, titles, family, crew money, defeats; later life from beggar to king's advisor (looked up); the top rank asks for about 200 pirate points (looked up on the C64 Wiki).
**Saving**
- Save the career to disk (memory).

## 3. Themes and features
- Age-of-sail Caribbean-style sea, island ports, forts, tropical colour; adventurous, light tone.
- Many playstyles: trader, naval officer, raider, treasure hunter.
- Politics between four powers that you can exploit.
- Short arcade scenes with different skills (sailing, fencing, tactics).
- Sound: lively sea shanty-style tunes, cannon, sword clash (memory).

## 4. Level layout and count
- One large sea map covering a mainland coast, a gulf and an island chain, bounded by an invisible barrier (looked up). Bermuda is on the PC version (looked up).
- Town count about 30 (memory); each belongs to one nation and shifts hands in war.
- Six start years (looked up); four nations (looked up); four difficulty levels (looked up).
- Progression: no gates; rank and fortune are the track. A career can last decades of game time (memory).
- Run length: about 1-3 hours per career (memory).
- Rule: ports sit on coasts; forts guard some; land fights begin near the coast.

## 5. Everything with AI
Health: ships have hull and crew counts, duellists have a morale bar (memory for numbers).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| 1 | Merchant ships (many sizes) | Sail a trade route, poor fighters, flee or surrender when caught; carry cargo and gold | **Cargo barges** [`boat_small`] with a different sail shape and colour |
| 2 | Naval warships (war ships of the four nations) | Hunt targets of an enemy nation at war with theirs; fire broadsides; better fighters | **Harbour wardens** [`boat_small`] with [`cannon`] plus a new hull |
| 3 | Pirate and privateer ships | Hunt weak merchant ships; fight anyone | **Reefwolf vessels** (new model: black sails, spiked prow) |
| 4 | Treasure fleet (large convoy) | A group of heavy ships that sails a route on a schedule; strong guards | **Gold barge convoy** (new model: wide barges in a column) |
| 5 | Port forts and cannons | Fixed, fire on ships in range; weaker against land attack | **Stone batteries** [`cannon`] on a tower [`watchtower`] |
| 6 | Enemy duellists (ship captains, town guards, bounty duellists) | Pick a weapon, attack and parry at three heights, break morale to win; skill rises with rank (memory) | **Duel bots** [`h_swordsman`] retinted |
| 7 | Land troops and fort garrison | Defend, patrol; fort troops fire; forests hide you | **Garrison** [`h_soldier`] |
| 8 | Town governors and their daughters | Give offers, orders, treasure map hints; the daughter dances and gives a map or a marriage (memory) | **Magistrate** [`s_gent`], **Daughter** [`s_kimono`] retinted |
| 9 | Tavern sailors | Hand out rumours and map fragments for gold | **Barkeep** [`s_chef`] |
| 10 | Merchants and shipyard | Trade goods and refit ships | **Trader** [`s_farmer`] |
| 11 | Your own crew | Fight with you; mutiny when conditions are bad (memory: when crew size dips or loyalty drops) | **Crew** [`s_worker`] and [`s_skater`] presets |
| 12 | Nations (the four powers) | Relations shift at random; wars start and end; attack the enemy for rewards | Four invented realms with new names |
| 13 | Patrols on the land (soldiers) | Spot you unless you are in forest or town | **Patrol** [`h_civilian`] retinted |
| 14 | Pirate hunter / rival named captain (a recurring foe) | Hunts the player after a theft or an insult (memory) | New rival captain `s_hero` retinted |

## 6. Goals and achievements
Goal: build a career and retire as rich and titled as possible; the end report rates you. Lose: forced retirement through age, or a crew mutiny and a sunk ship; no fixed win screen.
1. Sink a first merchant. 2. Win a first duel. 3. Take a town. 4. Hold a rank from each nation. 5. Rise to captain, then admiral. 6. Become a pirate and a naval officer in one career. 7. Dig up a first treasure. 8. Assemble a map from three fragments. 9. Win a land battle with no losses. 10. Finish a duel without being hit. 11. Capture a treasure convoy. 12. Marry a governor's daughter. 13. Pay a crew a big bonus. 14. Win with the weaker weapon. 15. Reach 100 pirate points. 16. Survive a mutiny. 17. Start in the early era and retire rich. 18. Retire as a king's advisor.

## 7. What must be renamed or redesigned
| The original's own | Our replacement (where it lives) |
|---|---|
| "Pirates!", "Sid Meier", MicroProse, "Dutch Republic" as a game faction, the four nations as written | Our own title; four invented realms (section 5 row 12) |
| The actual map of the region, every town name, fort position and treasure location | Newly drawn sea; counts only recorded here |
| The rank ladder names as written (cadet to duke) | Our own ranks of similar count |
| The ship type names and stats table | Our own ships with similar roles |
| Weapon names (rapier, longsword, cutlass) and the three-height duel layout | Generic words can stay; designs must be ours |
| Title music, sea shanty tunes and screen art | New music and art |
| The copy-protection treasure fleet question | Not used |
| Retirement titles (beggar to king's advisor) | Our own list |

Not allowed for a builder: the original map, town names, ship names, ranks, tunes, art, the nations as drawn.

## 8. Match against what we already have
Base: walking sim for movement; no sea, boats, wind or ship combat. Duels, land fights and diplomacy would run on neither base.

**Mechanics**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down sea map | `cam.offset` above, endless chunks | 30 | Top camera over a water sheet |
| M2 Wind-driven sailing | None (no boats, no water) | 0 | New |
| M3 Ship battle | Bolts and area attacks, sandbox | 15 | New ship control and cannons |
| M4 Boarding | None | 0 | New |
| M5 Sword duel with attack and parry heights | Melee swing, one kind | 15 | New duel mode |
| M6 Land battle with squads | None | 0 | New |
| M7 Crew count and mutiny | None | 0 | New |
| M8 Plunder, gold, trade | Items; no gold | 20 | New gold economy |
| M9 Treasure maps and digging | Notables in world | 20 | Map clue and dig spot |
| M10 Nations and shifting relations | None | 0 | New |
| M11 Rank ladder | Achievements | 15 | New rank state |
| M12 Start-year eras | Records | 25 | Data per era |
| M13 Difficulty levels | `tune.json` | 50 | Data |
| M14 Special skill at start | None | 0 | New |
| M15 Ageing and retirement | None (no clock in the walking sim) | 10 | New clock |
| M16 Social dance game | None | 0 | New |
| M17 Retirement report | `LEVEL CLEAR` text | 25 | End screen |
| M18 Save career | Sandbox save | 55 | Move to the walking base |
| M19 Town menus (governor, tavern) | Trade list | 30 | Menu UI |

**AI things**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Merchant ships | `boat_small` prop only | 10 | New sailing AI |
| A2 Warships | `boat_small`, `cannon` props | 10 | New |
| A3 Pirates | None | 5 | New |
| A4 Treasure convoy | None | 0 | New |
| A5 Forts | Turret/ranged creature | 35 | Fixed cannon data |
| A6 Duellists | Melee creatures | 20 | New duel AI |
| A7 Land troops | Hostile creatures | 25 | Patrol routes |
| A8 Governors | Villagers (no talk) | 15 | New dialogue |
| A9 Tavern sailors | Trade list | 25 | Rumour data |
| A10 Merchants and shipyard | Trade list | 30 | Stock list |
| A11 Own crew | Pets | 20 | Group AI |
| A12 Nations | None | 0 | New |
| A13 Patrols | Wander AI | 30 | Add sight |
| A14 Rival captain | None | 5 | New |

**Features and layout**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Big sea map with islands | Endless ground chunks | 25 | New water world |
| F2 About 30 ports | Village only | 20 | Many towns |
| F3 Forts on coasts | Props | 40 | Placement rules |
| F4 Era and nation choice at start | Menu with NEW GAME only | 10 | New menu |
| F5 Free roaming, no gates | Endless world | 60 | Reuse |
| F6 Achievements | Data lists | 70 | New list |
| F7 Retro look and sound | PS1, `cannon`, `swing`, `explosion` | 75 | Data |

Counts: 19 + 14 + 7 = 40 rows. At 80 or more: 0 of 40 (0%).

## 9. To build (everything under 80)
**Code**
1. Water world, boats and wind sailing (lifts M1, M2, F1, A1-A4).
2. Ship battle and boarding (M3, M4).
3. Sword duel mode (M5, A6).
4. Gold, trade, crew and mutiny (M7, M8, A9-A11).
5. Nations, ranks, eras, diplomacy (M10-M12, A12, F4).
6. Ports with town menus and forts (M19, A5, A8, F2, F3).
7. Land battle squads (M6, A7, A13).
8. Clock, ageing, retirement report (M15, M17).
9. Treasure maps and digging, skill choice, dance (M9, M14, M16).
**Model / art**
- Reefwolf vessel, gold barge convoy, new hull shapes (new).
- Dock, quay and ship-yard pieces (new; `fishing_dock` exists).
- picture wanted: a sea map sketch with port icons, and a duel screen for layout.

## 10. Not verified
- Looked up: Wikipedia (eras, nations, ranks, retirement, copy-protection), C64 Wiki (duels, land battle, treasure maps, crew, difficulty, skill, final report), web-search summaries (difficulty levels, remake mix-ups).
- From memory: ship types and stats, town count, hull and crew values, dance rules, plunder shares, music, run length, rival captain, fort strength.
- Our side from WHAT_WE_HAVE only; no code read.
- The "five difficulty levels" and Apprentice level belong to the 2004 remake and were not used.
