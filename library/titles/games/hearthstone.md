# Breakdown: Hearthstone (2014, one human against an AI opponent; ranked/casual duel and solo adventure style)

Facts looked up on Wikipedia and the hearthstone.wiki.gg pages Gameplay, Battle, Keywords, Hero Power and Secret, plus web-search summaries for Arena; the rest is marked "(memory)".
Our side comes from `library/titles/WHAT_WE_HAVE.md`; no project code was opened. The card list is never recorded: only kinds of building blocks.

## 1. Core idea

Two heroes, each with 30 health, take turns playing cards from a 30-card deck by spending mana that grows by one a turn up to ten. Cards are creatures that sit on a board and attack, one-shot spells, and weapons. You win by bringing the other hero to zero. The loop is "draw, spend all your mana well, trade creatures, press face". What cannot be removed: the growing mana, a deck and a hand drawn from it, creatures that stay on a board and trade damage, a hero with health, and a rule keyword set that lets card effects stack in surprising ways.

## 2. Mechanics

### Camera and view
- Fixed top-down table view of a board, two heroes (one each side), two rows of creatures, a hand fan at the bottom, mana crystals bottom right, deck stacks side. Mouse only: pick up a card, drop it on the board or on a target; click a creature then a target to attack (memory).

### Setup and turn
- **Deck**: 30 cards, at most 2 copies of a card and 1 of a top-rarity card (search summary of the wiki).
- **Hero**: 30 health; zero loses. If both reach zero together it is a tie; the game also ties at the start of turn 90.
- **Opening**: a coin toss picks who goes first. The first player is offered 3 random cards, the second 4; each card may be kept or replaced (mulligan). The second player also gets a free "coin" card worth one extra mana for a turn.
- **Mana**: 1 crystal on the first turn, +1 each turn, max 10. Mana refills at the turn start; unspent mana is lost.
- **Draw**: 1 card per turn. Hand limit 10; a drawn card with a full hand is shown and destroyed.
- **Fatigue**: an empty deck does not lose the game; each empty draw deals damage, first 1, then one more each time.
- **Turn timer**: 75 seconds plus a short buffer; a fuse shows in the last ~20 s. A turn passed with no action leaves only about 7 s next turn.
- **Board limit**: 7 creatures per side (search summary).

