# Breakdown: Magic: The Gathering Arena (2019 full release, the digital card game; the opponent is AI)

Facts come from Wikipedia's article on the game and on the Magic rules, mtg.wiki (refused some pages), and web-search summaries (draftsim, mtgazone, pcgamer, Wizards feedback forum). Anything not found is marked "(memory)".
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.
Version note: the rules come from the paper game; Arena adds digital formats, an economy and a rules engine. Reward amounts and the format list change often; the numbers here are older sources.

## 1. Core idea

Two players each bring a built deck and fight a duel to bring the other's life from 20 to 0. Each turn you untap, draw, play one land, spend the mana it makes on spells (creatures, one-shot effects, lasting permanents), attack with creatures and pass; the other side may respond with instant-speed effects while spells wait on a shared stack. What cannot be removed: a deck of cards drawn from at random, land as the resource that scales over turns, five colour identities with different strengths, creatures that attack and block, a stack of responses, and deck building as the main skill. Here the opponent is always an AI, and the card effects are our own building blocks.

## 2. Mechanics

**Turn and rules**
- **Life and hand**: start at 20 life with a 7 card hand (looked up, Wikipedia rules article). Brawl uses a higher life total (25, memory).
- **Deck size**: at least 60 cards in most formats, no maximum (looked up). Arena limit of 4 copies of a non-basic-land card; basic lands unlimited (looked up).
- **Mulligan**: you may redraw the opening hand with fewer cards (memory). In best-of-one the client shows a hand picked by a smoothing rule from the deck's make-up; the exact rule is not public (looked up, Wikipedia).
- **Turn order**: untap, upkeep, draw, first main phase, combat, second main phase, end step, cleanup (looked up). The player on the play skips the first draw in two-player games (looked up).
- **Land drop**: one land per turn (looked up).
- **Mana**: lands make mana of a colour, added to a pool and spent on costs; some costs need specific colours, others any (looked up). The pool empties between steps (memory).
- **Five colours plus colourless**: white, blue, black, red, green, and colourless that is not a colour (looked up).
- **Card types**: land, creature, enchantment, artifact, planeswalker, sorcery, instant (looked up); battle and others are later (memory).
- **Sorcery speed vs instant speed**: sorceries and creatures only in your main phase with an empty stack; instants any time you can act (memory).
- **The stack**: new spells and abilities go on top and resolve from the top down; counterspells must hit a spell while it is still on the stack (looked up).
- **Priority and passing**: each player in turn may add to the stack or pass; if both pass the top item resolves (memory; Wikipedia article does not use the term). Arena shows a stop and auto-pass setting (memory).
- **Combat**: declare attackers, declare blockers, combat damage, end of combat (looked up). Damage is dealt at the same time unless first strike (looked up). A creature blocked by several has its damage split in an order set by its controller (looked up).
- **Creature damage**: a creature dies when damage equals or exceeds its toughness; damage wears off at cleanup (looked up for cleanup; the rest memory).
- **Summoning sickness**: a creature can not attack the turn it arrives unless it has haste (haste looked up; the rule memory).
- **Hand limit**: discard down to 7 at cleanup (looked up that cleanup discards; limit 7 memory).
- **Win and draw**: life 0, drawing from an empty deck, 10 poison counters (memory), or concede; timer per turn (memory).
- **Keyword abilities**: more than forty exist, split into evergreen and set-specific; flying, first strike, deathtouch, haste, trample are evergreen (looked up). Other common ones: lifelink, vigilance, reach, menace, hexproof, defender, double strike, flash (memory; a search found sixteen evergreen ones and could not confirm each).
- **Counters and tokens**: a number marker that changes a creature, and tokens created by effects (memory).
- **Planeswalkers**: permanents with loyalty counters and one activated ability per turn (memory).
- **Equipment and auras**: attached permanents with a stat or ability bonus (looked up as card types).
- **Triggered, activated and static abilities**: the three ability kinds in all card text (memory).
- **Rules automation**: a rules engine implements each card's rules; opponents can react during your turn only for cards where reactions were turned on, chosen from tournament play (looked up, Wikipedia).

