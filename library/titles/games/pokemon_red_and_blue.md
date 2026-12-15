# Breakdown: Pokémon Red and Blue (1996 Japan, 1998 West; single player, link partners are AI)

Facts looked up 28 Nov 2026 in the pret/pokered disassembly (raw source files), the Smogon RBY guides, Dragonfly Cave mechanics pages, PokémonDB and a few search summaries; Bulbapedia and StrategyWiki refused automated reads. Anything marked (memory) was not found and is listed in section 10.
Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A top-down walk across a connected region of towns, routes and caves, where tall grass and caves start short turn-based fights. You do not fight yourself: you carry up to six small creatures, each with four moves, and pick one move a turn while the other side does the same. Beaten wild creatures can be caught in a throwable ball; the weaker and more afflicted they are, the better the chance. Creatures grow, learn moves and change form. Eight gym trainers, then four elite trainers and a rival, are the ladder to the end. Remove the catching, the type match-ups or the four-move turn fight and it stops being this game.

## 2. Mechanics

Numbers are Red/Blue (Generation I), from pokered unless noted.

### Camera and view
- **Top-down tile view**: the player is drawn on a grid of 16 x 16 pixel tiles in a 160 x 144 screen, seen from above. (memory)
- **Battle screen**: a separate scene; your creature seen from behind bottom left, theirs front top right, a four-entry menu (fight, item, party, run) and health bars with level.

### Movement
- **Grid walking**: four directions, one tile per step; a turn on the spot first. (memory)
- **Ledges**: one-way hops down a one-tile drop; cannot climb back.
- **Obstacle gates**: five field moves open the world: cut a small tree, fly to a visited town, surf on water, push a boulder, light a dark cave (the five are the HM set, `NUM_HMS` = 5).
- **Bike, fast travel, escape rope**: a bike doubles ground speed (memory); fly and teleport jump to a visited town; escape rope leaves a cave.
- **Repel**: an item that blocks wild encounters of lower-level creatures for a step count (100, 200 and 250 steps for the three kinds).

### Wild encounters
- **Encounter tables**: each grass, cave or water area has 10 slots; chance per slot is 19.9, 19.9, 15.2, 9.8, 9.8, 9.8, 5.1, 5.1, 4.3, 1.2 percent (weights of 256: 51,51,39,25,25,25,13,13,11,3).
- **Encounter step rate**: a per-area byte decides how often a step starts a fight (25 of 256 on the first route, from pokered).
- **Fishing**: three rods give water encounters; better rod, better table (memory).
- **Static encounters**: a fixed creature at a spot (a sleeping blocker on two paths, three legendary birds, one very strong one at the end, ghosts in a tower).

### Battle
- **Four moves and PP**: `NUM_MOVES` = 4; each move has a use count (PP) with up to 3 raise steps (`PP_UP_MASK`); out of PP everywhere means a forced struggle move. 165 moves exist (`NUM_ATTACKS`).
- **Damage formula**: floor(floor(floor(2L/5+2) x Attack x Power / Defense) / 50) + 2, times STAB 1.5 when the move shares a type with the user, times type effect, times a random factor 217-255 over 255 (about 85-100%). Minimum neutral damage 2, maximum 999.
- **Type chart**: 15 types (no dark, steel or fairy); per target type: double, normal, half or none (stored as 20 / 10 / 5 / 0 over 10). A dual-type target multiplies both.
- **Special split**: physical or special is by the move's type, not the move; one Special stat serves attack and defence.
- **Critical hits**: chance = floor(base Speed / 2) / 256 (cap 255); high-crit moves multiply the rate by 8; focus move divides by 4 (a known bug, it lowers it); crit = double damage and ignores stat stages and badge boosts.
- **Accuracy**: a move hits if a 0-255 roll is under its accuracy byte; "100%" is 255/256, so almost every move can miss 1 time in 256; two moves never miss.
- **Stat stages**: -6 to +6 per stat (attack, defence, speed, special, accuracy, evasion); multipliers 25, 28, 33, 40, 50, 66, 100, 150, 200, 250, 300, 350, 400 percent. Stats cap at 999.
- **Turn order**: switching first; then higher-priority moves; then higher Speed; ties random.
- **Status: sleep**: up to 6 turns, set when inflicted (0-turn possible); the sleeper loses its turn.
- **Status: poison, burn**: 1/16 max health each turn; burn also halves physical attack; badly poisoned grows by 1/16 per turn.
- **Status: paralysis**: speed cut to a quarter; some turns lost (the 25% figure is memory).
- **Status: freeze**: cannot move until hit by a fire move or healed by an item.
- **Status: confusion**: lasts 1-4 turns; 50% a turn to hit itself with a typeless hit.
- **Move effects**: multi-hit (2-5), two-turn moves (dig, fly, charge), trapping moves, recoil, drain, self-destruct, one-hit knockout, fixed damage (40 and 20 for two moves), counter and wait-then-return-double, copy and transform, random move, screens, recovery, leech seed.
- **Flee**: wild fights can be run from; trainers cannot; the run chance is player speed x 32 / (foe speed / 4), automatic if you are faster, plus 30 for each further attempt (pokered).
- **Capture**: Master ball always works. Roll R1 in 0-255 (poké ball), 0-200 (great), 0-150 (ultra and safari); subtract 25 if asleep or frozen, 12 if poisoned, burned or paralysed; below 0 = caught. Otherwise the creature's catch rate must be at least the remainder, and a second roll 0-255 must be at most F = min(255, floor(maxHP x 255 / G) / max(1, floor(HP/4))), with G = 8 (great ball) or 12 (others). The ball then shakes 0-3 times by a number built from the catch rate. Trainers' creatures cannot be caught.
- **Experience**: six growth curves, level 100 total: 0.8 n^3 (fast), n^3 (medium fast), 0.75n^3+10n^2-30 (slightly fast), 0.75n^3+20n^2-70 (slightly slow), 1.2n^3-15n^2+100n-140 (medium slow), 1.25n^3 (slow). Cap level 100. Gain scales with the defeated creature's base yield and level (formula: memory); shared between participants; trainer wins give extra (memory).
- **Stat formulas**: stat = floor(((base + DV) x 2 + floor((sqrt(StatExp - 1) + 1) / 4)) x level / 100) + E, E = level + 10 for health and 5 for the rest. DV 0-15; stat experience up to 65,535 per stat, gained from each defeated creature's base stats; vitamins add 2,560 each up to 25,600. Five stats: health, attack, defence, speed, special.
- **Trainer line of sight**: a trainer faces a direction and walks to you when you enter the line; after a win they stay down.
- **Trainer AI layers**: see section 5 (item use, switching, move picking).

