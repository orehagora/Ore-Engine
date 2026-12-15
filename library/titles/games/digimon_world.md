# Breakdown: Digimon World (1999 Japan, 2000 West; PlayStation, single player)

Facts looked up 28 Nov 2026 in the community mechanics document by SydMontague and co-authors (a shared Google document, read as text), Wikipedia, the Wikimon article, the Almar's Guides recruit page and search summaries; Fandom, StrategyWiki, GameFAQs, Giant Bomb and the Cutting Room Floor were not used or refused. Anything marked (memory) was not found and is listed in section 10. Edition: the first game only (Digimon World 1, PS1); later sequels (Digimon World 2 onward) were not used.
Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

You raise one small partner creature from an egg on a large island, as a virtual-pet game turned into a walking adventure. You feed it, let it sleep, take it to the toilet, train its six stats, praise or scold it, and send it into fights that it fights on its own while you shout a few commands. What it grows into depends on its stats, weight, care mistakes and a bonus rule, so the same egg can become a strong form or a weak joke form. It lives a fixed time (15 days of the game clock at first), dies, and returns as an egg that keeps a share of its stats. Every defeated wild creature can be recruited to your home town, which grows with each one and opens shops, a clinic, an arena and a ferry. Remove the pet care and the lifespan or the stat-driven form change and it is no longer this game.

## 2. Mechanics

Numbers come from the community mechanics document unless marked (memory).

### Camera and view
- **Third-person overworld**: pre-rendered style fixed camera behind and above the partner, a single partner walking with the player's character as the tamer (memory).
- **Battle view (closed arena)**: the same area becomes an arena in a circle round the two sides; you command from outside it; the partner's finisher bar sits on the screen (bar holds 0-80 in ten steps).

### Movement and the map
- **Free walking on the island**: the partner walks, the player's tamer stays out of view; areas are joined by gates and loading doors (memory).
- **Area limits by kind (new mechanic)**: some areas are restricted to certain forms (a guide says certain areas are reserved for certain kinds of partner), and some paths are blocked until you recruit a creature, read a notice or carry an item (memory).
- **Fast travel**: a recruited flyer carries you to a visited area for 1000-2500 money; a recruited whale ferries between two named spots.
- **Day clock (day and night)**: the island has an in-game clock; many events (shop stock, sleep time, food stock) depend on the hour.
- **Weather and time of day**: none beyond the clock (memory).

