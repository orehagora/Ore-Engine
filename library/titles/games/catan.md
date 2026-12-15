# Breakdown: Catan (as a computer game, base game rules, 3-4 players, one human plus AI opponents)

Facts: Wikipedia (Catan page: land kinds, dice, robber on a 7, discard at 8+, trading ratios, 10 points, 3-4 players, editions, computer versions), officialgamerules.org (19 hexes with one desert, 15 roads / 5 settlements / 4 cities per player, dev card cost, robber and discard, harbour ratios, Longest Road 5, Largest Army 3, win on your own turn), a web-search summary of the official 2015 rulebook (19 hexes, 9 harbours, 18 number tokens, 25 development cards with 14 knights, Longest Road at least 5). The official PDF was encrypted and could not be read. Fandom and the BGG-style wikis refused or were not tried.
Our side: `library/titles/WHAT_WE_HAVE.md` only. Base game only: the sea, cities-and-knights, traders, explorers and the 5-6 extension are not covered. The board game's name, its board, its resource and development card sets go on the must-be-redesigned list; the rules stay as mechanics.

## 1. Core idea

Three or four rivals share one small island of hexagon land tiles. Each turn the dice name a number; every settlement touching a tile with that number pays out its resource card. You spend cards on roads, settlements, cities and development cards, trade with rivals and a bank, and race to be the first to 10 victory points. The island is random each game, so every game has new scarce and rich spots. A roll of 7 breaks the flow: a robber blocks a tile, fat hands are halved, and the roller steals. What could not be removed: the dice-fed resource economy tied to the buildings' places on the board, negotiated player-to-player trades, the robber, the longest-road and biggest-army bonuses, and the secret deck that can win the game.

## 2. Mechanics

**Camera and view**
- **Board view (game board)**: the island seen from above or at an angle; the player rotates and zooms it (memory; screen versions differ).
- **Cursor play (cursor picking)**: choose a place to build by clicking a corner or an edge; no avatar walks (Wikipedia: board game; interface memory).
- **Hand panel (card hand)**: the player's own resource cards and development cards are shown; rivals show only a card count (memory).

**Board and setup**
- **Random hex island (new mechanic)**: 19 land tiles in a hexagonal block: five resource kinds plus one desert; hexes laid randomly, or a fixed beginner layout (Wikipedia, officialgamerules). Counts per kind are 4, 4, 4, 3, 3 and 1 desert (memory).
- **Number tokens (dice roll)**: 18 round tokens, one on every tile except the desert, in the numbers 2-12 without 7; 6 and 8 are the hot numbers and never sit side by side (count: web summary; arrangement memory).
- **Harbours (barter)**: 9 around the coast: 4 general harbours at 3-for-1, 5 single-resource at 2-for-1 (count: web summary; split memory).
- **Corners and edges (new mechanic)**: pieces go on tile corners (settlements, cities) and tile edges (roads) (memory).
- **Setup placement (building placement)**: each player places 2 settlements with a road each, in a forward then backward turn order; the second settlement pays out one card per adjacent tile (memory).

**Dice and income**
- **Two dice**: sum of two six-sided dice every turn (Wikipedia).
- **Production (resources)**: a settlement collects one card per matching tile, a city two (Wikipedia).
- **Bank supply (resources)**: 19 cards of each resource; if the bank cannot pay everyone for one resource, nobody (or one lone claimant takes what is left) is paid (memory).

**Building**
- **Pieces (building placement)**: 15 roads, 5 settlements, 4 cities per player (officialgamerules).
- **Road (lay roads)**: costs lumber and brick (memory); must connect to your own road or building.
- **Settlement (building placement)**: costs one each of lumber, brick, wool, grain (memory); must touch your road and sit at least two edges from any other building (distance rule, memory); worth 1 point (Wikipedia).
- **City (building placement)**: replaces a settlement, costs 2 grain and 3 ore (memory); worth 2 points (Wikipedia); piece returns to your supply.
- **Development card (card hand)**: 1 ore, 1 wool, 1 grain (officialgamerules).

**Trading**
- **Player trade (barter)**: on your turn you offer a swap of any cards; any rival can accept or counter; rivals cannot trade among themselves on your turn (memory).
- **Bank trade (barter)**: 4 identical cards for any 1 (Wikipedia).
- **Harbour trade (barter)**: 3 for 1 at a general harbour, 2 for 1 at a matching one, only if you own a corner on that harbour (Wikipedia, officialgamerules).