### Growth and collection
- **Party and storage**: party of 6 (`PARTY_LENGTH`); 12 boxes of 20 each (240); a hall-of-fame record of up to 50.
- **Evolution**: 72 entries: 52 by level, 16 by a stone (moon 4, water 4, fire 3, leaf 3, thunder 2 uses), 4 by trade.
- **Move learning**: level-up learns; 50 TMs (single use) and 5 HMs (reusable).
- **Fossils and gift creatures**: pick one of two fossils, revive it later; a few gift creatures (starter, Magikarp purchase, fossil pick, Lapras, fighting-dojo pick, Eevee) and 10 in-game trades.
- **Obedience and badges**: badges raise one stat by 12.5% in normal battles: boulder badge attack, thunder badge defence, volcano badge special, soul badge speed; badges also unlock the use of field moves. Obedience limits are (memory).
- **Pokédex**: 151 entries; seen versus owned; some parts of the entry (cry, area) unlock.
- **Version split**: 11 creatures only in Red and 11 only in Blue; trading closes the gap.

### Economy and places
- **Shops and money**: marts sell balls, healing items, repels and stones by town; selling returns half (memory). 11 healing items (potions in four strengths, full restore, five status cures, full heal).
- **Healing centre and PC**: a free full heal and a box and item storage in every town.
- **Bag**: 20 different kinds, stacks of 99; the PC holds more.
- **Safari Zone**: pay 500, receive 30 special balls and a 500-step limit; no own creatures, each turn: ball, throw bait, throw rock, or run. Rock doubles catch rate (capped 255) and makes it angry 1-5 turns (twice as likely to flee); bait halves catch rate and makes it eat 1-5 turns (four times less likely to flee). Flee chance each turn = low byte of its Speed doubled (always runs at 128+). Safari ball works as an ultra ball. Four areas.
- **Game corner**: coin machines; coins cost 50 for 1,000 money; prize list of creatures by price (varies by version, e.g. 180 vs 120 coins for one).
- **Linking (trade and battle)**: two cartridges swap creatures; trade evolutions fire after the swap; version exclusives move across. Here the partner is AI.

### Time, saving, UI
- **No clock**: no day and night, no weather. (memory)
- **Save**: one save slot, saved at will from the start menu; a dead party sends you to the last healing spot with half your money lost (Bulbapedia search summary).
- **Start menu**: Pokédex, party, bag, player card, save, options, exit; options set text speed, battle animation, battle style (shift or set).
- **Text boxes**: every line of dialogue and battle text in a bottom box, advanced by a button.

## 3. Themes and features

- A mostly friendly country: villages, grass, caves, a lake, a forest; danger is small and cartoon.
- A collecting hobby as the main tone; the stakes are a championship, not survival.
- A criminal gang that holds a city's game hall and tower as a base, led by the last gym trainer.
- A ghost tower and a mansion for the spooky stretch; a power plant for the electric stretch.
- A ship, a cargo-and-tower city, a cut-off island with a volcano; an island lab.
- A rival of the same age who always picks the creature strong against yours.
- Version pairs: the same world, different creature spread.
- Short, gentle play sessions: fights are 1-2 minutes, healing is free.

