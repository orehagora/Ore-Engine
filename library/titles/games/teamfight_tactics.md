# Breakdown: Teamfight Tactics (2019, standard solo, Prismatic Tour patch 19.1)

Sources

- [Riot Games overview](https://teamfighttactics.leagueoflegends.com/en-us/news/game-updates/what-is-teamfight-tactics/) for the game identity, drafting, economy, and rotating sets.
- [Riot Games beginner walkthrough](https://www.youtube.com/watch?v=SP20lQatN2c) for the shop, positioning, automatic fights, shared drafts, and match flow. The footage is from an earlier set.
- [Riot Games Prismatic Tour overview](https://teamfighttactics.leagueoflegends.com/en-us/news/media/tft-set-19-prismatic-tour-overview/) and [patch 19.1](https://teamfighttactics.leagueoflegends.com/en-us/news/game-updates/teamfight-tactics-patch-19-1/) for the December 2026 snapshot.
- [League of Legends Wiki rules](https://wiki.leagueoflegends.com/en-us/Teamfight_Tactics_%28game%29?mobileaction=toggle_view_mobile) and [LUM.GG beginner guide](https://lum.gg/tft/guides/beginner-guide) for board and economy details.

## 1. Core idea

Teamfight Tactics (TFT) is Riot Games' multiplayer auto battler. Eight players draft from a shared champion pool and reposition their teams between rounds. Champions fight automatically. Defeated boards cost their owner health, and the last surviving player takes first place. Ranked solo also rewards finishing in the top four.

## 2. Mechanics

| ID | Mechanic | Rules in the reference mode |
|---|---|---|
| M01 | Lobby | Eight individual seats start with 100 player health each. Player health is separate from unit health. |
| M02 | Round sequence | Each stage advances through numbered rounds. Preparation phases precede automated fights. Opening encounters can alter the match's rules. |
| M03 | Hex placement | Drag units onto free hexes on a four-row, seven-column home half. The opposing half joins it for combat. |
| M04 | Bench | Nine reserves can wait off-board. Only fielded units contribute to combat and normal trait counts. |
| M05 | Team capacity | Level normally determines field capacity. Specific items, traits, or augments can change the cap. |
| M06 | Recruit | The shop offers five slots. Pay the displayed gold price to recruit. Availability depends on level, pool stock, and any unlock condition. |
| M07 | Reroll | Pay 2 gold to refresh the shop during preparation. |
| M08 | Shop lock | Lock the current offers to retain them through the next automatic refresh. |
| M09 | Shared pool | Players draw champion copies from finite shared stock. Selling returns copies to the pool and frees space on the bench or board. |
| M10 | Income | Round payouts supply base gold. Plan recruitment, upgrades, and levelling against future payouts. |
| M11 | Interest | Earn 1 gold per 10 saved gold, normally capped at 5 interest at 50 saved. |
| M12 | Streaks | Consecutive wins or losses can increase income. Breaking the streak resets that bonus. |
| M13 | Level and odds | XP accrues during the match and can be bought in lots of 4 for 4 gold. Level changes available roster slots and the odds of seeing each cost tier. The patch 19.1 level 7 to 8 step costs 60 XP. |
| M14 | Star upgrades | Three identical one-star copies merge automatically into two stars. Three identical two-star copies merge into three stars. |
| M15 | Trait thresholds | Field different champions with a shared trait to meet its breakpoints. Some grant team bonuses and others give special rules to members or create extra effects. |
| M16 | Components | Equip components before the fight. Two compatible basic components on one unit combine into a finished item. |
| M17 | Equipment slots | Units normally carry up to three items. Equipment can alter statistics, attack effects, survival, or trait membership. |
| M18 | Scouting | Inspect another seat's board to see formation, equipped items, and competition for shared unit copies. |
| M19 | Commit and pair | When preparation ends, the game locks the board for combat and sets the opponent for that round. Neutral rounds supply a different opponent and reward path. |
| M20 | Automatic targeting | Units choose and approach valid targets. Line placement, reach, and crowding affect whom they can hit. |
| M21 | Automatic attacks and casts | Units attack and build mana. When their ability is ready, they cast using a target or area appropriate to the effect. |
| M22 | Combat resolution | A team defeated before the timer expires loses the fight. Surviving units and stage affect the loser’s player damage. |
| M23 | Neutral encounters | Stage 1 fights introduce the board and award loot. Later neutral rounds provide additional chances to collect gold, components, or other rewards. |
| M24 | Shared draft | At carousel rounds, tacticians select from a rotating display of units holding items. Lower-health seats ordinarily get earlier access. |
| M25 | Augments | On designated rounds, players choose one of the offered match-long modifiers. Options may change economy, combat, or trait paths. |
| M26 | Set unlocks | In Prismatic Tour, 32 of 94 units require in-match conditions. A new unlock appears in the next shop, then follows shared availability and patch-specific odds. |
| M27 | Prismatic quests | A qualifying augment can open a trait-specific quest. Finishing that quest awards its prismatic trait breakpoint. |
| M28 | Placement and elimination | At 0 player health a seat is eliminated. Elimination order determines placement, with the last seat alive placing first. |
| M29 | Match results | Show placement and final team, equipment, and traits. Ranked results also affect the account's set rank. Draft resources reset for the next match. |

## 3. Themes and features

- **F01 · Set and theme** — Seasons rotate units, traits, and rules. Prismatic Tour uses a music festival theme with over 20 musical genres. Fielded traits change the music during the match.
- **F02 · Mode selection** — Normal and Ranked share the standard solo setup. Double Up pairs players and applies separate rules. Rotating modes and revivals can also change rules. This entry's numbers and timing refer to standard solo.
- **F03 · Client flow** — Choose a mode, join a lobby, load into the board, prepare and fight, view placement, then return to the lobby. The match view includes shop, reserve bench, traits, standings, phase timer, and access to other boards.
- **F04 · Presentation** — The arena, tactician, and hit effects can have cosmetic variants. Visible silhouettes, team borders, and ability feedback help distinguish roles and outcomes.

## 4. Level layout and count

- Count: 8 arenas, one per seat. They use the same board rules in a standard match.
- A home half provides 28 deployment cells in four staggered rows of seven. The nine-space bench sits outside the fighting area. The opponent's half forms the far side when the fight begins.
- The shared draft is a separate circular selection space. Neutral rounds use the combat board. Scouting changes the view to another seat and then back to the home board.
- Early game covers opening neutral fights and initial recruitment. Midgame adds repeated player rounds, income decisions, shared drafts, and trait changes. Late game uses the same board as the surviving lobby shrinks. Elimination leads to results or spectating.

## 5. Everything with AI

These are behavior families for a large rotating roster. Rival lobbies in standard solo consist of human players. An Ore practice opponent would need a separate agent for drafting and positioning in addition to combat AI.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A01 | Frontline tank | Approach the closest legal target, hold the front, and cast a self-shield under focused damage. | **Guard** (new model: armoured defender) |
| A02 | Bruiser | Close to melee and trade damage using a health or sustain effect. | **Scrapper** (new model: broad melee fighter) |
| A03 | Duelist | Commit to one target and build up repeated attacks while it survives. | **Fencer** (new model: agile melee fighter) |
| A04 | Ranged carry | Choose a reachable target and maintain attack cadence from the backline. | **Marksman** (new model: ranged attacker) |
| A05 | Burst caster | Build mana, select a valid target area, and release a burst with a visible windup. | **Artificer** (new model: caster) |
| A06 | Area damage caster | Cast on a group or defined area, with a clear hit boundary. | **Pulse caster** |
| A07 | Damage-over-time caster | Apply repeated damage ticks until the effect or target expires. | **Spore caster** |
| A08 | Crowd-control specialist | Stun, slow, or otherwise interrupt valid targets for a limited duration. | **Disruptor** |
| A09 | Backline diver | Use an ability to reach a distant target, then fight from the landing position. | **Skirmisher** |
| A10 | Shield support | Find a qualifying ally or group and apply an absorb shield. | **Protector** |
| A11 | Healer | Restore health to qualifying injured units using the ability's target rule. | **Medic** |
| A12 | Aura support | Buff nearby allies while the proximity condition applies. | **Signal bearer** |
| A13 | Debuffer | Apply a timed vulnerability or defence penalty and display its status. | **Saboteur** |
| A14 | Summoner | Create a temporary combat actor and show its relation to the caster. | **Constructor** |
| A15 | Summoned combat unit | Acquire a valid target and attack until destroyed or dismissed. | **Construct** (new model: deployable minion) |
| A16 | Moving area threat | Advance through a defined line or area and affect units encountered en route. | **Charger** |
| A17 | Neutral melee enemy | Advance and swing at valid player units in the opener. Drop rewards after defeat under round rules. | **Training crawler** (new model: neutral creature) |
| A18 | Neutral ranged enemy | Attack a valid target within reach and move when no target is in reach. | **Training spitter** |
| A19 | Late neutral boss | Use a larger health pool and a telegraphed attack pattern. Finish the round and release configured loot on defeat. | **Arena guardian** (new model: neutral boss) |
| A20 | Training dummy | Occupy a field slot when granted by an effect and absorb damage without attacking. | **Target dummy** (new model: stationary practice prop) |
| A21 | Player tactician | Follow player inputs in the arena, collect reward drops, and claim a shared draft pick. AI is NA for a human seat. | **Board guide** (new model: player avatar) |
| O01 | Recruit shop panel | Present finite offers, price and lock controls, and the experience purchase. | Recruitment panel |
| O02 | Deployment board and bench | Indicate occupancy, legal placement, and remaining field capacity. | Hex board |
| O03 | Neutral loot drops | Reveal and release earned rewards when claimed. | Reward capsule |
| O04 | Shared draft display | Rotate choices and remove each claimed choice once. | Draft ring |
| O05 | Standings and results | Show remaining player health, elimination order, and placement. | Standings panel |
| O06 | Item components | Show available items and combine a legal pair when equipped to the same unit. | Equipment pieces |

## 6. Goals and achievements

The original standard match goal is first place. Ranked solo also tracks placement and set rank. Account missions, cosmetic collections, and rotating passes are outside the match.

Ore achievements:
1. Buy a unit from the shop and place it on a free deployment hex before the first neutral fight.
2. Win an opening neutral fight and collect its reward.
3. Buy experience and increase the team capacity by one through levelling.
4. Collect at least 5 interest on one round payout.
5. Merge three matching recruits into one two-star unit.
6. Combine two item components on a deployed unit.
7. Activate a trait breakpoint with distinct deployed units.
8. Claim a unit in a shared draft and field it in a later fight that match.
9. Unlock a recruit through a match condition and buy it from the next shop.
10. Finish a standard match in the top four.
11. Win a standard match in first place.

## 7. What must be renamed or redesigned

- Retain the source title and alias in the catalogue. Use original characters, names, story, trait identities, arenas, client art, interface styling, music, and effects in any Ore prototype.
- Use functional stand-ins for roster patterns and set rules. Design new recruit synergies, item combinations, unlock conditions, and quest objectives.

## 8. Match against what we already have

| IDs | Ore support | Match |
|---|---|---:|
| M01, M02 | Native match rounds and participant HUD are a starting point. Need independent eight-seat boards and an economy phase between fights. | 35 |
| M03, M04, M05, A21, O02 | Cursor picking and board presentation can support selection. Hex deployment, reserves, capacity, and a shared-draft avatar need their own rules. | 35 |
| M06, M10, O01 | Shops and currency counters support basic purchases and displays. The random shop and automatic round payouts need their own state. | 40 |
| M07, M08, M09, M11, M12, M13, M14 | Need shared stock, offer locks, rerolls, interest and streak rules, level-dependent draws, XP spending, and automatic merges. | 0 |
| M15, M16, M17, O06 | Effects and inventory can track modifiers. Need trait counting, component recipes, and unit-owned slots. | 30 |
| M18, M19 | Angled board view can be reused. Need scouting, preparation lock, and pairing. | 25 |
| M20, M21, M22, A01–A16 | Battle effects provide damage, shields, and statuses. Need teams to act autonomously together, occupancy-aware routing, mana casts, and seat damage. | 35 |
| M23, A17–A20, O03 | Enemy, boss, loot, and training target primitives exist. Need neutral phases and round-aware rewards. | 40 |
| M24, M25, M26, M27, O04 | Need contested shared drafts, offered persistent modifiers, conditional recruit pools, and match quest tracking. | 0 |
| M28, M29, F03, O05 | Results and HUD primitives exist. Need multi-seat elimination, placement, and completed-board summaries. | 40 |
| F01, F02, F04 | Audio buses, menus, and models can supply primitives for original presentation. Set rotation, mode rules, and live music layers need authored logic and content. | 25 |

## 9. To build (everything under 80)

1. Make the deployment and bench grid, angled camera, selection, and shop panel. Define the round state machine and independently tracked player health.
2. Implement the shared recruitment pool and deterministic offers, then purchasing, selling, merging, interest, streaks, and XP. Exercise full-bench purchases and expired offers.
3. Integrate the phase lock, opponent pairing, movement and ability resolver, neutral rounds, combat damage, and elimination. Test simultaneous deaths, timeouts, and odd seat counts before expanding content.
4. Add equipment, traits, augments, shared drafts, and original conditional unlocks. Expose legal drops and eligibility before committing an action.
5. Author original roster models and animations by behavior family. Add readable combat feedback, standings, board scouting, results, rematches, and achievement events. Play through an entire lobby to verify the full ruleset.

## 10. Not verified

- Exact hidden pairing memory, simultaneous elimination tie-breakers, pathfinding priority, and the full per-unit spell and loot tables in patch 19.1.
- Live timing of individual stage variants and every alternate mode. The Ore play-time record budgets an original solo achievement route.
- Client visuals and inputs were checked against published sources. A live patch 19.1 match and a playable Ore auto battler were outside this catalogue update.
