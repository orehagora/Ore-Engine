# Breakdown: Mario Party (1998 Japan, 1999 elsewhere; first game; one human, three AI players)

Facts came from Wikipedia (dates, boards, turn options, space list, 50 minigames, three CPU levels, Mini-Game Island) and the Super Mario Wiki pages for the game and its minigame list (characters, board unlocks, spaces, coin numbers, bonus stars, island and stadium rules, per-category counts). The second site's page for the CPU levels said nothing, so those come from Wikipedia alone.
Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

Four players move round a themed board by rolling a die block. Where you stop decides what happens: coins gained or lost, an event, a shop of a star, a gamble. After every round of moves everyone plays a short minigame that pays coins. Whoever holds the most stars at the end wins, with bonus stars handed out for odd feats. Cannot be removed: the loop of roll, move, land, minigame; coins buying stars; fixed turn count; a bonus-star award at the end; random swings that let the last player catch up. Take any away and it stops being this game.

## 2. Mechanics

### Board play
- **Roll**: one die block, 1 to 10 spaces (Wikipedia). Players move in turn order set by an opening roll (memory).
- **Turn count**: 20, 35 or 50 turns, called short, standard and full (Wikipedia, Super Mario Wiki).
- **Spaces**: blue gives 3 coins, red takes 3 coins; Wikipedia counts 7 types, Super Mario Wiki 8 (adds a coin-trade space); the full set: blue, red, event ("happening"), chance time, minigame, mushroom, Bowser (a bad-luck roulette), star (Super Mario Wiki).
- **Star**: bought for 20 coins at a star space from a helper; not possible with 99 stars (Super Mario Wiki). The star space moves to a new place after each purchase (memory).
- **Chance time**: three blocks pick two players and an exchange (swap stars or coins, give a star, or move 10-30 coins) (Super Mario Wiki).
- **Mushroom space**: a roulette gives a bonus extra roll or a lost next roll (Super Mario Wiki).
- **Bowser space**: a roulette: lose a large amount of coins, a minigame to dodge the loss, everyone's coins averaged, or a rigged chance time costing 10-30 coins (Super Mario Wiki).
- **Minigame space**: play a one-player minigame; winning pays coins, losing costs 5 (Super Mario Wiki).
- **Last five turns**: coins from blue and red spaces are doubled (Wikipedia, Super Mario Wiki).
- **Helpers on the board**: a star seller; a thief who takes a star for 50 coins (Wikipedia); a kidnap event on one late board (Super Mario Wiki).
- **Board events**: each board has its own fixed events: a paid crossing, a toll, a bridge, a shortcut gate (memory).
- **Route choices**: forks where you pick a branch (memory).
- **Bonus stars**: three, given after the last turn: most coins won in minigames, most coins held at one time, most event spaces landed on; ties by coins, then a roll (Super Mario Wiki).
- **Win**: most stars, then most coins (memory). Lose: simply finish lower.

### Minigames (50 in all; Wikipedia, Super Mario Wiki)
- **Formats**: 24 four-player free-for-all, 10 one-versus-three, 5 two-versus-two, 10 one-player, plus one unlockable one-player game (Super Mario Wiki page). Wikipedia names three formats; the extra one-player group comes from the second site.
- **After every round**: one minigame, the format chosen by the colours the four players stand on (memory: blue, red, green split).
- **Kinds of challenge** (memory; grouped in our words, the original has no battle or item games, which came in the sequel): button mashing; reaction timing; spinning the stick; memory of a sequence; dodging falling things; racing along a track; tug of war; choosing a safe door or box; keeping balance on a shrinking floor; aiming and throwing; stomping; skipping a rope; matching shapes; collecting coins in a limit; hunting for a hidden thing; pushing others off a platform; hot-air or water-cart steering; card flipping.
- **Prize**: coins to winner (memory: 10 for first, with ties sharing).
- **Practice**: minigames can be tried alone from a menu (memory).