**Robber**
- **Start (new mechanic)**: sits on the desert (Wikipedia).
- **On a 7 (new mechanic)**: no income; anyone holding more than 7 (8 or more) cards discards half, rounded down (Wikipedia, officialgamerules); the roller moves the robber to a different tile and steals one random card from a rival with a building there (officialgamerules).
- **Blocked tile (new mechanic)**: the robber's tile pays nothing (memory).
- **Knight card play (card hand)**: moves the robber the same way, without the discard (memory).

**Development cards**
- **Deck (card hand)**: 25 cards: 14 knights, 5 victory points, 2 road building, 2 year of plenty, 2 monopoly (total 25 and 14 knights from the web summary; the rest memory).
- **Hidden hand (card hand)**: only the owner sees their cards; victory-point cards stay hidden until they win (memory).
- **Play limit (card hand)**: one development card a turn, not on the turn it was bought, except a winning victory-point card (memory).
- **Knight (card hand)**: moves the robber; counts toward the biggest army (officialgamerules).
- **Road building**: place 2 free roads (memory).
- **Year of plenty (card hand)**: take any 2 cards from the bank (memory).
- **Monopoly (card hand)**: name a resource; every rival hands over all of it (memory).
- **Victory point card (card hand)**: one extra point each (memory).

**Bonus points**
- **Longest Road (new mechanic)**: a road chain of at least 5 pieces, longer than any rival's; worth 2 points; lost when a rival beats it or another building cuts the chain (officialgamerules; the cut rule memory).
- **Largest Army (new mechanic)**: at least 3 knights played, more than any other player; worth 2 points (officialgamerules).

**Turn flow and victory**
- **Turn order (turn based)**: roll, collect, trade, build, play a card, end (memory).
- **Win (score)**: the first player to 10 points on their own turn wins (Wikipedia, officialgamerules).
- **Players (bot opponents)**: 3-4 standard (Wikipedia).

**Saving and UI**
- **Save and resume (save load)**: an unfinished game can be saved (memory).
- **Game log and chat (new mechanic)**: a list of every roll, trade and build (memory).
- **Hints and tutorial**: some computer versions have helper characters or tips (Wikipedia mentions a helper in one version; detail memory).

## 3. Themes and features

- **Pioneer settlers on an island**: peaceful building and trading; no combat and no units, only a nuisance robber.
- **Random board each game**: rich and poor tiles in new places.
- **Negotiation**: the game is as much talking as dice; a computer version replaces chat by offer and counter-offer buttons.
- **Computer opponents**: a Nintendo DS release has them (Wikipedia); a computer game needs levels of strength.
- **Quick session**: 1-2 hours at the table (Wikipedia: 1-2 hours); a computer game aims at about 20-40 minutes (memory).
- **Optional modes**: beginner fixed board, random board, house-rule toggle for friendly robber (memory).

## 4. Level layout and count

- **One map type**: a 19-tile hexagonal island of 3-4-5-4-3 rows (memory), re-rolled every game; no levels.
- **Variation**: two layouts: the beginner one (fixed) and random; the random board's balance score is about 0.25 against 0.094 for the beginner layout (Wikipedia).
- **Pacing**: setup phase (2 rounds), early game of trading and roads, mid game of cities and cards, a late race to 10 points; a game takes about 50-100 rolls in total (memory).
- **Progression gates**: none; the player is never locked out; the cap is the 10 points.
- **Never copied**: any specific tile layout, number-token order or harbour arrangement.

