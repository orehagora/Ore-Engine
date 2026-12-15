# Breakdown: Monster Train (2020, single player; the base game's roguelike deckbuilder run, not the sequel)

Facts looked up on Wikipedia (floors, summon rule, release and ports) and in web-search summaries of the Monster Train guides, a community glossary and the game's community wiki (the wiki itself refused a direct read, so only search summaries were used). Many hits were for the sequel; only base-game statements were kept. Everything else is marked "(memory)", and the card list is never recorded: only kinds of building blocks.
Our side comes from `library/titles/WHAT_WE_HAVE.md`; no project code was opened.

## 1. Core idea

A tower defence played with cards. A train has three floors for your units and a top room that holds a fire you must keep alive (the "pyre"). Each battle, waves of enemies enter at the bottom and climb one floor at the end of every turn; if they reach the top they hit the pyre, and when its health is gone the run ends. On your turn you spend a small pool of energy ("ember") to play unit cards onto floors and spell cards onto anything. Units on a floor then fight whatever enemy is on the same floor. Between battles a run map gives a card pick, a unit upgrade, shops and events, so the deck grows into a combination of two chosen card families. What cannot be removed: floors as lanes the enemies must climb, cards played from a hand with a small energy budget, a shared fire with a health pool, enemy waves with telegraphed targets, champions that you upgrade, and a branching run with a boss at the end.

## 2. Mechanics

### Camera and view
- **Fixed side view of a train cut open**: three floors stacked, the pyre room on top, enemies entering from the left at the bottom (Wikipedia: 4 floors, summon only on the first 3). Cursor only.
- **Hand fan** along the bottom, draw pile and discard pile icons at the corners, ember counter near the hand, the enemy "intent" icons above each enemy (memory).
- **Floor selector**: click a floor to choose where a unit goes; drag a spell onto a target (memory).

### Turn structure
- **Player phase**: draw a hand, spend ember on cards, then end the turn.
- **Combat phase**: each floor resolves in order, bottom to top (memory): your units attack the front enemy, then enemy units attack the front unit; effects that trigger on "attack" happen here.
- **Enemy phase**: enemies climb one floor (unless rooted) and a new wave spawns on the bottom floor if one is due (search summary: waves enter at the bottom and ascend one floor per turn).
- **Pyre attack**: an enemy reaching the pyre room hits it at once; the pyre then strikes all enemies for its own damage (search summary).
- **Draw**: 5 cards a turn at the start of a run (search summary); a reshuffle of the discard pile when the draw pile is empty; hand limit about 10 (memory).
- **Ember**: 3 per turn at the start (search summary), upgradable; unspent ember is lost (memory).
- **Capacity**: each floor holds a limited unit size, 5 at the start (search summary) and upgradable; a unit has a size number.
- **Ordering**: units attack in a left-to-right order on each floor (memory).

### Cards and effects (as kinds)
- **Unit card**: costs ember, has size, attack and health, placed on one floor.
- **Spell card**: one-time effect, then gone or kept (see Holdover and Consume).
- **Champion**: your one named unit per run, drawn on the first turn, upgradeable twice or three times along a tree with several paths (search summary: multiple upgrade paths, hybrids).
- **Banner unit**: a rule that guarantees you draw one specific kind on turn one (search summary: "priority draw").
- **Equipment (room cards)**: a permanent bonus on a floor (memory).
- **Artifacts**: run-wide passive items from the map (search summary: rewards include artifacts).
- **Card upgrades**: "unit upgrades" (a stat or ability added) and "spell upgrades", bought at a forge or the shop (search summary).
- **Card effect kinds** (kinds only): damage to a target; damage to a floor; damage to all; heal; add armor; add attack; add health; draw; gain ember; freeze (apply frostbite); remove an enemy buff; move a unit to another floor; copy a unit; summon a token unit; discard; buff all units on a floor; buff a card in hand; return to hand; kill a friendly unit for power; trigger an effect when a unit dies; trigger at each turn start; trigger when played; trigger when an enemy enters a floor; trigger on hit.
- **Card flow keywords**: holdover (stays in hand at turn end), consume (removed for the rest of the battle), purge (removed for the run), etc. (memory).
- **Unit triggers**: on summon, on death, on attack, on turn start, on combat start, extinguish (trigger when the unit dies by dying) (memory).