## 4. Level layout and count

- **Map count**: 248 map slots, 226 real (22 unused); 11 towns and cities, 25 routes, 8 gym interiors, 36 dungeons, caves, towers and hideouts, 4 Safari areas, about 142 interiors (houses, centres, marts, gates, labs, buildings).
- **Shape**: towns joined by numbered routes in a loose ring round a mountain; most routes are a 1-2 tile wide path through grass with 3-9 trainers and one or two side patches.
- **Gating**: a tree, a boulder, a water gap or a sleeping blocker closes each shortcut until a badge or item is found; the order is mostly fixed with a few swaps.
- **Dungeons**: a cave is 2-4 floors of maze with a ladder pair per floor; a tower is a 7-floor column; a hideout is 4 floors with spin-tile and door-lock puzzles; a mansion has a switch that flips doors.
- **Pacing**: 8 gym trainers in order, top creature levels 14, 21, 24, 29, 43, 43, 47, 50 (see section 5), then a long cave to a league of 4 trainers (top levels 56-62) and a champion (65). Wild levels rise with each region.
- **Run length**: 25-30 hours for a full dex; 10-12 for the league alone. (memory)
- **Rest points**: a healing centre in each town and a PC.
- **Trainer count per route**: 3-9 each (memory); trainers' parties stay at 1-5 creatures.

## 5. Everything with AI

Health, damage and speed classes are the species' real numbers; here classes are given by role. "Our replacement" names a finished model in brackets or says new model. All replacement creatures are original; they keep the original's moves, speed class and role and are no kind of the original thing. A creature-catching game needs a set the owner will want to expand: 151 species are grouped into 26 behaviour patterns; each pattern needs one model, with the species of that pattern as colour or size variants (a data job, section 9).

### Wild creature patterns (a creature is picked by encounter table; AI = pick one of its 4 moves)

Wild creatures pick a move at random each turn (`wild and twins choose moves at random`, from the AI notes); only trainers use the layers below.