**Units in play order** (the original's own units; sources in section 10): one island board per game; the units are the phases of a game, then the second board mode.

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Setup rounds on the island board (19 land tiles ringed by sea and coast harbours) | 2 settlements and 2 roads a player, forward then backward order | about 3-5 minutes with AI rivals (memory) | corners and edges, the distance rule, the second settlement's starting cards |
| 2 | Early game (same island) | about the first 15-20 rolls (memory) | about 10-15 minutes (memory) | dice income, bank and harbour trades, player trade offers, roads toward new spots, the robber on a 7 and the discard at 8+ cards |
| 3 | Mid game (same island) | about rolls 20-40 (memory) | about 10-15 minutes (memory) | cities, development cards, knights, the 5-road and 3-knight bonuses changing hands |
| 4 | End race (same island) | from about 7 points to 10 | about 5-10 minutes (memory) | hidden point cards, rivals refusing trades with the leader, the win on your own turn |
| 5 | Later games: the random island instead of the fixed beginner one | one full game each | about 20-40 minutes a game on a computer (memory); 60-120 minutes at a table (Wikipedia: 1-2 hours) | rich and poor spots in new places each game |

**Unit 1 for our build**: units 1-4 as one full game on a fixed island board (19 land tiles, coast and sea round it) against 2-3 AI rivals, about 20-40 minutes (memory).

## 5. Everything with AI

Replacement look rules: rivals are portrait avatars (no 3D body is needed for a board game), shown with a model from WHAT_WE_HAVE. Never `boomer`, `tallerman` or streamer presets.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | AI rival: opening placer | Scores every legal corner by the sum of dice-odds of its tiles (6 and 8 best, 5 and 9 next), resource variety and harbour access, and takes the best; second settlement picks the missing resources (memory) | **Barnacle**, avatar on `crab`: the greedy-odds player |
| A2 | AI rival: builder | Spends as soon as it can: city when it has 2 grain 3 ore, else settlement on a good spot, else road toward one, else development card (memory) | **Moss**, avatar on `snail` style: use `slime` |
| A3 | AI rival: trader | Proposes swaps for missing cards when its need is 1 away; accepts offers whose value (in scarcity) is higher for it; refuses a trade that lets the leader reach 9 or more (memory) | **Magpie**, avatar on `bird` |
| A4 | AI rival: road chaser | Spends on roads to chase the 5-piece road bonus, cuts a rival's road with a settlement when it can (memory) | **Weaver**, avatar on `spider` |
| A5 | AI rival: army chaser | Buys development cards often, plays knights early to take the 3-knight army (memory) | **Stonekeeper**, avatar on `stone_golem` |
| A6 | AI rival: harbour specialist | Builds on a 2-for-1 harbour and sells its main surplus there (memory) | **Skipper**, avatar on `snapping_clam` |
| A7 | AI discard choice (on a 7) | Throws away the cards it needs least for its next build, keeping a build set in hand (memory) | Shared rule, all rivals |
| A8 | AI robber placement | Moves the robber onto the tile that most hurts the leading rival (or the player), picking a tile where the thief has no building; steals from the rival with the most cards or points (memory) | Shared rule, all rivals |
| A9 | AI knight timing | Plays a knight as soon as the robber sits on its own tile, or to reach 3 for the army (memory) | Shared rule |
| A10 | AI monopoly and plenty timing | Plays monopoly on the resource it has seen most players hold; plenty for the one missing card to finish a build (memory) | Shared rule |
| A11 | AI bank trading | Trades 4-for-1 (or 3, 2 at harbour) only to complete a build this turn (memory) | Shared rule |
| A12 | AI end-game sprint | At 8 or 9 points it hoards for a final build, hides its victory-point cards until the win turn, and refuses trades with the leader (memory) | Shared rule |
| A13 | AI blocking | Places settlements to stand in a rival's next road path (memory) | Shared rule |
| A14 | Strength levels | Easy (random legal move, accepts any even trade), medium (the rules above with mistakes), hard (counts probabilities, plans two builds ahead) (memory: computer versions have levels) | Three levels in tune.json |
| A15 | The robber piece | Sits on a tile, blocks its income, moved on 7s and knights; it is not an agent (Wikipedia) | **Raider**, a `scarecrow` model on the tile |
| A16 | The bank | Pays out production, buys 4-for-1 (Wikipedia) | A box, no body |
| A17 | The dice | Two six-sided dice, fair; no luck system (Wikipedia) | A 3D pair of dice (new model, simple cubes) |
| A18 | The development deck | A shuffled secret deck of 25, drawn one at a time (web summary) | Our own deck of 25 with new names |
| A19 | Human tutorial helper | Hints and explanations (Wikipedia mentions a helper in the Cities and Knights PC game) | **Owl**, avatar `bird` re-skin |

Patterns (behaviour groups, at least 12): opening scorer, spend-priority builder, scarcity-valued trader, road chaser, army chaser, harbour specialist, discard chooser, robber target chooser, knight timer, monopoly-plenty timer, bank-trade only to build, end-game hoarder, road blocker, leader-denier (refuses help to the leader), difficulty scaling.

## 6. Goals and achievements

- **Goal**: first to 10 victory points on their own turn (Wikipedia, officialgamerules).
- **Win**: reach 10 victory points on your own turn.
- **Lose**: a rival reaches 10 first.

**Unit 1 must-complete** (each one a check can tell is done):
- Place both starting settlements and both starting roads legally.
- Collect cards from a dice roll that names one of your tiles.
- Build one new road and one new settlement.
- Make one trade, with the bank, a harbour or a rival.
- Finish the game: you or a rival reaches 10 points.
- **Achievement kinds** (ours):
 1. Win a game.
 2. Win against three hard rivals.
 3. Win with fewer than 6 roads built.
 4. Win without trading with a rival.
 5. Hold the longest road at the end.
 6. Hold the largest army at the end.
 7. Win using only harbour trades.
 8. Win on a board with no tile of one kind on your corners.
 9. Win from last place at the half-way point.
 10. Reach 10 points before turn 40.
 11. Build all four cities.
 12. Roll a 7 and take the winning card.
 13. Win with hidden victory-point cards deciding it.
 14. Play a monopoly that takes 6 or more cards.
 15. Win without the robber ever blocking you.
 16. Complete a game on every board layout type.
 17. Get a full 5-length road.
 18. Win three games in a row.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Catan", "Settlers of Catan", the island's name | **Isle Barons** (record in `library/prompts.json`) |
| Settlement, city, road, harbour/port, robber, development card names | **Hut, tower town, track, jetty, raider, scheme card** |
| The five resource names and art (lumber, brick, wool, grain, ore) and tile art | **Timber, clay, fleece, barley, slate** with own art; tile kinds **woodland, claypit, meadow, barley field, quarry** |
| The 25-card development set and its names and art | Our own set of 25 with the same counts and effects but new names and art |
| Tile counts per terrain, token set order, harbour set | Same mechanics counts, own art, own token style (round numbered discs become square plaques) |
| Box art, hex island look, characters, music | Own art; our `music_walk` |
| Longest Road / Largest Army card names | **Grand Track** and **Big Company** |

Not-allowed list: all names; the hexagon-with-numbered-circle board look as the identical trade dress; the exact card art; the exact resource icons; the dice faces; the box art; the standard beginner layout; the specific harbour arrangement.

## 8. Match against what we already have

Base it would run on: neither. Walking sim and block sandbox are real-time, first or third person. Catan is turn-based, cursor-driven and 2D or top-down; WHAT_WE_HAVE section 6 says card, board and strategy games score low everywhere. The only cursor play in the project is the sandbox's inventory screens (`hud.cpp`, `crafting.cpp click`).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Board view | fixed level, top-down `cam.offset` | 20 | Hex board render new |
| M2 Cursor play | `cursor_world_picking`: grid cell and thing under the pointer, click | 40 | Hex corners and edges new |
| M3 Hand panel | hotbar icons, text | 25 | Card hand layout new |
| M4 Random hex island | endless world from a seed | 15 | Hex board generator new |
| M5 Number tokens | none | 0 | New |
| M6 Harbours | trading | 5 | New |
| M7 Corners and edges | block grid | 10 | Hex graph new |
| M8 Setup placement | none | 0 | Order rule new |
| M9 Two dice | `dice` rolls (done) | 70 | Two dice summed; a dice picture |
| M10 Production | none | 0 | New |
| M11 Bank supply | inventory counts | 20 | Count rules new |
| M12 Pieces and supply | inventory | 20 | |
| M13 Road rules | block place | 10 | Connection rule new |
| M14 Settlement rules | block place | 10 | Distance rule new |
| M15 City upgrade | none | 5 | New |
| M16 Development card buy | `card_deck_engine` shuffled draw pile | 40 | Buy with cards instead of a turn draw |
| M17 Player trade | barter list in `village.json` | 20 | Open offer and counter new |
| M18 Bank trade | barter list | 35 | Ratio rule |
| M19 Harbour trade | barter list | 25 | Ownership rule |
| M20 Robber | none | 0 | New |
| M21 Discard on 7 | none | 5 | New |
| M22 Steal | none | 0 | New |
| M23 Hidden hand | `card_deck_engine` hand | 40 | Rivals' hands shown as counts |
| M24 Play limit | none | 0 | New |
| M25 Knight card | none | 0 | New |
| M26 Road building card | none | 0 | New |
| M27 Plenty card | none | 0 | New |
| M28 Monopoly card | none | 0 | New |
| M29 VP card | none | 0 | New |
| M30 Longest road | none | 0 | Graph search new |
| M31 Largest army | stat counters | 15 | New |
| M32 Turn flow | `turn_based_battle_loop` rounds and AI after a pace | 40 | Board-game phases are new |
| M33 Win check | `win` event | 40 | Points sum |
| M34 Save | `sandbox_world.cpp save` | 25 | Different state |
| M35 Game log | text label | 20 | Scroll list new |
| M36 Hints | pause menu | 15 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Opening scorer | sandbox bot goal loop | 10 | New scoring |
| A2 Builder | sandbox bot crafting priority | 25 | Priority list new |
| A3 Trader | none | 5 | New |
| A4 Road chaser | none | 5 | New |
| A5 Army chaser | none | 5 | New |
| A6 Harbour specialist | none | 5 | New |
| A7 Discard chooser | none | 5 | New |
| A8 Robber placement | none | 5 | New |
| A9 Knight timing | none | 5 | New |
| A10 Monopoly timing | none | 5 | New |
| A11 Bank trading | none | 5 | New |
| A12 End-game sprint | none | 5 | New |
| A13 Blocking | none | 5 | New |
| A14 Strength levels | none | 10 | tune.json |
| A15 Robber piece | prop | 40 | `scarecrow` on tile |
| A16 Bank | none | 10 | |
| A17 Dice | none | 15 | |
| A18 Deck | none | 10 | |
| A19 Helper | pause menu | 15 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 19-tile island | none | 5 | New |
| F2 Beginner layout | fixed level | 25 | |
| F3 Random layout | seeded world | 30 | |
| F4 No levels (one map type) | record | 50 | |
| F5 Pacing and run length | records | 40 | |
| F6 Three to four players | none | 0 | |
| F7 Avatars for rivals | models | 60 | Portraits on `crab`, `slime`, `bird`, `spider`, `stone_golem`, `snapping_clam` |
| F8 Computer opponents' strength | none | 10 | |
| F9 Units in play order: setup, early, mid, end race, then random boards | none | 10 | Phases of one game state (lifted with M8, M32, F3) |

Counts: Mechanics 36, AI 19, features 9; total 64. At 80 or more: 0 of 64 (0%). (M2, M9, M16, M23, M32 rescored 30 Nov 2026 from WHAT_WE_HAVE.)

## 9. To build (everything under 80)

**Code**
1. Turn engine and game state: turns, dice, hand, supply, win check, game phases (lifts M9-M12, M32, M33, A16, A17, F9).
2. Hex board and hex graph, token and harbour placement, seeded random layout (M4-M8, F1-F3).
3. Building rules and legality (M13-M15, M30, M31).
4. Cursor interface for the board and hand (M1-M3, M35).
5. Trading UI and rules, player and bank (M17-M19).
6. Robber, discard, steal (M20-M22, A15).
7. Development deck and its five card effects (M16, M23-M29, A18).
8. AI players: opening scorer, builder, trader, robber chooser, end-game; three strengths (A1-A14).
9. Save, log and tutorial helper (M34-M36, A19).

**Model / art**
- New models: dice pair, hex tile art set, five resource card faces, hut/town/track pieces, jetty.
- picture wanted: the board on one 276 x 191 screen with token numbers readable, to check scale.

## 10. Not verified

- Looked up: Wikipedia (land kinds, dice, discard at 8+, ratios, 10 points, player count, editions, computer versions); officialgamerules.org (19 hexes, pieces per player, dev card cost, discard, robber, longest road 5, largest army 3, win on own turn); a web-search summary of the 2015 rulebook (19 hexes, 9 harbours, 18 tokens, 25 cards, 14 knights).
- From memory: tile counts per terrain (4/4/4/3/3/1); token arrangement and the 6-8 rule; harbour split 4 and 5; building costs of road, settlement and city; setup order; bank supply of 19 per resource; non-knight dev card counts; the one-card-per-turn rule; the distance rule; road cutting; all AI behaviours (the original has no fixed AI; these are our behaviour specs from common play); the average game length.
- Blocked: the official PDF (encrypted), Fandom.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: Catan is turn-based; it fits neither base; the AI behaviours are described as a bot spec, not copied from a program.
- Deepen pass 30 Nov 2026: no new lookup (Wikipedia's 1-2 hours at a table already cited). New (memory): rolls and minutes per phase, 20-40 minutes for a computer game. Rescored M2, M9, M16, M23, M32 from WHAT_WE_HAVE (cursor, dice, card deck, turn loop bases).