### Status effects (only those confirmed by search summaries are numbered)
- **Armor**: damage hits armor first; each point blocks one point of damage and is removed (search summary).
- **Frostbite**: at the end of a combat turn the unit takes damage equal to its stacks, then loses one stack (search summary).
- **Burnout**: a countdown that ticks every turn; at zero the unit leaves (search summary: "counts down every turn").
- **Multistrike**: attacks an extra time each turn (search summary).
- **Sweep**: attacks every enemy unit (search summary).
- **Trample**: damage left over after killing the front enemy hits the next one (search summary).
- **Rage**: attack grows at each of its triggers (name confirmed; numbers memory).
- **Regen**: heals each turn (memory).
- **Spikes**: damages whoever hits the unit (memory).
- **Dazed, quick, heartless, fragile, rooted (an enemy that does not climb), endless (returns), soul, lifesteal, reform** and similar: names from memory; the rules are taken as "do what the name says".
- **Stacking**: numerical statuses add up and decay by a fixed rule each turn (memory).

### Run structure and economy
- **Choose two clans** at the start: a primary and a secondary card family (search summary). Several clans exist (5 in the base game, 2 more added later: memory/search summary) and some are locked at first.
- **Branching run map** of battles with rewards: gold, card drafts, unit drafts, artifacts (search summary); other nodes: merchants (upgrades and card removal), special events, a forge to upgrade the champion (search summary: "Dark Forge").
- **Trials**: optional modifiers before many non-boss battles that make a fight harder for a better reward (search summary).
- **Deck**: starts small with starter cards and your champion; thinning weak starters improves draws (search summary).
- **Pyre health**: a shared pool that is not restored between battles; restored only by certain cards, artifacts, event nodes and "pyre remains" (heals 20 (search summary)); starting value 50 (memory, not confirmed); the pyre gains health and damage after each main boss (search summary).
- **Bosses**: a boss ends each stage of the run; defeating the last ends the run in victory (memory).
- **Difficulty ranks ("covenant")**: up to rank 25, each rank unlocked by winning the previous (search summary of a community page); each adds one rule that makes later runs harder (memory).
- **Meta progress**: unlocking clans, champions, cards and artifacts through play; ranks per clan (memory).
- **Daily and custom runs**: daily challenge with a fixed seed, weekly challenge (memory).
- **Saving**: a run is saved at each map step so it can be resumed (memory).

## 3. Themes and features

- Tone: a dark-fantasy-meets-comic infernal setting: fiery railway through a hell that froze over; your faction fights holy forces (memory). Our version: a night train through a frozen mountain, defending a hearth-fire (our own names).
- Places: the train floors only; an enemy line enters from outside. Map nodes and event rooms are separate flat screens (memory).
- Modes: standard run, ranked difficulty tiers, daily challenge, custom run with chosen parameters (memory).
- Clans (kinds only): a family that is about direct damage, a family that is about armor and defence, a family that is about summoning swarms, a family that is about freezing, a family that is about growing power. Written as five of our own families.
- Platforms: Windows 2020, console and mobile ports later (Wikipedia). We keep one PC mode.

## 4. Level layout and count