| # | Behaviour pattern in the original (species grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| W1 | Basic fodder (early flyers, rodents, bugs; low stats, one or two weak normal moves) | Level 2-8 in the first routes; one scratch-type move plus one stat-drop; very low health; high catch rate (255 at the weakest); gives a small experience yield | **Puddlewing** [`bird`]: plump grey-brown bird |
| W2 | Sleep inflicters (spore, song, kiss, hypnosis users) | Sleep for up to 6 turns; move accuracy 55 to 100 (sing 55, hypnosis 60, sleep powder 75, spore 100); the user then hits freely; hits fall into the "wake 1 in 7 each turn" rule | **Drowsejelly** [`jellyfish`]: pale bell that drifts lazily |
| W3 | Paralysers (static, spore, glare users) | Status move paralyses: speed down to a quarter, some turns lost; mostly electric or grass; accuracy under 100 | **Prickle sprite** [`spore_puff`] |
| W4 | Poisoners (stinger and spitter) | Poison sting about 20% side effect (memory: 20.3% from Smogon), toxic move builds 1/16 per turn | **Mire adder** [`snake`] |
| W5 | Setup sweepers (swords dance, growth, agility, amnesia) | Spend a turn to raise a stat 2 stages, then hit; the AI tends to chain them | **Tuning scorpion** [`scorpion`] |
| W6 | Defensive stackers (minimize, harden, withdraw, double team) | Raise defence or evasion 1-2 stages each turn; slow killers; high defence | **Plate crab** [`crab`] |
| W7 | Self-healers (recover, soft-boiled, rest) | Heal half max health in one turn; rest is a full heal plus a forced 2-turn sleep | **Mossy bulb** [`carnivorous_plant`] |
| W8 | Two-turn movers (dig, fly, razor wind, solar beam, skull bash, sky attack) | One turn of charge (and untouchable for dig and fly), one of hit; sky attack is a charge with a high crit rate | **Burrow worm** [`sand_worm`] |
| W9 | Trappers (wrap, bind, fire spin, clamp) | The target cannot act for 2-5 turns while taking damage each turn; the user also cannot act | **Clamp shell** [`snapping_clam`] |
| W10 | Rampage and recoil users (thrash, petal dance, take down, double-edge) | Locks the user to the move for 2-3 turns, then confuses the user; recoil is a quarter of damage dealt | **Stonepaw brute** [`stone_golem`] |
| W11 | Self-destruct users (explosion, selfdestruct) | Faints itself to deal the biggest hit in the game (power 170 and 130); defence halved when used | **Hover blast** [`hover_mine`] |
| W12 | Drainers and leech seed users | Heal for half the damage, or a seed draining 1/16 each turn; the seed is blocked by grass types | **Bloodbat** [`bat`] |
| W13 | Multi-hit users (double kick, fury attack, pin missile, comet punch) | Hits 2 to 5 times with the same damage each hit, no extra variance; the roll to 5 is weighted to 2-3 | **Needle wasp** [`wasp_swarm`] |
| W14 | One-hit-knockout users (fissure, guillotine, horn drill) | Accuracy about 30% (76/256); kills outright if it hits and the user is not slower; low-speed users fail | **Drill beetle** [`giant_beetle`] |
| W15 | Fixed-damage users (seismic toss, night shade, dragon rage 40, sonic boom 20, psywave, super fang) | Damage ignores stats and types: equals user's level, or 40/20 flat, or half the target's health | **Wisp ghost** [`ghost`] |
| W16 | Counter and wait-and-return users (counter, bide) | Counter returns twice the physical damage received; bide stores 2-3 turns then returns double | **Mirror knight** [`haunted_armour`] |
| W17 | Copy users (transform, mimic, metronome) | Becomes a copy of the foe's species and moves, or copies the foe's last move, or uses a random move of all 165 | **Putty blob** [`slime`] |
| W18 | Confusers (supersonic, confuse ray) | Confusion 1-4 turns, 50% self-hit chance each turn | **Shrill moth** [`wasp_swarm`, recoloured] |
| W19 | Stat droppers (growl, tail whip, screech, leer, string shot, sand attack) | 1-2 stage drops; screech drops defence by 2; sand attack lowers accuracy | **Dust rat** [`rat`] |
| W20 | Screen users (reflect, light screen, mist, haze) | Halves incoming physical or special damage for a number of turns; mist stops drops; haze resets stages | **Veil ghoul** [`wraith`] |
| W21 | Recharge hitters (hyper beam and cousins) | Heavy damage then a skipped turn unless it defeats the target | **Boulder wyrm** [`wyrm`] |
| W22 | High-speed critical hitters (high base Speed with a high-crit move) | Crit chance up to 255/256; Persian-style speeds give about 22% on normal moves (57/256) | **Spring cat** [`wolf`] |
| W23 | Joke and wasted-turn creatures (splash, a weak final form) | One harmless move repeated; excellent fodder; evolves at a level (very high health) | **Flopper** [`fish`] |
| W24 | Static sleepers (blockers asleep on a path) | Appear on the map fixed, asleep, until woken by an item; very high health, low speed; very high attack | **Pillow giant** [`armoured_ogre`] |
| W25 | Legendary static encounters (three birds, one very strong end creature, one unobtainable) | Fixed spots, fixed level (50, 50, 50, 70 for the strongest); catch rate 3; each carries a signature move | **Gale roc**, **Ember roc**, **Frost roc** [`gargoyle` recoloured three ways]; **Final mind** [`floating_eye`] |
| W26 | Evolution chains (51 species show up in two or three forms) | Same pattern as the first form; stats grow at the evolution level, moves learned by level | variants of the matching model |

### Trainers (human AI)

Trainers pick moves with three layers (basic, status, class-specific) and may use items; each item call is counted per fight (`wAICount`). Percentages are threshold/256.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| T1 | Generic route trainer (bug catcher, youngster, lass, hiker, swimmer, sailor, and so on; 46 class names) | Faces a direction, sees you in a line up to about 3-5 tiles (memory), walks to you, 1-4 creatures, fixed levels, no item use, picks a move with a bias to a super-effective one even if it does no damage | **Roadside rival** [`h_adventurer`], class by hat and colour |
| T2 | Juggler type | 64/256 chance each turn to switch if 2 or more creatures remain | [`s_pirate`] |
| T3 | Black belt, cool trainer (male) | 32/256 (black belt) or 64/256 (cool trainer male) to use an attack booster | [`h_fighter`] |
| T4 | Cool trainer (female) | Uses a hyper potion under 1/10 health; switches under 1/5 if 2 or more remain, no chance gate | [`h_mage`] |
| T5 | Team grunts (a gang) | Same as generic; 2-4 grunts per base floor, mostly poison and normal types | [`s_ninja`] |
| T6 | Rival, first meetings | A team that depends on the starter you chose; rival 2 uses a potion at 32/256 under 1/5 health | [`s_hero`] |
| T7 | Rival final | 32/256 full restore under 1/5 health; six creatures, levels 61, 59, 61, 61, 63, 65 | [`s_hero`] with a dark outfit |
| T8 | Scientist, rocker, gambler and other special classes | Generic, with high accuracy on status moves | [`h_agent`], [`s_rocker`] |