### Extra modes
- **Mini-game island**: one player travels an island and beats each minigame with 4 lives, with up to 3 bonus minigames; a final race against a helper (Wikipedia, Super Mario Wiki).
- **Mini-game stadium**: a star-shaped 24-space board; blue and red change nothing; all coins come from minigames each turn; passing the helper pays 10 coins; the most coins wins (Super Mario Wiki).
- **Shop and bank**: a shop sells hints and options for coins earned over all play (e.g. a board for 980 coins) (Super Mario Wiki).

### Saving and UI
- **HUD**: four player panels with stars and coins, a roll block, a map of the board (memory).
- **Character select**: six characters, all play the same (Super Mario Wiki).
- **Save**: stars, coins records, shop items, unlocks on cartridge (memory).
- **Difficulty**: three CPU levels: easy, medium, hard (Wikipedia).

## 3. Themes and features

- Six themed boards open from the start and two later: one by paying 980 coins after playing the rest, one after 100 stars (Super Mario Wiki; Wikipedia says 6 + 2 = 8).
- Six playable characters, all identical in play (Super Mario Wiki).
- Bright toy-box tone: a jungle, a cake, a tropical island, a canyon, a factory, a castle, a volcano, a final star board (kinds, memory).
- Modes: party board, island, stadium, single minigames, shop.
- A controversy about glove injuries from stick spinning led to a replacement-glove programme (Wikipedia); a lesson to avoid spinning-stick games in our set.

## 4. Level layout and count

- **Boards**: 8 in all (Wikipedia, Super Mario Wiki), each a looping or branching path of 40-80 spaces (memory), with one star space at a time and one board-specific event; a board never repeats another's layout.
- **Rules**: path of coloured spaces; forks; a start space; the star space moves; event spaces tied to the board's gimmick (memory).
- **Minigame sets**: 50 minigames in total; each lasts 15-60 s (memory). Course variants lift the total to 56 (Super Mario Wiki).
- **Run length**: a short game is about 30 minutes, a full one more than 90 (memory).
- **Gates**: two boards locked behind coins and play (Super Mario Wiki); extra characters none.

## 5. Everything with AI

The three other players are AI. How a bot plays: it rolls at once (a short pause), picks a fork branch toward the star space with small randomness, spends coins on a star the moment it has 20, plays each minigame at a skill set by its difficulty (an accuracy and reaction table), and chooses nothing else in the original (no items). Three levels (easy, medium, hard; Wikipedia): the easy bot mistimes and wanders; the hard bot plays near perfect on timing games and takes the shortest star route (memory for the rules).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Computer player, easy | Picks forks at random 50%; minigame skill 40% of perfect; wastes timing; never saves coins (memory). | `goblin` retinted: "marker scrapper". |
| P2 | Computer player, medium | Picks the fork nearest to the star space; minigame skill 70% (memory). | `bird` large retint: "plume racer". |
| P3 | Computer player, hard | Always shortest star route; minigame skill 95%; reacts in about 0.25 s (memory). | `imp`. |
| P4 | Three player slots on the board, each one of six characters | Same move rules; differ only in model. | `snow_slider`, `woolly`, `mushroom_walker` (as three bodies); `fire_sprite`, `spore_puff`, `floating_eye` for the rest. |
| P5 | Star seller helper | Stands on the star space; sells one star for 20 coins; leaves after a sale (memory). | `h_mascot`, the chibi mascot body. |
| P6 | Star thief helper | Appears by an event or chance; takes a star for 50 coins or on a landing (Wikipedia). | `ghost`. |
| P7 | Bad-luck villain at Bowser spaces | Rolls the roulette; takes or redistributes coins; kidnap event on a late board (Super Mario Wiki). | `armoured_ogre`. |
| P8 | Board events with a fixed non-player crossing helper | A toll or a gate that opens on a coin payment (memory). | `scarecrow` prop and `stone_arch_gate`. |
| P9 | Minigame opponents in one-versus-three | The one plays alone against three; the AI plays as the one with the same skill table (memory). | Same models as P1-P4. |
| P10 | Island finale rival | A helper races the player in a slot-car race against two AI; fixed speed per lap (Super Mario Wiki). | `wheel_sentry`. |
| P11 | Stadium helper at the star's tip | Passing it pays 10 coins (Super Mario Wiki). | `treasure_pedestal`. |
| P12 | Turn controller | Order, die, space effect, minigame pick, award; no AI choice besides forks. | New code: board rules engine. |
| P13 | Minigame controller | Picks format by colour, runs the game, awards coins. | New code. |