**Formats and modes**
- **Standard**: recent sets, rotate out on a schedule (looked up).
- **Historic**: any card in the game; ranked tracked separately (looked up).
- **Booster Draft**: eight players pick from packs; best-of-one ends at 7 wins or 3 losses; best-of-three plays three matches (looked up).
- **Sealed**: open a fixed number of packs, build from only those (looked up).
- **Jumpstart**: themed 20 card packs, two combined to make a deck (looked up from 2021 core set).
- **Best-of-one and best-of-three**: both for constructed and limited (looked up).
- **Bot Match**: play your own deck against an AI called Sparky that uses simple mono-colour starter decks, no rewards after the tutorial (looked up, search summary and forum posts, user opinion partly).
- **Other formats**: Brawl, Explorer, Alchemy, Timeless (memory; not found).
- **Ranked ladder**: monthly seasons with tiers (looked up that seasons are about monthly; tier names and counts memory).

**Economy and progression**
- **Free to play**: optional purchases for gems or gold (looked up).
- **Packs**: 8 cards: 1 mythic or rare, 2 uncommon, 5 common (looked up).
- **Wildcards**: swap for a card of the same rarity (looked up).
- **Vault**: extra fifth copies of commons and uncommons fill a meter that yields wildcards; extra rares and mythics convert to gems (looked up).
- **Daily quests**: worth 500 or 750 gold, up to 3 stored, one rerolled every 24 hours (looked up, search summary).
- **Daily wins**: rewards for up to 15 wins a day; the first 4 are the best (550 gold and 100 mastery XP), a full 15 adds up to 750 gold, 250 XP and 6 individual wildcards (looked up, search summary; older).
- **Mastery pass**: a battle pass of levels earned by XP (looked up: Mastery Pass exists).
- **No trading** between players (looked up).
- **Collection and deck builder**: filters by colour, type and cost, a curve chart, validity check (memory).
- **Starter decks and tutorial**: five colour starter decks and a tutorial against the AI (memory).

**Interface**
- **Board**: your side bottom, opponent top; battlefield rows for lands and creatures; hand fan; graveyard and library piles; life totals (memory).
- **Card view**: hover to read a large copy of the card (memory).
- **Targeting arrows**, stack list, phase ribbon and a pass button (memory).
- **Animations and sounds**: spell effects, damage numbers, creature attacks (memory).
- **Settings**: auto-tap, auto-yield, stops (memory).

## 3. Themes and features

- Fantasy duelling: five elements of colour identity (order, knowledge, death, fury, growth in our words).
- Our version: a PS1 low-poly card table with chunky cards, small creature models standing on the board.
- Tone: tactical and rule-heavy, with flavour on cards.
- Modes kept: bot duel, draft against bots, sealed, a two-deck constructed mode.
- Modes dropped: online ranked play and the live economy; progression is local.
- Features: a collection, a deck builder, a pack opener, a quest list.

## 4. Level layout and count

- There are no levels. The playing field is one table with fixed zones: library, hand, battlefield, graveyard, exile, stack for each side.
- Match structure: a single game (best-of-one), or three (best-of-three); a draft event is 3 to 9 matches (looked up 7 wins/3 losses; best-of-three 3 matches).
- Run length: about 10-20 minutes a game (memory).
- Progression: unlock cards from packs and quests; ladder tiers by monthly season (looked up).
- Rules for ours: 1 table scene, 5 colour decks as starters, 150-200 cards in our own set (we cannot copy any real card), 8 AI opponents each with a deck.
- Never copied: the actual card list, set names, artwork and story of any real set.

## 5. Everything with AI

The only AI is the opponent and the draft bots. A card's creature on the board follows the rules, not its own AI; creature behaviour is the combat rules in section 2.