### Gym leaders, league and gang boss

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| L1 | 1st gym leader (rock) | Creatures at 12 and 14; always uses a full heal on a status | [`s_strong`], rocky badge |
| L2 | 2nd gym leader (water) | Creatures at 18 and 21; 64/256 X-defend | [`s_chef`] |
| L3 | 3rd gym leader (electric) | 21, 18, 24; 64/256 X-speed; | [`s_worker`] |
| L4 | 4th gym leader (grass) | 29, 24, 29; 128/256 super potion under 1/10 | [`s_farmer`] |
| L5 | 5th gym leader (poison) | 37, 37, 39, 43; 64/256 X-attack | [`h_hunter`] |
| L6 | 6th gym leader (psychic) | 38, 37, 38, 43; 64/256 hyper potion under 1/10 | [`s_kimono`] |
| L7 | 7th gym leader (fire) | 42, 40, 42, 47; 64/256 super potion regardless of health | [`s_balding`] |
| L8 | 8th gym leader and gang boss (ground) | 45, 42, 44, 45, 50; 64/256 guard spec | [`s_gent`] |
| L9 | Elite four 1 (ice) | 54, 53, 54, 56, 56; 128/256 super potion under 1/5 | [`s_catfolk`] |
| L10 | Elite four 2 (fighting) | 53, 55, 55, 56, 58; 64/256 X-defend | [`h_marine`] |
| L11 | Elite four 3 (ghost) | 56, 56, 55, 58, 60; under 20/256 switch (2 or more left), else 128/256 super potion under 1/4 | [`s_granny`] |
| L12 | Elite four 4 (dragon) | 58, 56, 56, 60, 62; 128/256 hyper potion under 1/5 | [`s_queen`] |

### Other people and things

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | Healing centre nurse | Takes the party, heals all, a jingle; free | [`h_healer`] |
| N2 | Shopkeepers (one per mart) | Buy and sell a fixed list by town; sells at the listed price, buys back at half (memory) | [`h_farmer`] |
| N3 | Professor and the aide who gives balls | Gives the first creature and a dex; checks dex counts later for prizes | [`s_wizard`] |
| N4 | Old man tutorial | Shows how to catch once; the catch-blocking check is skipped for him | [`s_granny`] |
| N5 | Gate guards and the thirsty guard | Block until you carry an item | [`h_soldier`] |
| N6 | Game corner clerk, Safari warden | Sell coins, take the entry fee, count steps and balls | [`h_civilian`] |
| N7 | In-game trade partners and link partner | Offer one fixed swap each (e.g. one creature for another); evolves on arrival if it is a trade form; the link partner is AI: picks a party of 3 or 6 and uses trainer AI layers | [`h_trainer`], [`s_robot`] link partner |
| N8 | Fossil scientist | Takes a fossil, returns a living creature after a walk away | [`s_gamer`] |
| N9 | Fishing hermits | Give a rod; one per rod type | [`s_pupil`] |
| N10 | Wandering ghost (unidentified) | Cannot be caught or hurt; blocks a stair until revealed by an item | [`ghost`] |

## 6. Goals and achievements

- **Win**: beat the league and the champion; the hall of fame saves the party; the game continues after.
- **Lose**: no game over; fainting the whole party returns you to the last centre with money lost.
- **Side goals**: fill the 151-entry dex (150 without the event creature), collect all 8 badges, win the game-hall prize, complete the safari.

Achievement kinds:
1. Choose the first creature.
2. Win the first trainer fight.
3. Catch the first wild creature.
4. Catch 10, 50, 100 species (three tiers).
5. See every species (dex seen).
6. Own every species.
7. Evolve a creature by level.
8. Evolve a creature by a stone.
9. Evolve a creature by trade.
10. Win each of the 8 badges (one each, plus all).
11. Defeat the league in one run.
12. Defeat the final rival.
13. Win a fight with a creature under level 20 against a gym leader.
14. Land a critical hit.
15. Win after being at 1 health.
16. Catch a creature while it sleeps.
17. Catch a legendary creature.
18. Catch in the safari zone.
19. Win 100 coins, 5,000 coins.
20. Teach a technique machine move.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, "Pokémon", "Red", "Blue" | The prompt's title (game name) and "critter" for the creatures; version split dropped (`prompts.json`) |
| All 151 species names, designs and the mascot yellow creature | Generated by pattern (section 5); new names; a mascot is a new one (`creatures.json`) |
| Poké Ball, Great, Ultra, Master, Safari Ball | snare orb, strong snare, deep snare, perfect snare, park snare (`items.json`) |
| Pokédex | field log (`hud`) |
| Poké Center, Poké Mart | rest hut, supply shop |
| Badge names and the eight cities, routes, caves, tower, mansion, plateau | invented place names in our own style (`worldgen` zone names) |
| Gym leaders, elite four, rival, professor, gang and its boss | the section 5 stand-ins and new names |
| Pokémon move names that are Pokémon's own wording (not "flamethrower"-style plain words) | plain-word names in our list (`moves.json`, new) |
| The music, jingles, cry sounds and sprite style | our own sounds (`assets/sounds`) and PS1 models |
| The exact 165-move list, exact 50 TM and 5 HM lists, exact item prices | our own list with the same counts but different move-stat tables |
| The exact map layouts | style, rules and counts (section 4) only |