### Card types
- **Creature**: costs mana, has attack and health; cannot attack the turn it arrives unless it has a keyword for it; each attacks once a turn; attacking a creature means both hit each other at once.
- **Spell**: one-time effect then gone.
- **Weapon**: gives the hero an attack value for a number of uses; a hero can attack only with attack above 0 (the hero takes the target's damage back).
- **Hero card**: replaces the hero, adds armour and a new power.
- **Location**: a permanent with a few uses (Wikipedia names the type; numbers not looked up).
- **Hero power**: one use a turn; usually 2 mana, 1 for one class; each of 11 classes has its own.
- **Secret**: a hidden spell that fires on the opponent's turn when its trigger happens; at most 5 at once, no duplicates, resolved in the order played.

### Keyword rules
- **Taunt**: enemies must hit it first. **Charge**: attacks at once. **Rush**: attacks creatures at once, not heroes. **Stealth**: cannot be targeted until it attacks. **Divine shield**: first damage blocked, shield gone. **Windfury**: two attacks a turn. **Freeze**: skips its next attack chance. **Poisonous**: kills anything it damages. **Lifesteal**: damage dealt heals the owner hero. **Silence**: removes text and effects. **Spell damage**: spells deal more. 
- **Triggers**: battlecry (when played from hand), deathrattle (when destroyed). **Overload**: locks mana next turn. **Combo**: extra effect if another card was played this turn. **Echo**: a copy returns to hand for this turn. **Discover**: pick 1 of 3 random class cards.

### Game modes
- **Constructed duel** (Standard and Wild formats, ranked and casual): build a deck from your collection.
- **Arena**: draft 30 cards in 30 picks of 3 choices; the classic run ends at 12 wins or 3 losses; newer versions use shorter runs (search summary; sources disagree).
- **Solo adventures**: scripted AI opponents with fixed decks and special hero rules (Wikipedia).
- **Battlegrounds**: an 8-player auto-battler added Nov 2019 (Wikipedia). Not carried: skipped.
- **Tavern brawl, Mercenaries and others**: not carried.

### Economy and saving
- Packs of random cards bought with gold or money; dust from crafting (memory). We drop all purchase and pack systems: the collection is given.
- Collection, decks and ranks saved on the account (memory).

## 3. Themes and features

- A warm fantasy tavern table, a board game feel with cheerful interaction on cards, board props that react to clicks (memory).
- Eleven classes (Wikipedia, wiki): each a hero with its own power and card flavour. We write our own set of classes with our own names.
- Modes: duel, draft run, solo adventure with scripted bosses.
- Voice lines and card sounds per card (memory): replaced by our `sounds.json` ids and new lines.

## 4. Level layout and count

- One board, no maps. Layout rules: 7 creature slots per side, hero portrait each side, hero power button, weapon slot, mana row of 10, hand up to 10.
- Match length: about 6-12 turns each, 10-20 minutes (memory); hard cap at turn 90.
- Solo adventure (our version): 3 wings of 8 scripted AI opponents = 24 fights, ending in a boss with a custom rule. Progression gate: win the opponent to open the next; one new rule per wing.
- Arena (our version): one draft of 30 picks, then runs against AI decks.
- Never copied: the real adventure lineups, boss names and their hero powers; ours are generated from rule kinds.

## 5. Everything with AI

The opponent is AI (and in Arena and solo play every other seat). Cards are described by effect kinds, not a list.

### Opponent AI: how a bot must play a turn
1. Mulligan: keep cards cheap enough to play by turn 3 or 4; replace the rest.
2. Start of turn: see the mana; list playable cards, attacks and hero power.
3. Plan the turn by simple scoring: first, if lethal on the hero is available (total attack of unattacked creatures and weapon vs hero health), do it.
4. Else choose the line that uses the most mana, with spells kept for good trades.
5. Attack: take cheap, even trades; remove taunts first if forced; never attack into a creature that kills it for free.
6. Keep health in mind: if the hero is low, hold back blockers and play taunts.
7. End turn within the timer (hold a cap of about 5 s of thinking per turn).
Difficulty levels change look-ahead depth only (memory).

### Creatures and opponents by pattern
| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Opponent hero (11 classes) | Same turn rules as the player; 30 health; one hero power at 2 mana (1 for one class) | New heroes, e.g. "guild" archetypes: new model from `s_*`/`h_*` bodies (not any streamer preset) |
| A2 | Solo adventure bosses | Fixed deck, extra health/armour or a rule that changes mana or power; scripted lines | Boss = bigger health and one of our rule kinds; reuse `armoured_ogre`, `stone_golem`, `spider_queen` as portraits |
| A3 | Vanilla creature | Attack, health, no text | Plain token creature shapes: `slime`, `goat`, `crab`, `rat` |
| A4 | Taunt creature | Must be attacked first | `stone_golem`, `snapping_clam` (guard bodies) |
| A5 | Charge / rush creature | Attacks the turn it arrives (rush: creatures only) | `wolf`, `scorpion` (fast bodies) |
| A6 | Stealth creature | Untargetable until it attacks | `ghost`, `shadow_hound` |
| A7 | Divine-shield creature | Blocks the first hit | `haunted_armour`, `knight_enemy` |
| A8 | Windfury creature | Two attacks a turn | `wasp_swarm`, `bat` |
| A9 | Poisonous creature | Kills what it damages | `spider`, `snake` |
| A10 | Lifesteal creature | Damage heals owner hero | `carnivorous_plant`, `jellyfish` |
| A11 | Battlecry creature | Effect when played (damage, draw, buff, summon, heal) | `goblin`, `imp` |
| A12 | Deathrattle creature | Effect when destroyed | `mushroom_walker`, `spore_puff` |
| A13 | Summoner creature | Adds extra bodies to the board (limit 7) | `sand_worm`, `wasp_swarm` |
| A14 | Aura/buff creature | Raises neighbours' stats while it lives | `floating_eye`, `gargoyle` |
| A15 | Freeze creature | Skips the target's next attack | `ice_elemental`, `yeti` |
| A16 | Silence creature | Strips a creature's text | `wraith`, `fire_sprite` |
| A17 | Spell damage/spell cards | One-shot damage, heal, draw, transform | Spell icons only (`magic_staff`, `scroll`) |
| A18 | Weapon cards | Hero attack with limited uses | `sword`, `wooden_club`, `knife` |
| A19 | Secrets | Hidden trigger on opponent turn, max 5 | Face-down trap tokens, `spike_trap` |
| A20 | Overload / combo / echo / discover | Mana lock next turn / extra effect after another card / return to hand / pick one of three | Rule icons only |
| A21 | Hero cards, locations | Swap hero, permanent with uses | `treasure_pedestal`, `altar` |
| A22 | Arena AI opponents | Decks drafted from the same picks rule; harder with more wins (memory) | Same rule, our decks |
| A23 | Mercenary/auto-battler rivals | not carried | skip |

No walking creatures move on the board in the base game: all creature "AI" is the turn planner above (targeting priorities: remove the largest threat that can be killed for even trade, push damage when lethal in two turns, trade into hero when behind). Count: 23 rows (A1-A22 used).

## 6. Goals and achievements

Goal: reduce the enemy hero to 0 before yours. Lose at 0 health; tie if both fall or on turn 90. Solo goal: clear all wings. Arena goal: most wins before a set loss count.

Achievement kinds:
1. Win a first game.
2. Win with each hero class.
3. Win with an empty hand.
4. Win on turn 6 or earlier.
5. Win at 1 health.
6. Win the turn before fatigue starts.
7. Trade a small creature into a big one.
8. Fill the board with 7 creatures.
9. Survive a fatigue draw and win.
10. Win through a secret trigger.
11. Win with a weapon-only hero.
12. Make a deck with all cheap cards and win.
13. Clear the first wing of the solo run.
14. Clear all wings.
15. Draft a full Arena deck.
16. Win five Arena games in one run.
17. Win ten games in a row.
18. Win a game using all ten mana crystals three turns running.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Hearthstone", "Warcraft", "Blizzard" | A new name and universe; genre font from the record (`library/prompts.json`) |
| All card names, art, text and the full card list | Our own cards generated from effect kinds (section 5 patterns); no card copied |
| The 11 classes with names, heroes and hero powers | Our own classes and powers written as kinds: ping, heal, armour, summon, draw, reveal |
| The coin, mana crystals, board design, card back | Our own "token" shapes and board look |
| Solo adventure bosses, quests, story, voices | New bosses from rule kinds; no story |
| Music, sounds, tavern setting | New loops; reuse `sounds.json` ids (coin, chest, hit, door) |
| Pack and gold shop, dust crafting, ranked ladder names | Dropped; collection is given |
| Keyword spellings that are trademark-like ("Divine Shield", "Battlecry", "Deathrattle", "Discover") | Generic: "shield", "on-play", "on-death", "choose one of three" |

Not-allowed list for a building agent:
- the name Hearthstone, Warcraft, any character, class, hero or boss name, any card name or effect text;
- the card list, drop tables, exact class powers, adventure lineups, art and music;
- do not copy any keyword name that is trademark-like; use our generic words.

## 8. Match against what we already have

Base: neither base fits. It is a 2D, turn-based, cursor-driven card game; WHAT_WE_HAVE section 6 says card, board, strategy and puzzle games score low everywhere. The card-game skill is design guidance only and is not a built feature.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Deck, draw, hand, shuffle | seeded random (`worldgen.cpp`) | 15 | Data deck, seeded shuffle |
| M2 Mana growth and spending | none | 5 | Counter +1 a turn to 10 |
| M3 Turn order and timer | real-time 60 steps; no turn clock | 5 | Turn state machine, 75 s timer |
| M4 Creature board and attacks (trade) | melee damage in `survival.cpp`, but real time | 10 | New rule code |
| M5 Hero health, win, tie | player health 20 hearts (`survival.cpp`) | 25 | Health 30 for two heroes |
| M6 Fatigue | hunger damage ramp (`survival.cpp`) | 20 | Counter that grows by 1 |
| M7 Hand limit, board limit | inventory slots (`sandbox.cpp`) | 15 | Cap checks |
| M8 Card types (creature, spell, weapon, hero, location) | items.json kinds | 10 | New card data |
| M9 Keywords (taunt, charge, rush, shield, wind, poison, lifesteal, freeze, silence...) | none | 0 | Effect interpreter with keyword flags |
| M10 Triggers (on-play, on-death, aura) | none | 0 | Trigger stack |
| M11 Hero power | none | 0 | One button per hero |
| M12 Secrets | none | 0 | Face-down trigger list |
| M13 Mulligan | none | 0 | Pick-to-replace screen |
| M14 Cursor card play (drag, click target) | sandbox cursor stack (`hud.cpp`, `crafting.cpp click`) | 30 | Drag cards; target pick new |
| M15 Collection, deck builder | bag + crafting grid screens | 15 | New cursor screens |
| M16 Draft (Arena) | none | 5 | 30 picks of 3 |
| M17 Pause | pause menu in both bases | 80 | Works |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Opponent turn planner | sandbox bot goal loop (`sandbox_bot.cpp _plan`) is real time | 10 | Planner rewritten for turns |
| A2 Solo bosses | boss code in `creatures.cpp _boss` is real time | 5 | Rule changes on the opponent |
| A3-A16 Creature keyword kinds | creature AI traits (`creatures.json`) are real-time traits | 5 | Card keyword data; models exist for portraits |
| A17-A21 Spells, weapons, secrets, hero cards | `items.json` items | 5 | Card data |
| A22 Arena opponents | none | 0 | Decks from draft rule |
| Portrait models (golem, ogre, wolf, ghost, spider...) | finished models in WHAT_WE_HAVE | 85 | Show on cards; static motion sets only |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Board screen with hero and slots | 2D rectangles, panels (`hud.cpp`) | 25 | Draw board |
| F2 Card drawing and text | FreeType text, panels, pictures | 40 | Card frame art + text |
| F3 Solo wings (24 fights) | `next` chain of records | 25 | Chain of match setups |
| F4 Mode menu (duel, draft, solo) | main menu NEW GAME/CONTINUE only | 20 | Add three entries |
| F5 TV picture fit | 276 x 191 picture | 45 | Small cards must read at this size; 7 slots across about 276 px is tight |
| F6 Sound and music | 54 sounds, two loops | 65 | Reuse |
| F7 Achievements | `achievements.cpp` data lists, new counters need code | 50 | New stats |
| F8 Save of collection, decks, run | sandbox save only | 20 | New file |
| F9 Auto-player | bots know no card game | 0 | Same planner as the opponent |
| F10 Animations (card fly, attack lunge) | actor clips, no UI animation | 15 | 2D tweens |

Counts: mechanics 17 + AI 6 + features 10 = 33 rows. At 80 or more: 2 of 33 (6%): M17 pause, the portrait-models row.

## 9. To build (everything under 80)

### Code
1. Turn-based card base (deck, hand, mana, turns, board, trades, hero health, fatigue, win): lifts M1-M8, M17 (to about 80), F1, F3.
2. Effect interpreter with keywords and triggers: M9, M10, M11, M12, A3-A21.
3. Opponent planner and mulligan: A1, A2, F9, M13.
4. Cursor card play and screens: M14, M15, F2, F4.
5. Draft mode, saves, achievements: M16, A22, F7, F8.
6. 2D card animation: F10.

### Model / art
- Card frame, mana crystal, board, hero portrait frames, creature portraits (reuse list above), card back: F1, F2, F5.
- picture wanted: a mock of the 276 x 191 screen with the board, a hand of 5 and the mana row, to settle that cards stay readable.
- Music: one new original loop.

## 10. Not verified

- Looked up: Wikipedia (2014 launch, 30-card decks, mana 1 to 10, card types, 11 classes, modes, Battlegrounds Nov 2019); hearthstone.wiki.gg Gameplay and Battle (30 health, 1 draw, hand 10, mulligan 3/4 and coin, fatigue, 75 s timer, tie at turn 90), Keywords, Hero Power (2 mana, 1 for one class, 11 classes), Secret (max 5, no duplicates); search summaries for 2 copies/1 top-rarity, board 7, Arena 30 picks of 3 and the disagreement on win/loss caps (12/3 vs 5/2).
- Still from memory: mouse interaction detail, AI mulligan and difficulty, match length, collection saving, location use counts, weapon durability numbers, first-attack summoning rule details, thinking time cap (our choice), Arena AI strength, voice/sound usage.
- The solo adventure scripts were not looked up.
- Scores are from WHAT_WE_HAVE only; no project code was opened. The "portrait models" row counted as 80+ is a model score, not a mechanic.