- One battlefield: 3 floors plus the pyre room; each floor has the same capacity; enemies enter at the bottom and climb.
- Run length (memory): about 8 battles divided into stages, with a boss at the end of each of the first stages and a final boss; a run takes 1 to 1.5 hours.
- Map: a branching path with a choice of next node (search summary); the node kinds: battle, boss, shop, upgrade forge, event, reward chest, rest (memory).
- Waves: a battle has several enemy waves arriving on set turns (memory); a boss battle has the boss on its floor with escorts.
- Our version: 12 map steps of 3 stages, 8 normal battles, 2 mid bosses, 1 final boss, 2 shops, 2 events, 2 forges per run; 3 clans per family choice; 20 enemy patterns; 5 families of cards; 3 difficulty ranks first, up to 10.
- Progression gates: win a run to unlock the next rank; clear a clan once to unlock its champion variant; the first win unlocks the harder boss.
- Never copied: the actual clan names, champions, cards, enemies, bosses, map events, story, art; ours are new.

## 5. Everything with AI

Enemy AI is a fixed script: it climbs one floor a turn, attacks the front unit on its floor, and uses its special at set times. No enemy chooses a target other than "the front unit" or a rule on its card. The player's units follow the same rules, so the same code runs both sides. Numbers for original enemies are from memory, as no source read gave an enemy table.

### Enemy behaviour patterns (mostly from memory; numbers are what the pattern is, not exact values)
| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Basic melee attacker (first waves) | Enters bottom floor, climbs one floor a turn, hits the front unit for a fixed number; light health | `goblin` (hunched goblin with a stick) |
| E2 | Armored attacker | Starts with armor points that must be removed first; slower damage | `haunted_armour` (empty suit of plate) |
| E3 | Multistrike attacker | Hits two or more times a turn | `wasp_swarm` |
| E4 | Sweep attacker | Attacks every unit on its floor | `scorpion` |
| E5 | Trampling brute | Its overflow damage hits the next unit | `boar` (heavy tusked pig) |
| E6 | Spiked enemy | Damages anyone who hits it | `cactus_creature` |
| E7 | Regenerating enemy | Heals a fixed number each turn | `slime` |
| E8 | Buffer of allies | At turn start gives other enemies +attack or +armor on its floor | `fire_sprite` |
| E9 | Healer of allies | Heals the lowest-health friend each turn | `mushroom_walker` |
| E10 | Debuffer of your units | Applies frostbite, dazed or a similar status to your front unit when it attacks | `ice_elemental` |
| E11 | Summoner | Spawns extra enemy units on its floor at set turns (limit by floor capacity) | `sand_worm` |
| E12 | Rooted enemy | Does not climb; sits on a floor and shoots the front unit | `turret` |
| E13 | Fast climber | Moves two floors a turn | `bat` |
| E14 | Floor jumper | When it arrives on a floor, leaps to a random other floor | `imp` |
| E15 | Revenant (returns) | After death returns once with less health, or when a specific friend still lives | `ghost` |
| E16 | Splitter | On death creates two smaller units | `jellyfish` |
| E17 | Pyre-breaker | Ignores units and goes straight to the pyre if the floor is empty; hits it for double | `gargoyle` |
| E18 | Assassin | Hits the back unit of a floor instead of the front | `shadow_hound` |
| E19 | Shielded guard | Gains armor when an ally dies on its floor | `knight_enemy` |
| E20 | Bomber | Counts down, then deals damage to a whole floor when it dies | `hover_mine` |
| E21 | Thief or drainer | Takes ember or a card when it attacks | `rat` |
| E22 | Hex-caster | Adds a junk card to your discard pile when it acts | `wraith` |
| E23 | Charger (elite) | Windup: skips one turn, then hits for triple | `orc_brute` |
| E24 | Last-wave "pack" | Several of one kind enter together | `wolf` |

### Bosses
| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | First-stage boss | One strong unit on the middle floor with an escort; applies a status each turn; has a phase when halved | `stone_golem` (hulking slab giant) |
| B2 | Second-stage boss | Occupies two floors (huge size), attacks both; summons adds when hurt | `spider_queen` |
| B3 | Final boss | Two forms: the first form with a shield and a sweep, the second after death with a faster climb and a pyre-strike | `wyrm` then `dragon_red` |
| B4 | Boss "challenge" modifiers | Rank rules: enemies start with armor, bosses have extra phases, more waves | Rank list (data) |