Not-allowed list for a building agent: do not copy any of the 151 species names, silhouettes or evolution lines; do not reuse the exact 165 move names with their exact numbers as a table; do not reuse the names Pallet, Viridian, Pewter, Cerulean, Lavender, Vermilion, Celadon, Fuchsia, Cinnabar, Saffron, Indigo; do not name a character after the original's cast; do not copy any map; no mascot yellow rodent; no red-white sphere ball look.

## 8. Match against what we already have

Base it would run on: the **walking sim** for the world (smooth top-down-ish ground, fixed level or chunks, one text label) and borrow the **block sandbox** for any menu, save, shop and inventory piece. Neither has a turn-based fight, a party, a catching ball or a type chart: the combat AI in the sandbox is real time and in first person. Almost everything is therefore below 50.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down tile view | `cam.offset` straight above (walking sim, no record uses it) | 40 | Use the top-down camera; PS1 look instead of a 16-pixel grid |
| M2 Battle screen scene | none | 0 | Separate 2D scene: two creatures, four menu entries, bars |
| M3 Grid walking | walking-sim mover (smooth, speed 4) | 30 | Smooth movement is fine; step counter for the safari needs a distance count (footsteps count 1.5 m) |
| M4 Ledges | none (steps up 9 cm, 45-degree walls) | 15 | One-way drops as a level piece |
| M5 Obstacle gates (cut, push, surf, light) | gates `gate_every` in endless worlds | 15 | Item-gated blocks; surf needs water walking |
| M6 Bike and fast travel | none | 5 | Speed item; teleport to a point |
| M7 Repel | none | 0 | Timer that blocks encounter rolls |
| M8 Wild encounter tables | sandbox spawning (pool by block and light) | 35 | Replace spawn with a step-count roll in grass; 10-slot table as data |
| M9 Fishing | none | 0 | A cast at water, wait, table roll |
| M10 Static encounters | notables/gates placed by `worldgen` | 25 | Placed fixed creatures with a trigger |
| M11 Four moves and PP | none | 0 | Move data record with PP |
| M12 Damage formula | sandbox hit (item `dmg`, flat) | 5 | Turn-based formula as a pure function |
| M13 Type chart (15 types) | none (no damage kinds) | 0 | A 15 x 15 table in data |
| M14 Special and physical types | none | 0 | Per-type split table |
| M15 Critical hits by speed | none | 0 | Speed-based chance |
| M16 Accuracy | none | 0 | Roll vs byte |
| M17 Stat stages | none | 0 | Per-fight table |
| M18 Status effects (6) | none (lava damage, burning creatures only) | 5 | Status flags and per-turn handlers |
| M19 Move effects (multi-hit, charge, trap, ...) | boomer `lethal` area and data attacks | 5 | A table of effects interpreted by the fight code |
| M20 Capture | sandbox taming with food (`tame_food` feeds) | 20 | Throw an item, roll the formula; tame is a bit different |
| M21 Experience and growth curves | `survival.cpp add_xp, level` (player xp only) | 25 | Per-creature xp and six curves |
| M22 Stat formula and DVs | none | 0 | Pure function and per-creature record |
| M23 Evolution | none | 0 | Species table with level, item, trade triggers |
| M24 Move learning, TM and HM | recipes (`crafting.cpp`) | 5 | A learn list and consumable disc items |
| M25 Party of 6 and boxes | inventory 36 slots (`sandbox.cpp`) | 25 | Same screen idea for creatures, 6 + 240 |
| M26 Bag (20 kinds, stack 99) | inventory 36 slots, stack 64 | 60 | Resize to 20 kinds, stack 99 |
| M27 Shops and money | trade list (swaps, no money) | 30 | Money number and price list |
| M28 Healing centre and PC | bed and wake with full health (`survival.cpp`) | 40 | A rest spot that restores the party; PC reuse chest |
| M29 Trainer line of sight | `Mobs` sense within 16 m through walls | 25 | A forward cone and a walk-up, then start fight |
| M30 Badge boosts and gating | achievements and gates | 25 | Badge counters as stats |
| M31 Safari Zone rules | none | 5 | Step budget, ball budget, bait and rock |
| M32 Game corner | none | 0 | Slots as a screen with coins |
| M33 Trading and linking | trade list with villagers | 10 | AI swap partner with a fixed offer |
| M34 Fossils | none | 0 | Hand in, wait, get a creature |
| M35 Dex | stats (kill counts per kind) | 30 | Seen and owned flags |
| M36 Version exclusives | none | 0 | Dropped (single version) |
| M37 Flee rules | creatures flee at 2.2x speed when hit | 20 | Run chance from speed |
| M38 Save and PC | sandbox save (one slot, JSON) | 60 | Add party, boxes, dex, badges |
| M39 Start menu and options | pause menu with options | 70 | Add dex, party, bag, save entries |
| M40 Dialogue text boxes | none (no dialogue boxes) | 5 | Bottom text box with advance |
| M41 Death and whiteout | `survival.cpp _die, _wake` | 50 | Wake at home, half money lost |
| M42 No clock | no clock in the walking sim | 100 | Nothing |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| W1 Fodder | `bird` model, passive wander | 30 | Model fits; fight scene missing |
| W2 Sleep inflicters | `jellyfish` model | 10 | Model only; status missing |
| W3 Paralysers | `spore_puff` model | 10 | Model only |
| W4 Poisoners | `snake` model | 10 | Model only |
| W5 Setup sweepers | `scorpion` model | 10 | Model only |
| W6 Defensive stackers | `crab` model | 10 | Model only |
| W7 Self-healers | `carnivorous_plant` model | 10 | Model only |
| W8 Two-turn movers | `sand_worm` model | 10 | Model only |
| W9 Trappers | `snapping_clam` model | 10 | Model only |
| W10 Rampage users | `stone_golem` model | 10 | Model only |
| W11 Self-destruct users | `hover_mine` + boomer `self_destruct` | 40 | Blast exists in real time |
| W12 Drainers | `bat` model | 10 | Model only |
| W13 Multi-hit users | `wasp_swarm` model | 10 | Model only |
| W14 One-hit knockout users | `giant_beetle` + `lethal` attack | 30 | Lethal data attack exists, real time |
| W15 Fixed-damage users | `ghost` model | 10 | Model only |
| W16 Counter users | `haunted_armour` model | 10 | Model only |
| W17 Copy users | `slime` model | 10 | Model only |
| W18 Confusers | `wasp_swarm` recoloured | 10 | Model only |
| W19 Stat droppers | `rat` model | 10 | Model only |
| W20 Screen users | `wraith` model | 10 | Model only |
| W21 Recharge hitters | `wyrm` model | 10 | Model only |
| W22 High-speed critical hitters | `wolf` model (speed 2.4) | 25 | Model and speed numbers |
| W23 Joke creatures | `fish` model | 10 | Model only |
| W24 Static sleepers | placed `giant_beetle`-style creature | 15 | Sleeping state missing |
| W25 Legendary encounters | `gargoyle` and `floating_eye` models, dragon boss | 20 | Boss bar exists |
| W26 Evolution chains | none | 0 | Data table |
| T1 Generic trainer | `h_adventurer` model, hostile sandbox AI | 20 | Model; turn-based AI layers needed |
| T2 Juggler | people model | 5 | Switch chance in trainer AI |
| T3 Black belt | `h_fighter` | 5 | Item use chance |
| T4 Cool trainer F | `h_mage` | 5 | HP-threshold switching |
| T5 Team grunts | `s_ninja` | 5 | Same |
| T6 Rival early | `s_hero` | 5 | Starter-dependent team |
| T7 Rival final | `s_hero` | 5 | 6-creature team |
| T8 Special classes | `h_agent`, `s_rocker` | 5 | Same |
| L1 to L8 Gym leaders | people models (8 distinct) | 5 each | Teams at the looked-up levels, item rules |
| L9 to L12 Elite four | people models | 5 each | Same |
| N1 Nurse | `h_healer` villager | 40 | Healing action on use |
| N2 Shopkeepers | `h_farmer` villager | 35 | Money and prices |
| N3 Professor | `s_wizard` | 20 | Gift and dex check |
| N4 Old man tutorial | `s_granny` | 20 | One scripted capture |
| N5 Gate guards | `h_soldier` | 15 | Item check block |
| N6 Corner clerk, safari warden | `h_civilian` | 20 | Coin sale, step counter |
| N7 Trade partners, AI link | `h_trainer` villager trades | 25 | Swap offers |
| N8 Fossil scientist | `s_gamer` | 10 | Delay and reward |
| N9 Fishing hermits | `s_pupil` | 15 | Give an item |
| N10 Wandering ghost | `ghost` model | 15 | Blocker with a reveal condition |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 248-slot map set, 11 towns, 25 routes | endless chunks, fixed levels | 25 | Hand-built fixed levels with `next` chain; level editor adds models only |
| F2 Town and route style (paths through grass) | worldgen biomes, trails | 40 | Worldgen trails exist; towns with interiors do not |
| F3 Interiors (about 142) | none (no building insides) | 5 | Level pieces and boxes for rooms |
| F4 Cave and tower floors | block caves, `cave_mouth` model | 30 | Multi-floor fixed levels |
| F5 Gating by items | gates, achievements | 20 | Badge and item locks |
| F6 Gym puzzles (switch, spin tile, maze) | `lever`, `pressure_plate` models | 15 | Triggers are not in the sim |
| F7 Safari area | none | 5 | Enclosed region with step counter |
| F8 Game corner | none | 0 | Screen |
| F9 Version pairs | none | 0 | Dropped |
| F10 Run length 25 hours | none | 0 | Needs content volume |
| F11 Title and continue | main menu with NEW GAME and CONTINUE | 90 | Data change |
| F12 Sound and music | 54 sound ids and 2 music loops | 70 | Two loops only; battle music missing |
| F13 TV picture size | 276 x 191 PS1 picture | 80 | Everything reads at this size |
| F14 Achievements | achievements list (data) | 80 | New list per base data |
| F15 Auto-player | walking-sim bot and sandbox bot | 20 | Neither knows menus; needs a menu bot |