### Raising the partner
- **Life stages (evolution)**: five: fresh, in-training, rookie, champion, ultimate. Starting forms have base stats like 90 health and 110 magic for the first egg form; four fresh forms exist with different bases (health 90-120).
- **Six stats**: health, magic points, offence, defence, speed, brains; training gains cap at 999.
- **Lifespan (virtual pet)**: base 360 hours (15 days). A naturally evolved ultimate adds 96 hours. Each passing hour costs 1 hour of life, plus extra by happiness: 80-100 happiness costs 1 hour total, 31-79 costs 2, -19 to 30 costs 3, -69 to -20 costs 4, -100 to -70 costs 5; below 80 happiness an additional loss applies every 4th hour. Items change the span (one adds 20 hours, a poor item subtracts 24).
- **Death and rebirth**: the partner dies of age, returns as an egg; the tamer level sets how much of its stats carry over; techniques may be lost: ((10 - tamer level) x 2 x number of moves) / 100, rounded. Three lives exist in the game (all three lost lowers tamer level).
- **Tamer level (xp levels)**: raised by finishing the game, flourishing the town, raising an ultimate (certain), raising a champion (20%), winning ranked fights (B 10%, A 20%, S 30%) and a full-happiness year-end (5%); lowered by losing all three lives, feeding the bad chips (10%), a too-low-rank tournament (30%), floor mess (1%), skipped sleep (1%) and a negative-happiness year-end (10%).
- **Feeding and hunger**: energy drains once per game hour; favourite food gives 40% more energy and +2 happiness; a full partner refuses its favourite food 20% of the time; training adds 1 to hunger use.
- **Toilet and mess (pet care)**: a creature makes a mess every 3 hours (fresh), 4 (rookie), 6 (champion, ultimate); the US version doubles the gap after a toilet or world-map mess. The window to reach a toilet is 12 s at discipline 0 and 72 s at discipline 100. A floor mess costs -10 happiness, -5 discipline, a care mistake and +1 virus bar.
- **Care mistakes (virtual pet)**: a mess on the floor, a hunger timer running out, not sleeping by wake time; counter resets at each evolution.
- **Sleep schedule**: six sleep patterns by form and mood (for example sleepy 16:00-1:00, 19:00-4:00, 22:00-7:00, 2:00-11:00, 7:00-16:00, 10:00-19:00); fresh forms sleep 1 of every 4 hours, in-training 3 of every 10. Fatigue rises 0.3 x tiredness a minute; sleeping heals magic and health and lowers tiredness (a rest pillow adds 20%).
- **Tiredness (life needs)**: 0-100; 80 or more is "tired"; tired costs 2 happiness per 5 minutes and training while tired costs 4 happiness and 3 discipline; training at 100 gives only 1 point. Battle adds 5 (10 at 0 magic, 2 for running).
- **Discipline and happiness (virtual pet)**: discipline 0-100, happiness -100 to 100. Praise: happiness +floor(discipline x 0.1) + 2 and always -5 discipline. A fair scold (US): happiness +3, discipline +8; an unfair scold: happiness -10, discipline +2. High happiness lengthens life but lowers obedience; high discipline shortens life but raises obedience.
- **Weight (new mechanic)**: sleeping loses a tenth of default weight; a mess loses a quarter of its size plus 0-3; zero energy drops 1 every 10 minutes; evolution needs weight within 5 of the target.
- **Liked and disliked places (new mechanic)**: each form likes and dislikes areas: liked +1 happiness and -2 tiredness per hour; disliked -1 happiness and +1 tiredness.
- **Sickness and injury (status effects)**: injury chance in battle is tiredness minus health ratio; injury and sickness are cured by bandage (400), medicine (1200) or a clinic (300 per cure); sick hours add 5 tiredness.

### Training and stats
- **Gym training (stats)**: training raises one stat per session: hour rates health +10, magic +7, offence +9, defence +9, speed +8, brains +6. Formula: floor(base x upgrade factor) x item factor. Form preference +-10% by stat (-20% for a filthy form); level -10% fresh and in-training, 0 rookie, +10% champion, +20% ultimate.
- **Training upgrades**: a manual +10%; helper trainers +20% to three stats each; 10 gym trainings in early forms +20%; boost foods +20% to +50% for 6 clock hours.
- **Bonus try (nested mini game)**: after a session a mini-challenge: lose x0.5, different logo x2, same logo x4, rare jackpot x10 (50% impossible, 40% normal, 10% jackpot chance).
- **Battle stat gain (stats)**: after a fight stats may rise; enemy count factor 1 / 1.2 / 1.6 for 1 / 2 / 3 foes; if your stat is lower than the foe's: gain 1 + (foe stat x factor - 1) / your stat; otherwise a percent chance = foe stat x factor x 100 / your stat. Backup chances by what you did: damage taken raises health, attacks raise magic and offence, heavy hits raise defence (a heavy hit is at least 20% of max health).
- **Evolution stat gain**: reference stat below the form's table: gain (ref - current) / 2; else ref / 10. Falling to a weak form loses 20% (Numemon-type) or 50% (Sukamon-type) of stats.

### Evolution
- **Four requirement groups, three must hold (evolution)**: stats, weight, care mistakes, bonus. Bonus = a happiness or discipline minimum, a count of techniques, a win count, or a specific recruit.
- **Minimum time per stage (evolution)**: fresh to in-training 6 h; in-training to rookie 24 h; rookie to champion 72 h; champion to ultimate 144 h; sleeping adds 1, 3 or 9 hours to the first three timers.
- **Forced forms (evolution)**: a rookie that waits 96 h or more is forced to the weakest champion form; a champion hitting exactly 360 h turns into a rare form.
- **Item evolutions**: some ultimates come from an item, gaining no lifespan bonus; two event items are noted for two forms (memory for names).
- **Form count (evolution)**: 61 partner-capable forms are listed by Wikimon (obtainable Digimon).

