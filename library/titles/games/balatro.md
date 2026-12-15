# Breakdown: Balatro (2024, single player, the base game)

Facts looked up on Wikipedia (antes, rounds, showdown, 150 jokers, deck size, endless cap) and balatrowiki.org pages Blinds and Antes, Poker Hands, Decks, Stakes, Jokers, Shop, Money, Hands, Vouchers, Tarot Cards, Spectral Cards, Planet Cards, Tags. What those pages did not give is marked "(memory)".
Our side comes from `library/titles/WHAT_WE_HAVE.md`; no project code was opened. No joker, card or item list is recorded: only kinds of building blocks.

## 1. Core idea

A one-player poker-hand puzzle. Each round has a score target. You are dealt a hand, pick up to five cards to play as a poker hand (and discard to redraw), and the score is chips times mult. Between rounds a shop sells joker cards that change the arithmetic, and one-use cards that level hands, edit your deck or make money. You climb eight antes of three rounds each; a boss round at the end of each ante puts a rule on you. Every run is a build: you hunt for a combination of jokers that multiplies. What cannot be removed: the deck of 52, hand and discard limits, chips x mult scoring with levelled hands, a joker row that changes the maths, a money-with-interest shop loop, and boss blinds as rule twists.

## 2. Mechanics

### Camera and view
- **Fixed 2D table view** with a curved CRT-style look, shaders and bouncing cards (memory). Mouse or touch or pad; cards are dragged or clicked (memory).

### Round and scoring
- **Run structure**: antes, each with three rounds: Small Blind, Big Blind, Boss Blind (Wikipedia).
- **Win**: beat ante 8, whose boss slot is a showdown blind (Wikipedia). After that, endless mode runs to ante 39 where the required number overflows (Wikipedia).
- **Hands per round**: most decks start with 4 (balatrowiki Hands).
- **Discards per round**: 3 (memory; the wiki only states deck changes of +1 and -1).
- **Hand size**: 8 cards (memory).
- **Play**: select up to five cards (Wikipedia); only the cards that make the hand score, plus kickers that do not.
- **Discard**: replace up to five cards (Wikipedia).
- **Score**: a poker hand has base chips and base mult; each scoring card adds its chips; jokers add to chips, add to mult or multiply mult; total = chips x mult.
- **Poker hand types**: 12 on the wiki table (high card, pair, two pair, three of a kind, straight, flush, full house, four of a kind, straight flush, and three more that need deck edits: five of a kind, flush house, flush five; Wikipedia names these three). Royal flush counts as a straight flush (balatrowiki Planet Cards).
- **Base values** (balatrowiki Poker Hands): high card 5 chips x 1; pair 10 x 2; two pair 20 x 2; three of a kind 30 x 3; straight 30 x 4; flush 35 x 4; full house 40 x 4; four of a kind 60 x 7; straight flush 100 x 8; five of a kind 120 x 12; flush house 140 x 14; flush five 160 x 16. Level gains per level run from +10 chips +1 mult (high card) up to +50 chips +3 mult (flush five).
- **Hand levels**: raised by planet-style cards; permanent for the run (balatrowiki Planet Cards: 12 planet cards, one per hand, and a hidden rule that levels royal flush with straight flush).
- **Round end**: when the score reaches the target the round ends and pays out; if hands run out first, the run ends.

### Targets
- **Ante base** (white stake, balatrowiki Blinds and Antes): ante 1 300; 2 800; 3 2,000; 4 5,000; 5 11,000; 6 20,000; 7 35,000; 8 50,000. Endless mode uses a formula from ante 9.
- **Blind multipliers**: small 1x, big 1.5x, boss usually 2x; rewards $3, $4, $5; showdown blinds $8. Exceptions: one boss is 4x, one showdown 6x, one boss 1x.

### Blinds
- **Skip**: a small or big blind may be skipped for a tag (24 tags exist; balatrowiki Tags: only 15 can appear in ante 1). Boss cannot be skipped (memory).
- **Boss blind rule kinds** (23 regular bosses; balatrowiki): suit debuffs; face-card debuff; cards face down; must play five cards; only one hand total; only one hand type allowed; no repeated hand type; random discards each hand; money set to zero if your most-played hand is played; lose money per card played; no discards; one fewer hand size; base chips and mult halved; played hand levels down; fixed drawing after each play.
- **Showdown blinds** (five kinds, balatrowiki): flip and shuffle jokers; all cards debuffed until a joker is sold; huge target; a random joker disabled each hand; one card always forced into the hand.