Counts: mechanics 42, AI things 56 (26 wild patterns, 8 trainer kinds, 12 leaders and league members scored in two grouped rows, 10 other people), features 15; total 113.
At 80 or more: 4 of 113 (3.5%): M42 (100), F11 (90), F13 (80), F14 (80).

## 9. To build (everything under 80)

Code:
1. **Turn-based battle engine**: scene, four-entry menu, move table with PP, damage formula, accuracy, crits, stages, six statuses, 15-type chart, move effects, run formula, trainer AI layers, wild AI. Lifts M2, M11-M19, M37, W2-W21, T1-T8, L1-L12.
2. **Creature records**: species table (151 or our count), growth curves, stat formula with DVs and stat experience, evolution, move learning. Lifts M21-M24, W26, M36.
3. **Catching and party**: ball item, roll formula, party of 6 plus 12 x 20 boxes, nursery of the PC, dex. Lifts M20, M25, M35.
4. **Encounter and trainer triggers**: step-based grass roll with a 10-slot table, trainer cone and walk-up, static sleepers. Lifts M8, M10, M29, W24.
5. **Fixed-level toolkit**: ledges, item gates, triggers, building interiors, a multi-floor cave. Lifts M4, M5, F1-F7.
6. **Money, shop, rest, text boxes, safari rules, game corner, trade and link AI.** Lifts M27, M28, M31-M33, M40, N1-N10, F7, F8.
7. **Save grows**: party, boxes, dex, badges. Lifts M38.
8. **Menu bot**: the auto-player must pick moves and menu entries. Lifts F15.