Count: 13 AI things.

## 6. Goals and achievements

Goal: end with the most stars; finish the island; unlock boards. Lose by ending behind.

Achievement kinds (our words):
1. Win a first board game.
2. Win a short game; a full game.
3. Win with a star lead of 3.
4. Win every board.
5. Land on every space kind in one game.
6. Win a minigame of each format.
7. Win 25 minigames.
8. Win 10 minigames in a row.
9. Win a minigame with a perfect score.
10. Buy 3 stars in a row.
11. Win from last place on the final turn.
12. Win the coin bonus star; the minigame bonus star; the event bonus star.
13. Hold 100 coins at once.
14. Clear the island without losing a life.
15. Beat the race finale.
16. Clear the stadium.
17. Unlock a locked board.
18. Unlock every minigame.
19. Win against three hard bots.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and logo "Mario Party" and the whole Mario cast | New name such as "Party Parade" (record); the six players are our own bodies |
| The six playable characters and the helpers, the villain | Section 5 replacements |
| Board names, layouts and events | New board kinds (garden, bakery, beach, canyon, workshop, fort, volcano, star) |
| Minigame names and exact rules of each of the 50 | Kinds in section 2, our own 15+ designs |
| Star, mushroom, Bowser and chance time as names | "Medal", "boost spore", "troll space", "luck table" |
| Music, voices, jingles | New music and sounds |
| The shop and bank names | "Prize shop" |
| Stick-spin minigames | Not used (hand injury history) |

Not-allowed list for a building agent:
- title, all character, helper and villain names, the 50 minigame names and their exact rules;
- board maps and event gimmicks of the original;
- the shop list, music, voices.

## 8. Match against what we already have

Base: neither. The walking sim has a text label and fixed levels but no turn order, no HUD, no coins. The sandbox has HUD bars, trading and menus but is real-time first person. Turn-based and cursor-only play are listed as absent (WHAT_WE_HAVE 6), so most rows score low.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Die roll 1-10 and move space by space | none | 5 | Board engine |
| M2 Turn order and 20/35/50 turn count | none | 0 | Turn counter |
| M3 Space kinds (8) | `harms` blocks only | 5 | Space table |
| M4 Star purchase with moving star | trade list | 10 | Coin and star state |
| M5 Chance time swaps | none | 0 | Roulette |
| M6 Mushroom and Bowser roulettes | none | 0 | Roulette |
| M7 Minigame space and format choice | none | 0 | Minigame runner |
| M8 Last-five-turns doubling | none | 0 | Rule |
| M9 Bonus stars (3) | stats counters | 25 | Stat tally |
| M10 Forks and route choice | none | 5 | Graph path |
| M11 Board events | levers, gates | 15 | Scripted events |
| M12 Minigame kinds (18) | fixed levels, walking | 10 | Each is its own small game; see section 9 |
| M13 Island mode with lives | none | 5 | Chain with lives |
| M14 Stadium board | none | 0 | Shortened board |
| M15 Prize shop and unlocks | achievements file | 10 | Unlock file |
| M16 Player panels HUD | sandbox HUD | 30 | Four panels |
| M17 Character select | none | 10 | Select screen |
| M18 Save | achievements file | 25 | Small file |
| M19 Camera over a board | `cam.offset` top-down | 35 | Follow token |
| M20 Pause and options | pause menu | 80 | As is |
| M21 Sounds (coin, win, chest) | coin, goal, level_clear | 70 | Reuse |
| M22 Three AI levels | none | 0 | Skill table |
| M23 Fixed 60-step timing for minigames | 60 steps | 90 | As is |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 Easy bot | none | 5 | Skill table |
| P2 Medium bot | none | 5 | Skill table |
| P3 Hard bot | sandbox bot loop | 10 | Skill table |
| P4 Six bodies | models, `h_` bodies | 70 | Reuse with clips |
| P5 Star seller | trader villager | 25 | Standing helper |
| P6 Star thief | none | 10 | Event |
| P7 Bad-luck villain | `armoured_ogre` | 35 | Event actor |
| P8 Crossing helper | door | 25 | Event gate |
| P9 One-versus-three bots | none | 5 | Same table |
| P10 Race finale | none | 5 | Race game |
| P11 Stadium helper | `treasure_pedestal` | 45 | Prop |
| P12 Board rules engine | none | 0 | New code |
| P13 Minigame controller | none | 0 | New code |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Eight boards of 40-80 spaces | fixed levels, level pieces | 30 | Box tracks with backdrops |
| F2 50 minigames | fixed levels | 10 | Build 15+ kinds then more |
| F3 Six playable bodies | people bodies | 75 | Reuse |
| F4 Unlockable boards | none | 5 | Unlock file |
| F5 TV picture fit | 276 x 191 | 85 | Overhead view fits |
| F6 Achievements | data lists | 50 | New counters |
| F7 Auto-player | sandbox bot | 5 | New bot |
| F8 Music | two loops | 15 | New loops |