### Combat
- **Real-time automatic fight**: the partner picks its own moves; the player sends commands whose number per fight depends on brains; there is a "your call" mode that gives the partner full choice, forced in some boss fights.
- **Command set (squad command)**: attack, back off, change target, run away, plus items (memory for exact order).
- **Hit chance (dice)**: move accuracy minus a penalty from the foe's and the attacker's speed; a block is possible.
- **Techniques (special abilities)**: learned by watching enemies use them (the most common route) or from trainers; three or four slots and a finisher in slot 4 that must match (memory for slot count).
- **Finisher bar (atb gauge)**: charge target = 3000 - speed; +1 per 1/20 s; +4% of target per cast; +6% when an attack is blocked; blocks give attacker 12% and defender 6%.
- **Ranked arena fights**: arena fights rank S / A / B and do not count for evolution battle counts.
- **Flee (new mechanic)**: the player can order run; fleeing adds only 2 tiredness.

### Town and economy
- **Recruiting (move in)**: beaten or helped wild creatures join the town (50 listed in one count; 51 shown). Many take a job: shop, bank, clinic, restaurant, arena, curling, treasure hunt, transport.
- **Prosperity (new mechanic)**: recruits that do nothing still raise the town's prosperity points; full prosperity is an ending requirement (memory).
- **Shops**: small shop from one recruit; large shop from any shopkeeper; stock rotates by clock (four shopkeepers on 6-hour shifts); a secret shop opens with four recruits; three shopkeepers add a card vending machine.
- **Bank (new mechanic)**: stores up to 99 of each item.
- **Meat farm (farm animals)**: free food each day: 3 pieces with a 10% chance of 5.
- **Restaurant (new mechanic)**: meals of egg type give random stat packages (about 33% each outcome); prices 1000 / 2500 / 5000.
- **Treasure hunt (treasure maps)**: 3-day plan for 1000, 10-day for 5000; reward fixed at purchase.
- **Curling mini-game (power shot)**: costs one fish; a rare reward creature appears 12.5% of rounds.
- **Dirt-carrying job (cargo delivery)**: each trip +50 health, +5 offence, +5 defence, +500 money.
- **Bulletin boards and elder guide (dialogue)**: boards tell you which recruits are left; an elder and his assistant guide you.

### Saving and UI
- **Memory-card save (save slots)** at a save spot; stats, clock and town saved; load restarts at the clock time.
- **Status menu (stats)**: six stats, tiredness, happiness, discipline, weight, mistakes, hunger, lifespan.
- **Bits (money)** drive shops; items stack up to 99 in the bank.

## 3. Themes and features

- A cheerful toy-like island with a ring of themed zones: forest, factory, sewer, cemetery, ice, mountain, jungle, swamp, desert-like canyon.
- A caring-for-a-pet tone: failure means your pet is fatter, sicker or dies of old age, not a game over.
- A broken island where creatures forgot who they are because of a crisis; recruiting is rehabilitation.
- A town that is empty at the start and fills with shops, a clinic and a game hall.
- A final mountain with a mechanical dragon boss (memory).
- Tiny mini-games (curling, gym tries, treasure hunting) between the main loop.
- A rotating cast of weirdly named creature forms, some fun and some insulting (the "bad" forms that fail the care check).

## 4. Level layout and count

- **Zones**: about 15 named zone pages on one guide site (including the town); one island with a central town, zones around it joined by gates and doors. Wikimon lists 9 main outdoor regions (Wikimon).
- **Shape**: a hub town and linear to branching zones; zones are small walkable rooms or rings with encounters on the path; no minimap (memory).
- **Gating**: by recruits (a shop recruit unlocks the secret shop; a hidden guard recruit opens a path), notices on boards, items and your partner's form; later zones need a stronger partner.
- **Pacing**: first an infant at home, early zones for rookies, mid-game champions, the end zone for an ultimate; a new partner after death restarts the stat climb faster because of carry-over.
- **Run length**: 15 game days per partner; a full run spans several partners (memory for hours of play).
- **Sleep and time loops**: the clock forces rests; each stage has a minimum time, so the run is paced by the clock, not just by skill.
- **Rest points**: a bed or a pillow and the toilets in the town; a clinic; recovery inside areas by sleeping.