Model / art:
- 26 pattern models are all in `WHAT_WE_HAVE`; the rest of the 151 are colour and size variants (data only).
- **Battle backdrops and portraits**: picture wanted: a back view and a front view of a generic creature on a plain 2D battle ground, for the fight screen.
- **Snare orb and bait item icons**: picture wanted: eight-by-eight icons for the five orbs and bait.
- **Mascot creature**: new model, original, small and friendly; picture wanted: concept art.
- **Gym and tower interiors**: picture wanted: a few room kits.
- Eight gym crests, 8 x 8 mark shapes.

## 10. Not verified

Looked up (site names only): pret/pokered (raw constants, map constants, wild probabilities, stat-stage table, growth rates, evolutions, trainer AI file); Smogon RBY mechanics article (crits, accuracy, status numbers, stat formula, stat experience); Dragonfly Cave (capture algorithm, battle damage, Safari rules, badge boosts); PokémonDB (gym, league levels); search summaries for the safari fee, steps and balls, bag size 20 and stack 99, game-corner coin price, version-exclusive counts. Bulbapedia, StrategyWiki and one other wiki refused; nothing in this file is copied from them.

Checked in a second pass: pret/pokered raw files (route 1 encounter rate 25, move table for sleep accuracy and self-destruct power 130 and 170, legendary levels 50/50/50/70 and catch rate 3, 10 trades in the trade table, 46 trainer class names, run formula in the battle core) and search summaries (Repel step counts 100/200/250; half money lost on a whiteout; gift creature list). Corrected: sleep moves are 55-100 accuracy, not 75; trainer classes 46, not about 40.

Still from memory: the player and tile sizes; bike speed; fishing details; paralysis lost-turn chance; experience gain formula; money rules when selling; obedience; per-route trainer counts; the Mew event details.

Our project: all from WHAT_WE_HAVE; none of the code was opened.

Owner decisions flagged: the original's trademark mascot and the "collect and fight with captured creatures" loop are the game itself; here the behaviour is kept and the look replaced (rule in TEMPLATE, last bullet of the replacement rule).