Counts: mechanics 23 + AI 13 + features 8 = 44 rows. At 80 or more: 3 of 44 (7%): M20 pause, M23 timing, F5 picture fit.

## 9. To build (everything under 80)

### Code
1. Board engine: turn order, die, token walking a space graph, fork choice, coin and star state, space effects, roulettes, end-of-game bonuses: lifts M1-M11, P5-P8, P12.
2. Minigame runner and 15 or more minigame kinds as small modes (each a controller on its own arena): M7, M12, P13.
3. Bot skill table (easy, medium, hard) for boards and each minigame: M22, P1-P4, P9.
4. Player panels HUD, character select, save: M16-M18.
5. Island, stadium, shop and unlocks: M13-M15, F4.
6. Auto-player that plays any board and minigame: F7.

### Model / art
- Eight board pieces (coloured tile, fork, star pad, event gate) and eight backdrops (F1).
- Minigame props for each kind (platforms, targets, doors, ropes, a slot car).
- Clips for the six bodies: celebrate, sad, roll, hop (WHAT_WE_HAVE 8 has idle, walk, run, jump, cheer).
- picture wanted: an overhead board with four tokens, coin and star panels at 276 x 191.
- Original music and jingles.

## 10. Not verified

- Looked up: Wikipedia (dates, 6 + 2 boards, 6 characters, 20/35/50 turns, roll 1-10, 7 space types, last five doubling, 50 minigames and formats, island lives, stadium, three CPU levels); Super Mario Wiki (spaces and coin numbers, star price 20, chance time, bonus stars, board unlock costs, island and stadium rules, per-category minigame counts 24/10/5/10/1).
- Not used: Fandom, StrategyWiki, GameFAQs.
- Still from memory: opening roll order, board space counts (40-80), minigame durations, minigame colour split, prize sizes, minigame kind list, all bot skill numbers, HUD, save, forks, run length.
- Conflicts: Wikipedia counts 7 space types, Super Mario Wiki 8; the star seller price is 20 (Super Mario Wiki) and the thief 50 (Wikipedia), a roll of 1-10 may mean a die block that shows more than 6 (Wikipedia).
- Flag for owner: the roulette villain and the stick-spinning games are the series' trademarks; mechanics kept, new look and no spin games.
- Edition check: no battle, item or duel minigames, no items, no team board play in this first game; the sequel's items were left out.
- Scores from WHAT_WE_HAVE only.