**Units in play order** (the original's own units; sources in section 10). The island's zones grouped in the order a first partner usually meets them (the order is from memory; Wikimon gives 9 main outdoor regions):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | The empty hub town at the island's middle and the first forest beside it | the town and about 4-6 forest screens (memory) | about 30-60 minutes (memory) | Hatching, feeding, the toilet, sleep, the first fights and the first recruits, the gym |
| 2 | Early outer zones: forests, a beach and grassland, a factory | about 4 zones (memory) | about 4-6 hours (memory) | Rookie and first champion forms, shops and the clinic opening, group fights |
| 3 | Middle zones: an ice zone, a sewer, a swamp, a cemetery, a jungle | about 5 zones (memory) | about 6-10 hours (memory) | Zones closed to some forms, area guardians, night-only creatures, poison |
| 4 | Late zones: a canyon and a mountain | about 2-3 zones (memory) | about 5-8 hours (memory) | Ultimate forms, the arena ranks, transport and the ferry |
| 5 | The end mountain and its final boss | 1 zone (memory) | about 1-2 hours (memory) | The multi-form final boss and the ending |

**Unit 1 for our build**: unit 1, the empty hub town at the island's middle and the forest beside it, the town plus about 4-6 forest screens of about 30 x 30 m each (memory), about 30-60 minutes first time (memory).

## 5. Everything with AI

Original names are used only to say what is replaced. Every replacement is a different thing (colour, kind, name). Health and damage are classes. Behaviours are grouped into patterns.

### Partner stage patterns (the player's own creature, played by AI in fights)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Fresh form (egg-born blob; four versions) | Cannot fight; sleeps 1 in 4 hours; mess every 3 h; lives 6 h; base stats ~90-120 health, 100-140 magic | **Gel egg-pup** [`slime`], four colours |
| P2 | In-training form (small, plump) | 7 awake / 3 asleep; no techniques at first; 24 h minimum; weak fighting | **Sprout pup** [`spore_puff`] |
| P3 | Rookie forms (animal-like, 6-8 shapes by egg) | Obeys by brains; learns techniques by watching; mess every 4 h; 72 h minimum to champion; combat-capable | **Cub, bird chick, beetle, lizard** [`wolf`, `bird`, `giant_beetle`, `goblin`] recoloured |
| P4 | Champion forms (about 15) | Mess every 6 h; evolution tests stats / weight / mistakes / bonus; 144 h minimum to ultimate | **Armoured forms** [`knight_enemy`, `stone_golem`, `wyrm`, `yeti`, `scorpion`] |
| P5 | Ultimate forms (a few) | +96 lifespan if natural; hardest requirements | **Great forms** [`armoured_ogre`, `gargoyle`, `mech_walker`] |
| P6 | Weak champion form (neglect result) | Forced at 96 h rookie; eats own mess; weak stats; -20% stats on exit | **Sludge heap** [`slime`, grey-green] |
| P7 | Filth form | Eats mess; -50% stats on exit; training -20% | **Rubbish lump** [`trash_bin` as body, new model] |
| P8 | Time-out form | Champion at exactly 360 h | **Hover saucer** [`tiny_ufo`] |

### Wild enemies by behaviour pattern

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| W1 | Weak small wanderers on the early paths | Walk a short loop on the map; fight starts on contact; basic bite, 1 foe; stat gain factor 1.0; recruitable by winning | **Nibbler** [`rat`] |
| W2 | Tech users (magic bolt, fire, ice, electric rookies) | Fire techs that cost magic; stop when magic is out; hit chance falls with speed gap | **Spark sprite** [`fire_sprite`] |
| W3 | Bruisers (melee champions) | Close range, heavy hits at least 20% of health; slower | **Rock bruiser** [`orc_brute`] |
| W4 | Fast evasive biters | Speed-based block and dodge; low health | **Needle wasps** [`wasp_swarm`] |
| W5 | Flyers | Strike from range, retreat; area at the cave rooms (memory) | **Gale wing** [`gargoyle`, recoloured] |
| W6 | Group fights (2-3 foes) | Stat gain factor 1.2 for 2, 1.6 for 3; they gang one target | **Pack of three** [`shadow_hound`] |
| W7 | Armoured machines (factory zone) | Defence-heavy, high health, slow, immune to some techs (memory) | **Cog guard** [`robot_guard`] |
| W8 | Ghost and undead (cemetery) | Status or drain moves (memory); appear at night (memory) | **Dust wraith** [`ghost`], [`wraith`] |
| W9 | Ice and fire zone natives | Techs match the zone; a tolerant partner can walk there | **Frost imp** [`ice_elemental`], **Cinder bat** [`bat`] |
| W10 | Sewer and swamp natives | Poison techs (memory); mess puddles | **Bog gator** [`sewer_gator`] |
| W11 | Plant ambushers | Rooted; hits on touch; recruits join as plant shopkeepers | **Pod bloom** [`carnivorous_plant`] |
| W12 | Mimics and tricksters | Pretend to be an item (memory) | **Chest crawler** [`treasure_mimic`] |

### Bosses and special foes

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Area guardians (about 8, each guards a path and joins after a fight) | Forced "your call" in some; higher stats than the zone; recruit unlocks the next path | one big [`stone_golem`], [`armoured_ogre`], [`spider_queen`], [`jellyfish`] each recoloured |
| B2 | Mad-machine boss in the end mountain (memory) | Multi-form end boss, stronger than any ultimate (memory) | **Iron serpent** [`mech_walker`] |
| B3 | Pirate / rock-star type trader foe (the item trader who gets recruited) | Fights then sells a 50,000-money item | [`s_rocker`] |
| B4 | Strong spawn at the arena (S-rank) | Rank by win; tougher opponents ladder | [`knight_enemy`] ladder |

### Town people (AI that stands and does a job)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | Elder guide and assistant | Tells you who to recruit; gives the first quest | [`s_granny`], [`s_wizard`] |
| N2 | Shopkeepers (small, large, secret; 4 on 6 h shifts) | Stock rotates by hour: 18:00-0:00, 0:00-6:00, 6:00-12:00, 12:00-18:00 | [`h_farmer`], [`s_chef`], [`s_pirate`], [`s_gamer`] |
| N3 | Clinic worker | Bandage 400, medicine 1200, cure 300; -20 tiredness per hour | [`h_healer`] |
| N4 | Bank clerk | 99 of each item | [`s_worker`] |
| N5 | Restaurant cooks (two kinds, 20% and 10% appear) | Meal prices 1000-5000; egg-type outcomes | [`s_chef`] |
| N6 | Arena host | Rank fights S / A / B | [`h_fighter`] |
| N7 | Transport flyer, ferry whale | 1000-2500 per ride | [`gargoyle`] flyer, [`wyrm`] |
| N8 | Treasure digger, curling penguin | Plans 1000 / 5000; one fish per throw | [`crab`], [`yeti`] |
| N9 | Helper trainers (+20% to three stats) | Recruits that act as trainers | [`h_marine`], [`h_rookie`] |
| N10 | Mess-eater and sewer shopkeeper | Sells enemy-repel and health shoes at night (memory) | [`goblin`] |

## 6. Goals and achievements

- **Goal**: raise partners strong enough to clear every zone, recruit the island's creatures and save the island.
- **Win**: reach the end mountain, defeat the final boss, and recruit the whole town (memory for exact flags).
- **Lose**: no hard game over; death of old age resets the egg; three lives all lost lowers the tamer level.
- **Side goals**: raise every evolution form, fill the town, finish the arena ranks, win curling jackpots, keep happiness high.

**Unit 1 must-complete** (each one a check can tell is done):
- Hatch the first partner from its egg.
- Feed it 3 times and get it to a toilet once.
- Win 3 fights in the forest.
- Recruit the first creature to the town.
- Finish one gym training session.

Achievement kinds:
1. Hatch the first partner.
2. Feed it its favourite food.
3. Win the first fight.
4. Praise and scold correctly (a fair scold).
5. Use the toilet before a floor mess.
6. First evolution to a rookie.
7. First champion.
8. First ultimate by natural evolution.
9. Evolve into the bad form on purpose.
10. Recruit 10, 25, 50 residents.
11. Open each service building (shop, clinic, bank, arena, ferry, restaurant).
12. Win an S-rank arena fight.
13. Win the curling jackpot.
14. Carry dirt for 10 trips.
15. Reach 999 in a stat.
16. Live a full 15 days.
17. Win with no care mistakes in a form.
18. Learn 10 techniques.
19. Raise a partner after a death with the carry-over.
20. Finish the game.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, "Digimon", "Digivolve", "Tamer", "Digital world" | Our title, "kin", "grow-up", "keeper"; prompt title in `prompts.json` |
| All 60+ creature names and designs (egg forms, Agumon-style rookies, Numemon, Sukamon, the final machine) | Pattern names in section 5; new designs from the models listed (`creatures.json`) |
| Town and place names (File City, Native Forest and so on) and zone themes | invented names in `worldgen` zone names |
| Jijimon, Angemon and every recruit character | Section 5 stand-ins and new names |
| The exact evolution tree and its requirements table | Our own tree with the same four rule groups and different numbers |
| The exact technique list and numbers | Our own list; counts only |
| Item names (SuperCarrot, Digipine, Chain Melon, etc.) and bits currency | Our own food and currency names |
| The island map and its gate order | Style, rules and counts only (section 4) |
| Music, jingles, cries, the V-pet sprite look | Our own sounds and PS1 models |
| The curling and training mini-games | Our own mini-games with the same rules class |

Not-allowed list for a building agent: do not name any creature, place or item with an original name; do not copy the evolution table, the technique list, the recruit order or the zone layout; do not reuse the egg shapes or the mascot-style lead creature; do not call anything a "digi-" anything.

## 8. Match against what we already have

Base it would run on: the **walking sim** with `"combat"`, the squad base (an ally that fights, orders), the world clock, residents (moving in, schedules), conversations, the pack's wallet and shops, the character build, status effects, boss phases and save slots (WHAT_WE_HAVE sections 1-7; rescored 30 Nov 2026). Still missing: a partner's own care loop (pet care and evolve exist only as unwired logic), the stat table on an ally, evolution rules.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person follow view | orbit camera | 80 | Data |
| M2 Battle arena view | boss `arena` circle, lock-on camera | 50 | A ring for every fight |
| M3 Free walking | walking-sim mover | 80 | Speed tuning only |
| M4 Zone restrictions by form | flag doors, trigger `flag` rules | 50 | A form flag |
| M5 Fast travel | `fast_travel` (extras_f) | 80 | A fee |
| M6 Day clock | world clock (walking sim) | 80 | Data |
| M7 Five life stages | `transform-evolve` (extras_a, not wired) | 20 | Wire it to the ally |
| M8 Six stats and caps | character build stats (player only) | 50 | Stats on the ally |
| M9 Lifespan with happiness penalty | world clock, `pet_care` (not wired) | 20 | Life counter per clock hour |
| M10 Death to egg with carry-over | run meta-progression keeps values between runs | 20 | Egg restart with a stat share |
| M11 Tamer level | character build levels and xp sources | 60 | Its own sources |
| M12 Hunger and food | hunger and eating (`survival.cpp`) | 55 | Apply to the partner, not the player; favourite food |
| M13 Toilet and mess | `pet_care` clean (not wired) | 20 | Mess timer and a toilet prop |
| M14 Care mistakes | none | 0 | Counter reset per evolution |
| M15 Sleep schedule and fatigue | residents' energy need and schedules | 50 | On the ally |
| M16 Discipline and happiness | residents' mood | 30 | Two bars; praise and scold |
| M17 Weight | none | 0 | Number with ranges |
| M18 Liked and disliked areas | area names, status effects in zones | 20 | Per-zone mood |
| M19 Injury and sickness | status effects, cures by item, healing items | 60 | Clinic cure |
| M20 Gym training | character build xp sources | 20 | Training room |
| M21 Training formulas | effects as data | 30 | Formula in data |
| M22 Battle stat gain | character build xp from kills | 30 | Per-stat gain rule |
| M23 Evolution rules (3 of 4) | `transform-evolve` (not wired) | 20 | Rule check |
| M24 Stage time minimums | trigger `timer` rules | 30 | Per-stage timers |
| M25 Forced forms | trigger `timer` rules | 30 | Form swap |
| M26 Auto-fight with commands | squad ally fights alone, orders FOLLOW / HOLD / ATTACK | 60 | Brains-limited command count |
| M27 Hit chance by speed | `critical_hits`, dice | 30 | Roll formula |
| M28 Techniques from watching | none | 0 | Learn flag on seeing an enemy move |
| M29 Finisher bar | `active_time` gauge (extras_i) | 60 | On the ally |
| M30 Arena ranks | match shell rounds, high scores | 40 | Rank ladder |
| M31 Recruiting | residents `arrives` on a flag | 60 | A win sets the flag |
| M32 Shops that rotate | pack shops, world clock | 50 | Stock by the hour |
| M33 Bank, 99 stack | pack `stack` | 60 | A bank store |
| M34 Meat farm | `farm` animals give produce when ready | 70 | Daily count |
| M35 Restaurant random stats | `random_events`, shops | 40 | Roll on buying |
| M36 Treasure hunt plan | `treasure_maps` (extras_j) | 40 | Timed plan |
| M37 Curling mini-game | physics bodies, aimed power shot, goal zones | 60 | Ice friction |
| M38 Dirt-carrying job | quests, `cargo_delivery` (extras_b) | 50 | Stat reward |
| M39 Prosperity of the town | residents count (`residents` ui value) | 60 | Points per recruit |
| M40 Bulletin boards, elder hint | conversations, adventure `read` spots | 80 | Data |
| M41 Save | save slots (clock and residents kept) | 80 | Add the partner |
| M42 Status menu | character screen, HUD widgets | 70 | The partner's sheet |
| M43 Money | pack wallet | 80 | Data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 Fresh forms | `slime`, squad ally | 30 | Care loop missing |
| P2 In-training forms | `spore_puff`, squad ally | 30 | Care loop missing |
| P3 Rookie forms | squad ally with health and damage | 50 | Stats and techniques |
| P4 Champion forms | squad ally | 50 | Form swap |
| P5 Ultimate forms | squad ally | 50 | Form swap |
| P6 Weak form | squad ally | 20 | Forced-form rule |
| P7 Filth form | new model | 5 | New trash lump |
| P8 Time-out form | squad ally | 20 | Timer rule |
| W1 Early wanderers | walking-sim combat creatures | 80 | Data |
| W2 Tech users | ranged kinds, data attacks, effects | 60 | Magic cost |
| W3 Bruisers | melee creatures, data attacks | 80 | Data |
| W4 Fast biters | combat creatures, speed data | 60 | Dodge |
| W5 Flyers | nav `fly` movers | 60 | Strike and retreat |
| W6 Groups | waves, nav packs | 80 | Data |
| W7 Armoured machines | boss `armour`, effect `immune` | 60 | Defence stat |
| W8 Ghosts | effect bites, clock | 60 | Night only |
| W9 Ice and fire natives | combat spawn kinds per level | 60 | Zone tolerance |
| W10 Sewer natives | poison effect bite | 80 | Data |
| W11 Plant ambushers | still creature with data attacks | 50 | Rooted |
| W12 Mimics | `treasure_mimic` | 25 | Disguise rule |
| B1 Area guardians | boss phases, boss `flag` on defeat | 80 | Data |
| B2 End boss | boss phases | 70 | Form changes |
| B3 Trader foe | boss, then a shop on its flag | 50 | Data |
| B4 Arena ladder | match shell rounds | 30 | Ranked ladder |
| N1 Elder guide | conversations people | 80 | Data |
| N2 Shopkeepers | talk people, pack shops, residents' schedules | 70 | Shifts |
| N3 Clinic | shop selling healing items, effect cures | 60 | Cure action |
| N4 Bank | chest | 40 | Stack 99 |
| N5 Restaurant | shop, `random_events` | 30 | Random meals |
| N6 Arena host | talk person, match shell | 40 | Rank rules |
| N7 Transport | `fast_travel`, talk | 60 | Fee |
| N8 Treasure and curling | talk people | 30 | Mini-game hosts |
| N9 Helper trainers | talk `do` effects | 30 | Training boost |
| N10 Sewer trader | residents' schedule, shop | 60 | Night-only stock |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Hub town plus zones | fixed levels, level chain, `fast_travel` | 50 | Hub and zone levels |
| F2 15 zones with themes | worldgen biomes, area names | 40 | Zone records |
| F3 Zone gating by recruits | flag doors | 60 | Recruit flags |
| F4 Pace by clock | world clock | 50 | Lifespan |
| F5 Title and continue | main menu | 90 | Data change |
| F6 Sound and music | 54 sound ids, 2 loops | 70 | Mood loops missing |
| F7 TV picture size | 276 x 191 PS1 picture | 80 | Everything reads at this size |
| F8 Achievements | achievements list | 80 | New list in data |
| F9 Auto-player | squad and residents auto-players | 30 | Care for a partner |
| F10 Mini-games | physics shot, `nested_games` panels | 40 | Several small rules |
| F11 Unit 1 hub town and the first forest | fixed level, residents, combat creatures | 50 | Lay the town and forest |

Counts: mechanics 43, AI things 34 (8 partner, 12 wild, 4 boss, 10 town people), features 11; total 88.
At 80 or more: 16 of 88 (18%): M1, M3, M5, M6, M40, M41, M43, W1, W3, W6, W10, B1, N1, F5, F7, F8.

## 9. To build (everything under 80)

Code:
1. **Partner record and care loop**: stage, six stats, hunger, mess, sleep, tiredness, discipline, happiness, weight, care mistakes, lifespan, injury, praise and scold, toilet. Lifts M7-M19, M42, P1-P8.
2. **Evolution and rebirth**: 3-of-4 rule check, stage timers, forced forms, egg restart with carry-over, tamer level. Lifts M10, M11, M23-M25.
3. **Command fight**: real-time arena, brains-limited commands, hit by speed, techniques learned by watching, finisher bar, ranks, battle stat gain. Lifts M2, M22, M26-M30, W1-W12, B1-B4.
4. **Training rooms and mini-games**: gym, bonus try, curling, treasure hunt, dirt job. Lifts M20, M21, M36-M38, F10.
5. **Town growth**: recruit after a win, jobs, shops by clock, bank, clinic, ferry, prosperity, money. Lifts M31-M35, M39, M43, N1-N10.
6. **Lifespan on the clock** (the day clock and text boxes now exist). Lifts F4.
7. **Save grows** with the partner.
8. **Care bot**: the auto-player must feed, sleep, toilet and train a partner. Lifts F9.

Model / art:
- Partner stage models exist; picture wanted: a sheet of the four egg-born blobs and their next-stage cubs in one palette family.
- New model: **Rubbish lump** (a gooey heap with flies); picture wanted: concept art.
- Toilet prop, training-room props, mess pile: small props, new.
- Eight zone entrance arch kits, recoloured from `goal_arch`.

## 10. Not verified

Looked up (site names only): the shared community mechanics document (lifespan, care mistakes, discipline, happiness, weight, sleep, training formulas, tamer level, evolution timing and rules, combat finisher, battle stat gains, town shops, recruit rules); Wikipedia (five stages, numemon-style weak form, recruiting, shops); Wikimon (nine main regions, 61 obtainable forms); Almar's Guides recruit page (50 or 51 recruits, 15 zone pages); search summaries (command set, brains limits, forced "your call" boss fights). Fandom, StrategyWiki, GameFAQs and Giant Bomb were not used.

Still from memory: camera details, exact command order, technique slot count, enemy move lists and the exact enemy kinds per zone, final boss form details, ending flags, hours of play, items' names, whether ghosts appear only at night, mimic behaviour, poison in the sewer, the checks on exact area restrictions, and the number of techniques in the game. The AI patterns in section 5 are grouped from general knowledge, not from a full enemy list.

Our project: all from WHAT_WE_HAVE; none of the code was opened.

Owner decisions flagged: the care-and-evolve pet loop and the named-creature roster are the game's trademark; here the behaviour is kept and the looks and names replaced.
Deepen pass (30 Nov 2026): no new lookup beyond the file's sources (Wikimon's 9 regions); the zone order, sizes and every minute figure in the unit table are (memory). Added the unit table, unit 1 line, a Goal line, unit 1 must-complete, row F11; tagged 36 section 2 names (29 mapped, 7 new mechanic). Rescored 76 stale rows against WHAT_WE_HAVE (squad allies and orders, world clock, residents, conversations, pack, character build, status effects, boss phases, fast travel, physics shot, save slots) and corrected section 8's base line: 4.6% -> 18%.