### Cards and the deck
- **Standard deck**: 52 cards (Wikipedia), editable during the run.
- **Deck backs**: 15 standard decks (balatrowiki Decks), each with a rule (+1 discard, +1 hand, -1 hand with +1 joker slot, +2 hand size and -1 joker slot, +$10 start, one fewer consumable slot, a starting voucher). Challenge decks: 20.
- **Card enhancements**: bonus chips, mult, wild suit, glass, steel, gold, stone, lucky (balatrowiki Tarot Cards).
- **Seals and editions on playing cards**: seals (four) and editions (foil, holographic, polychrome) (memory for the seal count).
- **Deck editing**: destroy cards, duplicate cards, change suit or rank, add cards.

### Jokers
- **Joker row**: 5 slots (memory; the wiki mentions only changes), cards scored from left to right, order matters.
- **Count**: 150 at release (Wikipedia): 61 common, 64 uncommon, 20 rare, 5 legendary (balatrowiki Jokers).
- **Effect kinds** (balatrowiki): add chips; add mult; multiply mult; chips and mult together; special effect; retrigger; economy.
- **Cost**: $2 to $10 in the shop; legendary have no shop cost; sell value is half buy rounded down, at least $1 (balatrowiki Shop).
- **Editions on jokers**: base, foil, holographic, polychrome, negative (balatrowiki Jokers); negative adds a slot.
- **Stickers by stake**: cannot sell or destroy (black stake), expires after 5 rounds (orange), rent $3 a round (gold) (balatrowiki Stakes).

### Consumables
- **Slots**: 2 (memory), a deck or voucher can add or remove one.
- **Tarot-like**: 22 (balatrowiki): enhance cards, change suit, change rank, destroy, create items, gain money, give a joker an edition.
- **Planet-like**: 12 (balatrowiki): level one hand.
- **Spectral-like**: 18 (balatrowiki): strong, with a cost: add seals, duplicate, destroy or alter jokers, set money, cut hand size, level every hand.

### Shop and money
- **Start money**: $4 on most decks (balatrowiki Money).
- **Interest**: $1 per $5 held, up to $5 a round (balatrowiki Money).
- **Hand bonus**: $1 per unused hand (balatrowiki Money).
- **Shop stock**: 2 card slots, 2 booster pack slots, 1 voucher (balatrowiki Shop). Pack sizes: normal $4, jumbo $6, mega $8.
- **Reroll**: starts at $5 and rises by $1 each reroll; resets each shop (balatrowiki Shop).
- **Booster packs**: kinds include a joker pack, a planet pack, a tarot pack, a spectral pack and a playing-card pack (memory for the full list); open a pack, pick one or two.
- **Vouchers**: 32 in 16 pairs; a base voucher then its upgrade after a condition (balatrowiki Vouchers). Effects: more shop slots, cheaper rerolls, more hands or discards, bigger hand, more slots, better interest, ante changes.
- **Tags**: skip rewards (balatrowiki Tags).

### Stakes and meta
- **Stakes**: 8, each keeps the rules of the earlier (balatrowiki Stakes): white base; small blind gives no money; faster target growth; unsellable jokers; one fewer discard; faster growth again; expiring jokers; rent jokers.
- **Unlocks**: decks, jokers and vouchers unlock by play conditions (memory).
- **Collection and stats screens** (memory).
- **Saving**: auto-save mid-run to one slot (memory).
- **Seeds**: a run can be played from a typed seed (memory).

## 3. Themes and features

- A cosy gambling-den tone with a green felt table, a swirling background, a wobbling card look, and a jazzy-lo-fi soundtrack (memory).
- Jokers as little characters with a one-line joke; a cheeky narrator (memory).
- Modes: normal run, endless after ante 8, challenge runs with fixed rules, seeded runs, and eight stakes.
- Feel: numbers pop up and tick up with sound that rises in pitch with each scoring card (memory); a fantasy of broken maths.

## 4. Level layout and count

- One table; no maps. Layout rules: top-left blind and score area, right-side joker row, bottom hand of 8, side counters for hands, discards, money, ante and round.
- Count: 8 antes x 3 rounds = 24 rounds to win (Wikipedia: three rounds per ante, beat ante 8); endless beyond to ante 39.
- Order and gates: each round needs its score; the boss round rule changes the ante; showdown at ante 8 (Wikipedia).
- Run length: about 30 to 60 minutes (memory).
- Never copied: the real joker list, blind names and effects word for word.

## 5. Everything with AI