### Ally AI and player units
| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| U1 | Your unit on a floor | Auto-attacks the front enemy once per combat phase; triggers on summon/death | Our unit models: `crab`, `snapping_clam`, `armoured_ogre`, `goat`, `bird`, `scarecrow` |
| U2 | Your champion | Same as a unit, gains abilities per upgrade; always drawn first | New champion models: `s_knight`-body variants (not a streamer preset) |
| U3 | Your pyre | Attacks all enemies when anything reaches it; cannot be moved | `furnace_stone` (stone hearth) |
| U4 | Unit tokens | Weak summons created by cards | `rat`, `bat`, `spore_puff` |

### Opponent "AI" and automatic play
- The opponent has no deck; its script is data: wave, floor, pattern, health, damage, special. Our bot plays the player's side (section 8 row for the bot): see below.
- Bot: plays units onto the floor with the most threat first; spends all ember; keeps armor on the front; ends turn when nothing is playable; picks map nodes by a fixed scoring (heal if pyre under half, forge if available, shop otherwise).
- Behaviour patterns covered: 24 enemy patterns, 4 boss rows, 4 ally rows.

## 6. Goals and achievements

Goal: bring the train through all battles to the last boss and defeat it; lose when the pyre's health reaches zero. Then raise the difficulty rank and repeat with other clan pairs and champions.

Achievement kinds (our words):
1. Win a first battle.
2. Win a first run.
3. Win a run with each family as primary.
4. Win a run with a family pair nobody expects.
5. Win a run on a higher difficulty rank.
6. Win a run on rank 10.
7. Clear a battle without the pyre being hit.
8. Clear a battle on turn two.
9. Hold a floor with six or more units.
10. Deal 100 damage in one hit.
11. Finish a battle with no cards left in hand.
12. Draw your whole deck in one battle.
13. Win a run with a deck of under 12 cards.
14. Win a run with a deck over 40 cards.
15. Use every status kind once in a run.
16. Fully upgrade the champion.
17. Defeat a boss without losing a unit.
18. Unlock all champions of a family.
19. Win the daily challenge.
20. Win without ever healing the pyre.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Clan names, clan art and champions | Five new families with new names, defined in `library/prompts.json` |
| The card list, card art, effect text, the exact status words as keywords | Our own cards by kind (section 2) and our own keyword words (generic words such as armor, freeze, regen may stay) |
| The enemies and bosses by name, art and story | The 24 patterns and 4 boss rows with our creature models |
| The story, the train, the infernal faction and heavenly faction | A frozen mountain night train guarding a hearth-fire; new story |
| Map event names and texts | New events written by us |
| Artifact names | New artifacts |
| Music and sound | Our own tracks and `sounds.json` ids |
| Covenant names and exact rank rules | Our "rank" rules by kind |

Not-allowed list for a building agent: no card text, no card name, no clan or champion, no boss, no enemy name, no artifact name, no event text, no dialogue, no art, no audio from the original.

## 8. Match against what we already have