Health class: a duelist has 20 life. Creatures range from 1 to about 8 toughness (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Bot Match opponent (Sparky) | Plays a fixed mono-colour deck, plays lands and creatures when it can, attacks when it judges safe, weak at stack tricks (looked up in part) | an AI duelist with a random `h_*`/`s_*` body at the table |
| E2 | Difficulty tiers | Not in the original (players asked for it, looked up); ours: easy, normal, hard varying search depth and mistake rate | data table |
| E3 | Mulligan logic | Keeps a hand with 2-5 lands and a playable spell; redraws otherwise | bot code |
| E4 | Land and curve play | Plays a land each turn; casts the most costly spell it can afford each turn | bot code |
| E5 | Attack decision | Attacks when the opponent has no good blockers or when it is ahead on life; holds back defenders | bot code |
| E6 | Block decision | Blocks to trade when it wins the trade, chump blocks only at lethal danger | bot code |
| E7 | Removal targeting | Targets the biggest threat or the creature with the best ability | bot code |
| E8 | Stack response | Responds with an instant when a card matches a simple rule (counter a big spell, protect a creature) | bot code |
| E9 | Combat trick use | Uses a pump or protection effect after blockers are declared | bot code |
| E10 | Aggro deck pattern | Low curve creatures, attacks every turn, burn to face | deck data |
| E11 | Control deck pattern | Holds removal and counters, wins late with a few large threats | deck data |
| E12 | Midrange pattern | Balanced creatures and removal, curves out | deck data |
| E13 | Ramp pattern | Extra mana early, a few huge creatures | deck data |
| E14 | Tempo pattern | Cheap creatures plus bounce and tap effects | deck data |
| E15 | Combo pattern | Assembles a two or three card win; AI plays it in order | deck data |
| E16 | Draft bots | Pick by colour and card rating; settle into two colours after about 5 picks (memory) | bot code with a rating table |
| E17 | Sealed and draft deck building by AI | Chooses 40 cards: 17 lands, 23 spells around two colours (memory) | bot code |
| E18 | Rules engine arbiter | Applies the rules, orders triggers, asks for choices | engine code |
| E19 | Tutorial guide | Walks a new player through a game with prompts (memory) | text script |

No creatures with their own AI outside the rules exist. Creatures on cards are pieces of data; each needs a model on the table:

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| C1 | Small ground creature (stats 1/1 to 3/3) | Plays by combat rules | [`goblin`, `rat`, `imp`, `crab`] |
| C2 | Large ground creature (5/5 and up) | Same rules, high cost | [`armoured_ogre`, `stone_golem`, `yeti`] |
| C3 | Flying creature | Only blocked by flying or reach | [`bat`, `ghost`, `wraith`, `jellyfish`] |
| C4 | Undead or spirit | Often returns from the graveyard | [`skeleton_warrior`, `haunted_armour`] |
| C5 | Beast | Pumped by growth effects | [`wolf`, `boar`, `giant_beetle`] |
| C6 | Dragon-like top threat | Flying, high cost | [`wyrm`, `dragon_red` (use only as a prop)] |
| C7 | Elemental | Built of one colour of effect | [`fire_sprite`, `ice_elemental`] |
| C8 | Construct | Artifact creature | [`robot_guard`, `mech_walker`] |

## 6. Goals and achievements

- Goal: bring the AI duelist to 0 life, win events, build a stronger collection. Lose: your life reaches 0, you draw from an empty deck, or you concede.
- Achievements (our own words): win a first duel; win with each colour; win a three-game match; win without casting a creature; win by an empty deck; win with a 20 card hand-size trick; deal 20 in one turn; block and kill a larger creature; win at 1 life; open 10 packs; build a legal deck; finish a draft with 7 wins; finish a sealed event; win with a two-colour deck; use a counter effect on the first turn it could; win against each AI opponent; collect every common of one colour; craft a rare with wildcards; finish all daily quests of a day; win 15 duels in one day.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, "Magic", "Arena", "The Gathering", logo | "Duel of Hands" (title data) |
| Planeswalker, mana, the five colour names, wildcards, mythic, vault, gems, mastery pass, Sparky | "Wanderer", "spark", five paths (order, knowledge, death, fury, growth), "tokens", "legendary", "stash", "crystals", "season pass", "Pip" the bot |
| The five mana symbols and card frame layout | Our own symbols and frame art (2D drawing) |
| Every real card, set, character, plane and story | Our own card list built from building blocks (section 9) |
| Real keyword names with a trademark feel | Generic words kept (flying, haste); others renamed |
| Pack and card art | Our PS1 pictures |
| Music, voices, sounds | Our own |

Not-allowed list for a building agent: no real card names, art or text; no real set or plane; no five-colour mana symbols; no original logo; no real card list or tournament deck list.

Card effects as building-block kinds (our own list to compose cards from): deal damage to a target; destroy a target; draw cards; discard cards; gain life; lose life; put a counter on a creature; give +n/+n until end of turn; give a keyword until end of turn; create a token creature; return a card from graveyard to hand; return a permanent to hand; tap or untap a target; counter a spell; look at the top n cards and take one; search the library for a land; sacrifice a permanent as a cost; add extra mana; attach to a permanent for a stat bonus; trigger on entering play; trigger on dying; trigger at the start of the turn; static bonus to all your creatures; prevent damage; copy a spell. These are effect kinds, not a card list.

## 8. Match against what we already have

Base: no base fits. The block sandbox is real time, first person, with cursor-only inventory screens as its only cursor play. Both bases run at 60 steps a second with no turns. No card, deck, zone or stack exists. Mechanics are mostly new code.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Life 20 and hand 7 | 20 health | 15 | New duel state |
| M2 Deck of 60, copy limit | none | 0 | New |
| M3 Mulligan and hand smoothing | none | 0 | New |
| M4 Turn phases | none | 0 | New turn machine |
| M5 Land drop | none | 0 | New |
| M6 Mana pool and costs | none | 0 | New |
| M7 Five colours | none | 0 | Data |
| M8 Card types | sandbox items.json | 10 | New card data |
| M9 Sorcery vs instant speed | none | 0 | New |
| M10 The stack | none | 0 | New |
| M11 Priority passing | none | 0 | New |
| M12 Combat steps | melee | 5 | New |
| M13 Damage and death | health and hit | 15 | New |
| M14 Summoning sickness | none | 0 | New |
| M15 Hand limit | none | 0 | New |
| M16 Win and loss checks | win event | 15 | New |
| M17 Keyword abilities | none | 0 | New |
| M18 Counters and tokens | none | 0 | New |
| M19 Planeswalker loyalty | none | 0 | New |
| M20 Equipment and auras | none | 0 | New |
| M21 Triggered and static abilities | none | 0 | New |
| M22 Rules engine | none | 0 | New |
| M23 Standard and Historic style formats | none | 0 | Rules data |
| M24 Booster draft | none | 0 | New |
| M25 Sealed and Jumpstart | none | 0 | New |
| M26 Bot match | sandbox bot (other genre) | 5 | New |
| M27 Ranked ladder | achievements | 10 | New |
| M28 Packs and rarity | chest loot | 20 | New pack opener |
| M29 Wildcards and vault | none | 0 | New |
| M30 Daily quests and wins | achievements | 25 | New |
| M31 Season pass | none | 0 | New |
| M32 Collection and deck builder | crafting grid, bag screen | 25 | New screen |
| M33 Board and hand UI | sandbox screens, cursor stack | 20 | New |
| M34 Card view on hover | item icons | 15 | New |
| M35 Targeting arrows | none | 0 | New |
| M36 Spell animation and sound | `magic_cast`, `_puff` | 30 | Extend |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Bot opponent | sandbox bot | 5 | New |
| E2 Difficulty tiers | none | 0 | New |
| E3 Mulligan logic | none | 0 | New |
| E4 Land and curve play | none | 0 | New |
| E5 Attack decision | none | 0 | New |
| E6 Block decision | none | 0 | New |
| E7 Removal targeting | none | 0 | New |
| E8 Stack response | none | 0 | New |
| E9 Trick use | none | 0 | New |
| E10 Aggro deck pattern | none | 0 | Deck data |
| E11 Control deck | none | 0 | Deck data |
| E12 Midrange | none | 0 | Deck data |
| E13 Ramp | none | 0 | Deck data |
| E14 Tempo | none | 0 | Deck data |
| E15 Combo | none | 0 | Deck data |
| E16 Draft bots | none | 0 | New |
| E17 AI deck builder | none | 0 | New |
| E18 Rules arbiter | none | 0 | New |
| E19 Tutorial | menus text | 20 | Text script |
| C1-C8 Creature models | `goblin` `rat` `imp` `armoured_ogre` `stone_golem` `bat` `ghost` `skeleton_warrior` `wolf` `wyrm` `fire_sprite` `robot_guard` | 85 | Reuse as board pieces; they stand and swing only (no clips beyond idle) |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Table scene | fixed level | 40 | One scene with props |
| F2 Zone layout | none | 0 | New |
| F3 Card frame art and symbols | 2D drawing (rects, marks, icons) | 40 | New drawing |
| F4 Our card set (150-200) | items.json | 10 | Write data |
| F5 Five starter decks | recipes data | 10 | Data |
| F6 AI opponent bodies | people bodies 53 | 90 | Reuse |
| F7 Creature models | see C1-C8 | 85 | Reuse |
| F8 Pack opening scene | chest | 30 | New |
| F9 PS1 look | renderer | 100 | Already |
| F10 Text drawing for card text | FreeType text | 60 | Small card sizes at 276 x 191 are a risk |
| F11 Sounds | `magic_cast`, `ui`, `hit light` | 55 | Add |
| F12 Save of collection | sandbox save | 40 | New file |
| F13 Menu | main menu | 35 | Extend |

Counts: mechanics 36 + AI 20 + features 13 = 69 rows; at 80 or more: 4 of 69 (6%): C1-C8 row, F6, F7, F9.

## 9. To build (everything under 80)

**Code**
1. Duel core: deck, hand, draw, zones, land drop, mana, turn phases, stack, priority, combat, damage, win and loss (M1-M16, M22).
2. Effect and keyword interpreter for the building blocks, with triggers, counters, tokens, attachments and loyalty (M17-M21, M35, section 7 list).
3. Opponent AI: mulligan, curve play, attack and block, targeting, stack response, difficulty tiers, deck archetypes (E1-E15, E18).
4. Collection layer: pack opening, wildcards, vault, quests, deck builder and validity, save (M28-M32, F4, F5, F12).
5. Limited modes: draft with bots and AI deck builder, sealed, Jumpstart (M24, M25, E16, E17).
6. Interface: board and hand layout, hover card view, phase ribbon, pass and stop, targeting arrows (M33-M35, F2, F3, F10).
7. Ladder and season pass (M27, M31).

**Model / art**
- 5 card back and frame styles, a table scene with 6 zones, 150-200 card pictures at tiny size, a pack, a deck box.
- picture wanted: the duel table at 276 x 191 with a hand of five cards, two battlefield rows and a life counter, to check readability.
- Sounds: card draw, play, tap, resolve, damage, win.

## 10. Not verified

- Looked up: Wikipedia Arena article (formats, economy, rarity per pack, wildcards, vault, Mastery Pass, no trading, release dates, hand smoothing, rules engine, opponent reaction limits); Wikipedia Magic rules article (20 life, 7 card hand, 60 card minimum, turn steps, card types, five colours, stack, combat damage, evergreen keywords named); search summaries (Bot Match and Sparky behaviour and limits, daily quest and daily win rewards, monthly seasons, evergreen count).
- Still from memory: Brawl life 25, mulligan rule, summoning sickness, hand limit 7, priority, poison, counters, loyalty, UI details, board layout, timers, tier names, all AI bot behaviours (the original does not publish them; ours are our design), draft bot rules, Explorer, Alchemy, Timeless.
- Our project: only `WHAT_WE_HAVE.md` read.
- Doubt: the second search for evergreen keywords did not confirm each keyword in my list.
- Doubt: reset times and reward sizes differ across sources and years.
- Owner call: the game is turn based and cursor-driven; this is a new base, not an addition to either current one.