There are no enemies, allies, merchants or other players. The things that act on the player are rule systems; each is listed with a replacement of our own. Our replacements are described by rule kind and portrait; models are used only for portraits on cards.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Small and big blind (scripted targets) | Fixed score at 1x and 1.5x the ante base; skippable for a tag; pay $3, $4 | **Low and mid trial** (no model; a gate card) |
| A2 | Boss blind, suit-debuff kind | Cards of one suit score nothing | **Hush guard** [`wraith`] |
| A3 | Boss blind, face-down kind | Some cards drawn face down | **Veil keeper** [`ghost`] |
| A4 | Boss blind, hand-limit kinds | Only one hand type / one hand total / always five cards | **Cage warden** [`robot_guard`] |
| A5 | Boss blind, resource-drain kinds | Lose money per card, or discard randomly, or zero discards | **Tax toad** (new model: fat spotted toad with coin purse) |
| A6 | Boss blind, score-change kinds | Halved base values, or the hand level drops | **Dull stone** [`stone_golem`] |
| A7 | Boss blind, large-target kinds | 4x or 6x target | **Mountain hulk** [`armoured_ogre`] |
| A8 | Showdown blinds (five kinds) | Joker disabled, jokers shuffled, all cards debuffed until sale, forced card | **Final jury** (new model: five stacked wooden masks) |
| A9 | Shop economy | Prices, reroll ramp, sell value half | Data, no model |
| A10 | Joker effect kinds (seven) | Add chips, add mult, multiply, retrigger, economy, effect | Our own set of 150 generated from the kinds; portraits from small models (`slime`, `goat`, `crab`, `bird`, `imp`, `snake`, ...) |
| A11 | Card enhancements and seals | Lucky, glass (breaks), steel, gold, stone, wild | Our own enhancement kinds |
| A12 | Opponent AI | none | none |
| A13 | Bot player (for our auto-player) | See below | New |

How our auto-player must play a round: list the best scoring play out of the 8 cards (all 12 hand types), compare expected score against the remaining target, discard the cards that do not belong to the best partial hand when hands remain, keep one hand spare; in the shop buy jokers by estimated score gain per cost, keep $25 for interest, level the hand it plays most, skip rerolls when poor.

## 6. Goals and achievements

Goal: finish ante 8 (Wikipedia). Lose by failing a target with no hands left. Endless mode: climb as far as possible.

Achievement kinds:
1. Beat a first round.
2. Beat a first ante.
3. Win the run.
4. Win on each deck back.
5. Win on each stake.
6. Reach endless ante 10 / 20 / 39.
7. Score one hand above a very large number.
8. Play each of the hand types.
9. Play a five of a kind.
10. Level one hand to 10.
11. Own a full row of jokers of one edition.
12. Own a negative joker.
13. Win with no discards used.
14. Win a run with no money spent in a shop.
15. Beat every boss rule kind.
16. Skip every optional blind in a run.
17. Hold $100 or more.
18. Destroy a card of every enhancement.
19. Win with a deck of 20 cards or fewer.
20. Finish a challenge run.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Balatro", "jimbo", "LocalThunk" and the joker mascot | New name and mascot; genre font from `library/prompts.json` |
| The 150 joker names, art, texts and numbers | Our own 150 (or fewer) generated from the seven effect kinds, new names |
| All blind and boss names and the exact effects text | Our trials (section 5) with our wording |
| The tarot, planet (planet names) and spectral card names | Our card sets: "trump" cards, "star" cards, "wild" cards by effect kind |
| The 32 voucher names and pairs, the 24 tag names | New vouchers and tags by effect kind |
| The deck back names and effects | Our deck backs by rule |
| Stake names | Numbered levels |
| Music, shader look, sound effects | Our own loops, `sounds.json` ids (coin, chest, hit) |
| The exact ante base numbers | Our own curve (ours may differ; keep shape) |

Generic things that may stay: a standard 52-card deck, the poker hand names, chips, mult, antes, blinds as words.

Not-allowed list for a building agent:
- the name Balatro, any joker, boss, tarot, planet, spectral, voucher, tag, deck or stake name;
- the full joker list and exact numbers per joker, the exact boss list wording, the soundtrack;
- the exact ante curve table (use our own).

## 8. Match against what we already have