Base: neither base fits. A card game needs a third base. The sandbox has a cursor stack UI but is a first-person survival game; "turn-based or cursor-only play: none outside the sandbox screens" (WHAT_WE_HAVE section 6). The `card-game` skill describes a card data and effect interpreter approach, but no card code exists in the project.

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed cutaway camera | `cam.offset` fixed camera | 40 | Side view, fixed |
| M2 Hand fan, piles and ember counter | Sandbox hotbar and screens | 25 | Draw cards with existing rectangles and text |
| M3 Cursor drag and drop of a card | Sandbox cursor stack | 45 | Reuse the cursor handling |
| M4 Turn phases (player, combat, enemy) | None, game is real time | 5 | New turn controller |
| M5 Draw pile, discard, reshuffle | None | 0 | New deck zones |
| M6 Ember budget | Hunger and xp counters | 10 | New resource |
| M7 Floors and capacity | None | 0 | New board model |
| M8 Unit cards with attack and health | Creature health and damage in `creatures.json` | 20 | Different data shape; the stats exist |
| M9 Spell cards and effect kinds | None | 0 | New effect interpreter |
| M10 Champion and upgrade tree | Tool tiers in `items.json` | 10 | New |
| M11 Equipment and artifacts | Armour slot and key items | 25 | Reuse the item data approach |
| M12 Armor status | Armour points reduce hits by 4% | 25 | Different rule: flat block |
| M13 Frostbite, burnout, regen, spikes | Burn in daylight, healing over time | 15 | New status system |
| M14 Multistrike, sweep, trample | Area attack shape; one melee hit | 20 | Add per-unit attack rules |
| M15 Unit triggers (summon, death, attack) | Death drops and area `self_destruct` | 15 | New trigger table |
| M16 Combat resolution per floor | Creature fight code | 20 | New resolver |
| M17 Enemy climbing and spawning | Spawner with caps and pools | 30 | Wave data instead of random |
| M18 Pyre health and strike | Player health 20 and hearts | 30 | Bar exists; new shared pyre rule |
| M19 Run map with branches | Level chain (`next`) | 15 | Branching map with node kinds |
| M20 Clan pair choice and draft | Main menu | 10 | New screens |
| M21 Card draft rewards | Chest loot | 15 | New |
| M22 Shop and card removal | Trading list with swaps | 40 | Add money, removal |
| M23 Events | Message labels | 10 | New text events |
| M24 Forge upgrade | Repair at crafting grid | 25 | New |
| M25 Trials (optional modifiers) | None | 5 | Data |
| M26 Rank system | Achievement list | 20 | Rank gate |
| M27 Seeded shuffles and runs | Worldgen seed | 35 | Seed for deck and map |
| M28 Save and resume run | Sandbox save | 35 | New file |
| M29 Daily challenge | None | 5 | Fixed seed |
| M30 Meta unlocks | None | 0 | New |
| M31 Pause menu | Pause menu exists | 80 | As is |
| M32 Achievements | Per-base list | 60 | New list and counters |
| M33 Tooltips and card text | No text over world; HUD text exists | 30 | Text on 2D layer |
| M34 Sound effects (hit, card play) | 54 sounds incl. hit, magic_cast | 60 | Data mapping |
| M35 Music (two loops) | `music_title`, `music_walk` | 30 | Add battle and boss loops |
| M36 Damage numbers and floor effects | None | 5 | New |
| M37 Drag to target arrows | None | 5 | New |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Basic melee | `goblin` | 30 | Model done; stat rule new |
| E2 Armored | `haunted_armour` | 25 | New armor rule |
| E3 Multistrike | `wasp_swarm` | 25 | Rule |
| E4 Sweep | `scorpion` | 25 | Rule |
| E5 Trampler | `boar` | 25 | Rule |
| E6 Spiked | `cactus_creature` | 25 | Rule |
| E7 Regenerating | `slime` | 25 | Rule |
| E8 Buffer | `fire_sprite` | 20 | Rule |
| E9 Healer | `mushroom_walker` | 20 | Rule |
| E10 Debuffer | `ice_elemental` | 20 | Rule |
| E11 Summoner | `sand_worm` | 20 | Rule |
| E12 Rooted | `turret` | 30 | Rule |
| E13 Fast climber | `bat` | 25 | Rule |
| E14 Floor jumper | `imp` | 20 | Rule |
| E15 Revenant | `ghost` | 20 | Rule |
| E16 Splitter | `jellyfish` | 20 | Rule |
| E17 Pyre-breaker | `gargoyle` | 25 | Rule |
| E18 Assassin | `shadow_hound` | 25 | Rule |
| E19 Shielded guard | `knight_enemy` | 25 | Rule |
| E20 Bomber | `hover_mine` | 30 | Countdown blast exists for one creature |
| E21 Thief | `rat` | 15 | Rule |
| E22 Hex-caster | `wraith` | 15 | Rule |
| E23 Charger | `orc_brute` | 30 | Windup exists in data attacks |
| E24 Pack | `wolf` | 30 | Group spawn exists |
| B1 First boss | `stone_golem` | 25 | New phases |
| B2 Second boss | `spider_queen` | 25 | Two-floor size |
| B3 Final boss | `wyrm`, `dragon_red` | 30 | Two forms |
| B4 Rank rules | None | 10 | Data |
| U1 Our units | Models above | 30 | Stat blocks new |
| U2 Champion | Streamer bodies | 20 | New |
| U3 Pyre prop | `furnace_stone` | 55 | Model done |
| U4 Tokens | `rat`, `bat`, `spore_puff` | 30 | Rule |
| U5 Bot for the player's cards | Sandbox bot (goal loop) | 10 | New bot |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Three floors plus pyre room | Fixed level pieces | 25 | Train cutaway scene |
| F2 Branching run map | Level chain | 15 | New |
| F3 Stage of battles (8 + bosses) | Records | 35 | Data |
| F4 Five card families | None | 0 | Written by us |
| F5 Card art at TV size | Item icons and 2D drawing | 30 | New icons |
| F6 Boss battle presentation | Boss bar in sandbox | 40 | Reuse bar |
| F7 TV picture 276 x 191 fit | Existing | 55 | Cards must read small |
| F8 Tone and look | PS1 look, creature models | 65 | Fits |