Base: neither base fits. Balatro is a 2D, turn-based, cursor-driven card game. WHAT_WE_HAVE section 6 says card, board, strategy and puzzle games score low everywhere, and no cursor play exists outside the sandbox screens. The `card-game` skill is design guidance only.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Deck, deal, discard, redraw | seeded random (`worldgen.cpp`) | 15 | Data deck, seeded shuffle |
| M2 Select up to five cards and play | sandbox cursor stack (`hud.cpp`, `crafting.cpp click`) | 25 | Click-to-toggle cards |
| M3 Poker hand detection (12 types) | none | 0 | New pure function |
| M4 Chips x mult scoring | none | 0 | Pure function |
| M5 Hand levels | none | 0 | Table |
| M6 Round targets and ante curve | none | 5 | Data table |
| M7 Hands and discards counters | none (hunger pips only) | 10 | Counters |
| M8 Boss rule kinds (23 + 5) | none | 0 | Rule hooks on scoring and draw |
| M9 Joker row and effect interpreter | none | 0 | Ordered list evaluated left to right |
| M10 Consumables (3 kinds) | items.json kinds | 10 | Card data |
| M11 Shop with reroll, vouchers, packs | trade list (`village.json`) | 20 | New screen; no money system |
| M12 Money and interest | none | 5 | Counter |
| M13 Enhancements, seals, editions | none | 0 | Per-card flags |
| M14 Stakes | none | 0 | Rule layers |
| M15 Tags and skip | none | 0 | List |
| M16 Decks backs | records | 30 | Record fields |
| M17 Pause | pause menu in both bases | 80 | Works |
| M18 Save mid-run | sandbox save only | 20 | New file |
| M19 Seeded runs | `worldgen.cpp` seed | 40 | Seed a shuffle |
| M20 Endless mode | none | 5 | Formula |
| M21 Unlocks and collection | achievements data | 30 | Lists |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Blind scripts | none | 5 | Data |
| A2-A8 Boss and showdown rule kinds | boss code `_boss` is real time | 0 | Not the same system |
| A9 Shop economy | trade list | 15 | Prices |
| A10 Joker effect kinds | none | 0 | Interpreter |
| A11 Enhancements | none | 0 | Flags |
| A13 Auto-player for rounds | bots are real-time | 5 | New search over 8 cards |
| Portraits | finished models in WHAT_WE_HAVE | 85 | Many small ones; only 2 new models |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Table screen | 2D panels (`hud.cpp`) | 25 | Draw table |
| F2 Card drawing and text | FreeType text, panels | 40 | Frame art, suits |
| F3 Score tick-up animation and number pops | none | 5 | 2D tweens |
| F4 Joker row with editions | none | 5 | Row drawing |
| F5 TV picture fit | 276 x 191 | 40 | 8 cards across ~276 px: each ~30 px; readable with large rank |
| F6 Main menu with run, stakes, challenge | NEW GAME / CONTINUE | 25 | Extra entries |
| F7 Shaders and background swirl | PS1 renderer, no post | 5 | A 2D fake |
| F8 Sound and music | 54 sounds | 60 | Reuse; add rising pitch tick |
| F9 Achievements | `achievements.cpp` | 55 | New stats |
| F10 8 antes x 3 rounds layout | `next` chain | 25 | A single state machine instead |

Counts: mechanics 21 + AI 7 + features 10 = 38 rows. At 80 or more: 2 of 38 (5%): M17 pause and the portraits row (a model score).

## 9. To build (everything under 80)

### Code
1. Card-run base: deck, deal, select, hand detection, chips x mult scoring, targets, ante curve, hands/discards, win/lose: lifts M1-M7, M17, A1, F10.
2. Joker interpreter, boss rule hooks, enhancements and editions: M8, M9, M13, A2-A8, A10, A11.
3. Shop, money, interest, consumables, vouchers, packs, tags: M10, M11, M12, M15, A9.
4. Cursor screens and card drawing, counters, tick-up animation: M2, F1-F4, F6.
5. Round bot: A13.
6. Stakes, decks, seeds, endless, unlocks, save: M14, M16, M18-M21.

### Model / art
- Card frame, suit marks, joker portraits (reuse small models), chip and mult counters, table background.
- New models: Tax toad, Final jury.
- picture wanted: a mock of the 276 x 191 screen with 8 cards, 5 jokers and counters, to settle readability.
- A new jazzy loop.

## 10. Not verified

- Looked up: Wikipedia Balatro (antes, three rounds, five-card plays, 150 jokers, showdown at ante 8, endless to ante 39, three extra hand types); balatrowiki.org pages Blinds and Antes (ante curve, multipliers, rewards, boss kinds, showdown kinds), Poker Hands (base values), Decks (15 decks, 20 challenge), Stakes (8), Jokers (rarity split, effect kinds, editions, costs), Shop (slots, reroll, packs, sell value), Money (start $4, interest, hand bonus), Hands (4 hands), Vouchers (32 in 16 pairs), Tarot (22), Spectral (18), Planet (12), Tags (24).
- Still from memory: 3 discards, hand size 8, 5 joker slots, 2 consumable slots, four seal kinds, pack kinds list, run length, boss cannot be skipped, mid-run save, seeds, art and sound feel.
- Scores are from WHAT_WE_HAVE only; no project code was opened.
- Flag for the owner: none; poker hands and chips x mult are generic. Check that our joker list is not close to the original's.