Counts: mechanics 37, AI things 37, features 8 = 82 rows. At 80 or more: 1 of 82 (about 1%): the pause menu (M31). Nothing else reaches 80: even finished creature models score under 40 because no rule code exists.

## 9. To build (everything under 80)

### Code (in order of how much each unblocks)
1. Board and turn core: floors with capacity, turn phases, combat resolver, enemy climb and waves, pyre (M4, M7, M16, M17, M18, E1-E24, B1-B3, U1-U4). Lifts every enemy row from about 25.
2. Card engine: deck zones, hand, ember, effect interpreter (M5, M6, M8, M9, M10, M15). Card data as JSON, one effect interpreter.
3. Status system: armor, frostbite, burnout, regen, spikes, multistrike, sweep, trample, rage (M12-M14).
4. Run layer: map, drafts, shop, forge, events, trials (M19-M25), seeds and save (M27, M28).
5. UI: hand, piles, drag targets, card text, damage numbers (M2, M3, M33, M36, M37).
6. Meta: ranks, unlocks, daily (M26, M29, M30), achievements counters (M32).
7. Bot for the player's cards and for the stream (U5).
8. Boss phases and rank rules (B1-B4).

### Model / art
- Unit and enemy cards: 24 enemy and 12 ally portrait models from existing creatures; new champion bodies (U2).
- Card frames and 5 family icons, status icons (12), at TV size.
- A train-cutaway scene from level pieces (F1).
- Music: map, battle, boss loops (M35).
- picture wanted: a three-floor cutaway with the pyre room, hand fan and ember counter at 276 x 191.

## 10. Not verified

- Looked up: Wikipedia (4 floors, summon on the first 3, release dates and ports); web-search summaries of community guides and a glossary (3 ember and 5 cards at start, capacity 5, enemy climb rule, pyre not restored between battles, pyre remains heals 20, pyre upgraded after bosses, armor, burnout, frostbite, multistrike, sweep, trample, clans pick two, upgrade forge, trials, map rewards, rank 25 maximum). The game's wiki and Neoseeker were not read (refused or off-limits); one Steam guide answered "too many requests" and was not read again.
- Still from memory: starting pyre health 50, hand limit, number of battles per run, wave counts, enemy table, boss list and their abilities, clan count, status rules for rage, regen, spikes, dazed and the rest, equipment and artifact details, covenant rule contents, daily challenge, order of the combat phase, saving.
- Our side: read from WHAT_WE_HAVE only; scores for the card engine assume no card code exists.
- Trademark behaviour: the three floors climbed by enemies with a pyre at the top is the game's own gimmick; kept as mechanic, look and names changed; flagged for the owner.
