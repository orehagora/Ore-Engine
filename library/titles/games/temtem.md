# Breakdown: Temtem (2020 early access, 1.0 on 6 Sep 2022; single player, other tamers are AI)

Facts came from the temtem.wiki.gg wiki (types, stamina, squad, priority, combat, techniques, traits, conditions,
stats, taming, breeding, luma, evolution, experience, dojo, Saipark, Omninesia, islands, Tamer's Paradise, Temporium,
All Temtem, Clan Belsoto) and Wikipedia. Our side comes from `library/titles/WHAT_WE_HAVE.md`. The online side
(shared world, trade house, ranked matches, battle pass, Swarm and Showdown spin-offs) is not scored; the AI takes
the place of every other player. Numbers marked "(memory)" were not confirmed.

## 1. Core idea

A creature-collecting adventure: you travel across floating islands as a young tamer, meet wild creatures, tame them
with cards and build a squad of up to six. Every fight is a turn-based two-against-two: each creature picks one of
four techniques, each technique costs stamina (overspend and it hurts itself and must rest), is slowed by a "hold"
cool-down, and may gain an extra effect when the partner beside it is a certain type. Twelve types with a double or
half damage chart, status conditions, two traits per species and hidden stat values give the depth. You beat eight
dojo masters and a villain clan, then play an endgame park. What cannot be removed: collecting and taming wild
creatures, the turn-based double battle with type chart, the stamina-and-hold economy, partner synergy, and a squad
that grows through levels and evolution.

## 2. Mechanics

### Camera and view
- **Overworld camera**: a top-down angled view following the player on the island map (memory); no combat in the overworld.
- **Battle screen**: a separate scene showing up to two creatures per side, a four-button technique menu, swap, item and run options.
- **Menus**: TemDeck (storage), squad screen, Tempedia (a seen/caught list), map.

### Movement and world traversal
- **Free walking and running** on island maps; routes, towns, caves, water edges.
- **Traversal gear gating areas**: one-off tools (a "rock-hopping hook", "gravitonic piolets", slingshot and similar) open shortcuts and cut-off areas; a lift, cableways and airships link islets.
- **Fast travel by airship and Temporium points** (memory on exact rules).
- **Water and caves** hold their own wild creatures; some wild creatures appear only on a 5% or 10% roll or in the weekly park rotation.

### Combat
- **Turn-based 2 against 2**: each side fields one or two creatures; with one left the fight is 1 against 1 on that side. All actions resolve by effective speed after priority.
- **Four techniques per creature**: each has a type, a class (physical uses ATK vs DEF, special uses SPATK vs SPDEF, or status), a damage value, a stamina cost, a hold and a priority tier.
- **Type chart, 12 types**: Neutral, Wind, Earth, Water, Fire, Nature, Electric, Mental, Digital, Melee, Crystal, Toxic. Effective x2, ineffective x0.5, dual types multiply (x4 and x0.25 possible); an effective and an ineffective cancel. One example confirmed: water hits fire for x2. The rest of the grid was not text-readable (see section 10).
- **Same-type bonus**: using a technique of your own type adds 50%.
- **Priority tiers**: Very Low (after everything, ordered by speed), Low (0.5x speed), Normal (1x), High (1.5x), Very High (1.75x), Ultra (before swaps and card use).
- **Stamina**: each technique subtracts its cost; below the cost you "overexert": HP loss equals the shortfall times a level-scaled factor (2 HP per point at levels 1-25, 3 at 26-50, 4 at 51-75, 5 at 76-100), then you can only rest next turn; you can knock yourself out.
- **Stamina recovery**: end of each turn 5% of the stamina stat total plus 1 (also for creatures swapped out); resting adds 15% (20% + 1 total) but the creature cannot act; stamina fully refills after the battle, HP does not.
- **Hold**: a technique cannot be used until a set number of turns have passed since entering battle; use resets it; some techniques reduce other techniques' holds.
- **Synergy**: some techniques get an extra effect (more power, a status, higher priority) when the partner is a given type; a status named Isolated switches synergy off.
- **Targeting kinds**: self, one creature, one team, all, all but the user, partner, and combinations.
- **Stat stages**: ATK, DEF, SPATK, SPDEF, SPD go from -8 to +8, 25% of the original per stage (+8 is 300%, -8 is 33%); HP and stamina are not staged.
- **Status conditions**: up to two at once, a new one pushes out the oldest. Negative: asleep (cannot attack, wakes when hit; mental types immune), burned (1/16 max HP a turn, ATK and SPATK -30%; fire immune), cold (two = frozen; removes burned), frozen (cannot attack but can rest), exhausted (stamina costs +50%), isolated, poisoned (1/8 max HP a turn; toxic immune), seized (gear off), trapped (cannot swap). Positive: alerted, regenerated (1/10 max HP a turn), evading (next offensive technique does nothing), immune, invigorated (stamina costs -50%). Neutral: nullified. Other: doomed (faints when the counter reaches 0).
- **Traits**: every species has two possible traits; one is held; they stay in the same slot after evolution; passive effects such as a +15% damage boost for a type, blocking negative stat drops, halving damage from a type, reflecting damage from special hits, disabling all traits for the first 3 turns.
- **Swapping**: allowed in casual and tamer battles; swapped creatures still regain stamina.
- **Items in battle**: healing items and cards (not in competitive format).
- **Running away**: only from wild fights, by a formula over HP%, status, type match, level and speed differences and number of tries, rolled against 1-1000; a decoy item always works.
- **Taming**: TemCards (plain 1.0, plus 1.5, double-plus 2.5, park card 2.0); sure catch when the value reaches 140, otherwise four "shakes"; status bonuses (asleep and frozen 1.5, burned and poisoned 1.4, several x1.3, evading and invigorated x0.8); a four-leaf clover x1.2; cards fail against tamers' creatures.
- **Loss**: you are sent to the last Temporium and pay 250 Pansun per wild creature defeated or 250 once per tamer.

### Resources and growth
- **Seven stats**: HP, STA, SPD, ATK, DEF, SPATK, SPDEF.
- **Single values (SV)**: 1-50 hidden per stat, fixed for a creature (raised only by special items).
- **Training values (TV)**: max 1,000 total and 500 per stat, gained from fights.
- **Levels**: cap 100; XP split evenly among the participants; capture adds 50% XP; XP needed e.g. level 1 needs 8, level 50 needs 7,651, level 99 needs 29,701.
- **Tamer level**: the highest level any creature reached; gates trades and money rewards.
- **Evolution**: by level after catching, by an item, by trade, by shrine visited, by 1000 TVs; up to two or three stages; some species do not evolve; you can cancel (+20% XP).
- **Squad and storage**: squad 1-6 creatures; the TemDeck has 10 boxes of 30 (20 with an add-on).
- **Healing**: a station in every Temporium town fully restores HP and stamina, free of charge; items and some techniques also heal.
- **Money**: Pansun for normal buying; Feathers from endgame activities for special goods.
- **Breeding**: pairs must share a type; fertility max 8, one egg uses 1; SV inheritance 40% higher parent, 40% average, 20% lower; egg techniques from parents; 5 minutes for same line or 10 otherwise; hatching 3-30 minutes.
- **Rare variants**: a wild "luma" appears at 1 in 2,000 (bred 1 in 200 with one luma parent, 1 in 20 with two); chaining with a radar raises it to 1 in 200.
- **Weekly park**: a reserve rotates two featured creatures every Monday; one luma catch a week.

### World rules and structure
- **Six floating islands**, each with its own type theme, a dojo or two, a story arc against a villain clan.
- **Eight dojos**: one master each, with a type focus; casual rematch weekly (3,200 Pansun) and a harder disciple rematch (60 x tamer level Pansun plus 96 Feathers, minus 10% per loss, floor 40%).
- **Endgame park**: six activities (a random three-floor tower, an endless wild-battle run, a draft arena, a grit arena with 60 banned species and level 80 rising by 8, a two-player dungeon, a four-opponent gauntlet).
- **Competitive format**: 8 different species per squad, each side bans 2 and picks 5, 30 s turns with a 3-minute reserve, 25-turn limit with tie-breaks.
- **Co-op and trading** (online): dropped; the AI partner and AI tamers stand in.

### Saving and UI
- **Autosave and save points** (memory), a map, a quest log, a Tempedia.
- **Progress meta**: weekly rematch rewards, achievements.

## 3. Themes and features

- **Floating-island archipelago** under a sky theme: tone is bright, adventurous; ours must be a different setting (a chain of stilt-towns above a salt marsh, or a drowned-city reef).
- **Island themes by type**: sea and wind towns, volcanic jungle dojo isles, toxic mining island, desert hills, tech and temples, rainy academic country.
- **A story with a villain clan and a mastermind**: kept only as "a rival organisation with four leaders and a final plan"; the exact plot is not copied.
- **Competitive depth**: hidden stats, breeding, bans.
- **Cute and strange creatures with two-stage or three-stage lines**: ours are our own animals.
- **Weekly rotation and rare variants**: a collecting hook.
- **Endgame play park**: six minigames.

## 4. Level layout and count

- **Six main islands**, each a hand-built map of routes, towns, caves and one or two dojo towns; an endgame island on top. The first island group (Omninesia) alone lists 5 routes, 2 towns, 3 landmarks and 2 dojos (looked up).
- **Dojos**: 8 in all, one master each.
- **Eight dojo masters, four clan leaders (counting the mastermind), four archtamers**: a boss every few hours.
- **Pacing**: the game is a linear chain of islands; gear tools open side areas; wild levels rise with distance.
- **Run length**: the main story about 25-30 hours (memory); endgame open.
- **Rules for ours**: a route is a corridor of encounter zones between two towns; every town has a healing station and a shop; every second island ends in a dojo-style duel; one tool per island opens a shortcut; no map is copied.

## 5. Everything with AI

Health/damage here are not hit points but battle stats. Every species is built on seven base stats plus two traits and four
techniques. The 165 species (looked up) are grouped below by **behaviour
pattern** first, then by type. The pattern assignment per species is a data job (section 9); the patterns are the mechanics a
battle AI and a roster need.

### A. Behaviour patterns of the creatures (24)

Each pattern is defined only with confirmed mechanics. "Replacement" gives a body from `WHAT_WE_HAVE.md`; one body is reused
across several patterns with a modifier (colour, part), as the owner's compose-not-variants rule says.

| # | Pattern | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Physical sweeper | Uses ATK techniques; high SPD; aims to knock out before the foe acts | **Dart runner** [`wolf`] |
| P2 | Special attacker | SPATK techniques; low DEF; pays stamina for strong hits | **Spark floater** [`fire_sprite`] |
| P3 | Priority striker | Techniques of High, Very High or Ultra priority act before faster foes | **Quick thief** [`goblin`] |
| P4 | Bulky tank | High HP and DEF, slow; wins by outlasting; often a rest user | **Boulder lumber** [`stone_golem`] |
| P5 | Stamina miser | Cheap techniques, rests when under 20%, never overexerts | **Patient slug** [`slime`] |
| P6 | Glass cannon | Heavy techniques that often overexert: self-damage 2-5 HP per point | **Brittle husk** [`haunted_armour`] |
| P7 | Synergy partner | Chooses techniques that gain effect with the partner's type (power, status or priority) | **Twin bird** [`bird`] (pairs in groups of 2) |
| P8 | Burner and poisoner | Spreads burned (1/16 HP) and poisoned (1/8 HP) to wear foes down; avoids fire and toxic targets (immune) | **Smoulder newt** [`snake`] |
| P9 | Sleep and freeze controller | Applies asleep, cold then frozen; skips mental types (immune to asleep) | **Frost owl** [`ghost`] |
| P10 | Trapper | Applies trapped so the foe cannot swap; then focuses it | **Net spinner** [`spider`] |
| P11 | Debuffer | Lowers foe stat stages down to -8 (33%) | **Hex mite** [`wasp_swarm`] |
| P12 | Buffer / setup | Raises own stages up to +8 (300%), then sweeps | **Rising brute** [`yeti`] |
| P13 | Healer / regenerator | Grants regenerated (1/10 HP a turn) to itself or the partner; heals | **Mender moth** [`bat`] |
| P14 | Evader | Evading status: next offensive technique does nothing; stalls | **Slip eel** [`fish`] |
| P15 | Stamina drainer | Applies exhausted (costs +50%) so the foe overexerts; invigorates itself (-50%) | **Wearing leech** [`rat`] |
| P16 | Hold nuker | Strongest technique has a long hold; opens with setup, fires it once the hold ends | **Slow gunner** [`turret`] |
| P17 | Hold reducer | Support technique that shortens a partner's holds | **Cheer sprite** [`jellyfish`] |
| P18 | Reflector | Trait that damages attackers hit by special (or physical) techniques | **Mirror shell** [`crab`] |
| P19 | Trait disabler | Trait disables all traits for 3 turns on field entry | **Dread boar** [`boar`] |
| P20 | Type adapter | Once per battle changes its second type to the incoming technique's | **Shifting pup** [`snow_slider`] |
| P21 | Doomer | Applies doomed: faints when its counter reaches 0 | **Hour wraith** [`wraith`] |
| P22 | Gear seizer / synergy breaker | Applies seized or isolated to shut off gear and partner synergy | **Static drone** [`security_drone`] |
| P23 | Swap punisher | Ultra priority technique that hits before swaps and cards | **Ambusher** [`scorpion`] |
| P24 | Branching evolver | Species evolves into different forms by gender, shrine or trait; no battle effect | data only |

### B. Roster by type (165 species, primary type; dual-types counted once)

| # | Type | Species (original) | Replacement family |
|---|---|---|---|
| T1 | Neutral | 13 | `goat`, `woolly`, `boar` lines: plain herd animals |
| T2 | Wind | 13 | `bird`, `bat`, `snow_slider`: flyers and gliders |
| T3 | Earth | 14 | `giant_beetle`, `rock_large` golems, `scorpion` |
| T4 | Water | 17 | `fish`, `jellyfish`, `crab`, `snapping_clam` |
| T5 | Fire | 11 | `fire_sprite`, `imp`, `shadow_hound` |
| T6 | Nature | 18 | `mushroom_walker`, `spore_puff`, `carnivorous_plant`, `cactus_creature` |
| T7 | Electric | 13 | `hover_mine`, `tiny_ufo`, `wasp_swarm` |
| T8 | Mental | 14 | `floating_eye`, `ghost`, `wraith` |
| T9 | Digital | 19 | `robot_guard`, `wheel_sentry`, `turret`, `mech_walker` |
| T10 | Melee | 10 | `goblin`, `orc_brute`, `yeti` |
| T11 | Crystal | 12 | `stone_golem`, `gargoyle`, ore props |
| T12 | Toxic | 11 | `snake`, `slime`, `sewer_gator` |

Total 165. Our roster is a smaller set of bases times colour and part modifiers (target: about 36 bases), not 165
hand-made models; the owner decides the size (flagged in section 10).

### C. Wild creature rules (The AI's own decisions)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| W1 | Wild encounter | A fight starts when you walk into a patch (tall grass, cave, water) on a roll (memory); level range by area | Zones that roll on steps |
| W2 | Wild technique choice | Will not use a technique if overexertion would knock itself out unless already exhausted or damaged that turn; avoids self-damaging techniques when HP is too low | Same rule in the battle AI |
| W3 | Wild flee / run | Wild creatures may use the run rule (memory); only you can run from tamers | Skip: wild never flees (flag) |
| W4 | Rare variant and weekly feature | 1 in 2,000 rare skin; park rotation of two species | Colour-modifier chance at 1 in 2,000 |

### D. Other tamers (all AI)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Route tamer | Challenges on sight; cannot be refused; 1-2 creatures (memory); you cannot run, cards fail; rechallenges after your loss; pays Pansun | **Roadside walker** [`h_hunter`, `h_civilian`, `h_explorer`] |
| A2 | Dojo master (8, each a type focus: wind and water, nature and fire, toxic and crystal, neutral and earth, digital and electric, melee, mental, a four-type mixed master) | Fixed squad of that type; weekly casual and disciple rematch at competitive rules; the AI must pick techniques by type and hold | **Hall master** [`h_swordsman`, `h_mage`, `h_fighter`, `h_farmer`...] |
| A3 | Villain clan foot soldiers | Grouped tamers in a base, 2 creatures each | **Cloak guard** [`s_ninja`, `s_worker`] |
| A4 | Clan leaders (4 incl. the mastermind) | Boss squad of full 6 with a theme; no card, no running | **Four chiefs** [`s_queen`, `s_wizard`, `h_agent`, `s_gent`] |
| A5 | Archtamers (4, gauntlet) | One squad against four in a row; loss restarts | **Gauntlet four** [`h_marine`, `h_soldier`, `s_knight`, `h_driver`] |
| A6 | Draft / grit arena opponents and tower holo-tamers | Fixed or drafted squads at level 80+; the AI must pick from a limited roster | Same bodies |
| A7 | Competitive opponent bot | 8-species squad, bans 2, picks 5, 30 s per turn, 25-turn limit; AI must choose by type chart, stamina and hold | Search-based turn chooser |
| A8 | Co-op partner (2-player dungeon) | A second tamer sharing the field | **Partner bot** [`h_trainer`] plays as ally |
| A9 | Shopkeepers, healers, quest givers | Stand and talk; sell | `h_farmer`, `h_healer`, `h_builder` as idle actors |

## 6. Goals and achievements

Win: finish the story chain by beating the dojo masters and the clan, then fill the Tempedia and clear the endgame park.
Lose: all squad creatures faint, which costs a little money and returns you to the last healing town (no game over).

Achievement kinds in our words:
1. Tame your first creature.
2. Tame a set count of species.
3. Fill the Tempedia to a set share.
4. Win a battle against each dojo master.
5. Win without any creature fainting.
6. Win a battle with a super-effective chain.
7. Win through overexertion (knock out with a self-damaging hit).
8. Use a synergy technique for its bonus.
9. Evolve a creature.
10. Evolve one by each method.
11. Reach level 100 with one.
12. Hatch an egg.
13. Breed a perfect-stat creature.
14. Find a rare variant.
15. Win a battle using only one type.
16. Reach each new island.
17. Open each gated area with its tool.
18. Beat the final clan leader.
19. Clear each endgame activity.
20. Win a competitive match against the bot.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Temtem", "Temtem" as the word for creatures, "Tamer" as the player title | Our own creature word and title (`library/prompts.json` record) |
| The 165 species and their names (Mimit, Swali, Gyalis and so on) and designs | Our own roster from section 5 B |
| Island and place names (the Airborne Archipelago, Deniz, Omninesia, Tucma, Kisiwa, Cipanku, Arbury, Mokupuni, Saipark and the rest) | Our own islands and towns |
| The villain clan, its leaders and plot | Our own rival group and plot |
| Dojo masters and names | Our own hall masters |
| Technique list, trait list, gear list, item names | Our own names; mechanics (hold, synergy, stamina) may stay as generic words |
| The six-island theme-to-type mapping as a list | Style kept; our islands use different type mixes |
| Pansun and Feathers (currencies), TemCard, TemDeck, Temporium | Our own words |
| Music and art style | Our PS1 art and our music loops |
| Exact type-chart grid | Our own balanced chart of 12 types (we may reuse the idea of 12 types; the exact list of which type beats which is rebuilt) |
| Stat and level-curve tables | Our own numbers |

Not-allowed list for a building agent: no original names, no species list, no map layouts, no copied technique, trait or item
lists, no story, no art, no music. Generic words (water, fire, stamina, synergy) may stay.

## 8. Match against what we already have

Base: nothing exists for a turn-based creature battler. The **walking sim** (`engine/game/game.cpp`) gives the overworld
(walk, gates, levels, record chain); the **block sandbox** gives creature data (`creatures.json`), taming (feed N times),
xp, achievements, cursor-driven screens (bag and trade list). `WHAT_WE_HAVE.md` section 6 says there is no turn-based play
outside the sandbox screens, so every battle row starts near 0.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Overworld camera | third-person follow in the walking sim | 70 | Raise the offset for an angled view |
| M2 Battle screen | none | 5 | New scene over the TV picture with 2D drawing |
| M3 Menus (squad, deck, Tempedia) | sandbox bag and chest screens with a cursor | 35 | Reuse cursor stack screens |
| M4 Free walking | `game.cpp _move` | 85 | As is |
| M5 Traversal gear gating areas | realm gateways opened by key items | 45 | Same pattern per tool |
| M6 Fast travel / airship | none | 10 | Teleport menu |
| M7 Water and cave zones | flowing water, caves in the voxel world | 35 | Zone tags on the smooth world |
| M8 Turn-based 2 vs 2 | none | 0 | New battle engine |
| M9 Four techniques per creature | `attacks` list per creature in creatures.json | 25 | Move table as data |
| M10 Type chart (12 types, dual types) | none (no damage kinds) | 0 | Data matrix |
| M11 Same-type bonus | none | 0 | One multiplier |
| M12 Priority tiers | none | 0 | Sort key |
| M13 Stamina and overexertion | hunger and `tire()` drained by actions | 25 | Per-creature meter with a self-damage rule |
| M14 Stamina recovery and rest | healing and hunger regen | 25 | Per-turn rule |
| M15 Hold | `reload` and `every` waits on creature attacks | 35 | Turn-based counter |
| M16 Synergy | none | 0 | Partner-type check on technique |
| M17 Targeting kinds | none | 0 | Enum |
| M18 Stat stages | none | 0 | Counter per stat |
| M19 Status conditions (14) | burn in daylight; hurt flash | 15 | Table of effects |
| M20 Traits | creature traits (burns, climb, teleport) as data | 30 | Passive hooks list |
| M21 Swapping | none | 0 | Battle menu |
| M22 Items in battle | food, bow | 10 | Menu items |
| M23 Running away | none | 0 | Formula |
| M24 Taming with cards | `tame_food` feeds times | 30 | Roll formula from HP, status, rate |
| M25 Seven stats, SV, TV | creature health, damage, speed only | 10 | Stat block, hidden values |
| M26 Levels and XP | player xp and levels (10 + 5L) | 40 | Per-creature xp, split among participants |
| M27 Evolution | none | 0 | Species link and triggers |
| M28 Squad and storage | 36-slot bag; pet follows | 15 | Squad list, box screen |
| M29 Healing station | bed heals; water; sleep | 45 | Town station that restores all |
| M30 Loss rule | death bundle and wake at bed | 55 | Wake at last town, lose money |
| M31 Money (Pansun) | no money; barter trades | 15 | Add currency |
| M32 Breeding and eggs | none | 0 | Pair rules and timer |
| M33 Rare variant | none | 0 | Colour chance |
| M34 Weekly rotation | none (no real-time clock) | 0 | Clock-based table |
| M35 Dojo duels and rematch | boss `_boss` for creatures | 5 | Tamer fights as scripts |
| M36 Competitive format | none | 0 | Pick, ban, timer |
| M37 Endgame park activities | none | 0 | Several minigames |
| M38 Co-op partner | none | 0 | AI partner |
| M39 Tamer level | none | 0 | Counter |
| M40 Economy of fights (XP, TVs, money) | xp, drops | 30 | Add TVs |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 Physical sweeper | hostile `wolf` 14/3/2.4 | 10 | Pattern is a battle role, not a field role |
| P2 Special attacker | none | 0 | Role data |
| P3 Priority striker | none | 0 | Needs priority |
| P4 Bulky tank | high-health creatures | 10 | Stat data |
| P5 Stamina miser | none | 0 | Needs stamina |
| P6 Glass cannon | none | 0 | Needs overexertion |
| P7 Synergy partner | none | 0 | Needs synergy |
| P8 Burner and poisoner | burn in daylight | 10 | Needs statuses |
| P9 Sleep and freeze | none | 0 | Needs statuses |
| P10 Trapper | none | 0 | Status |
| P11 Debuffer | none | 0 | Stages |
| P12 Buffer | none | 0 | Stages |
| P13 Healer | `h_healer` stands, no heal | 5 | Heal move |
| P14 Evader | `teleport` when hit dodges the blow | 15 | Evading status |
| P15 Stamina drainer | none | 0 | Status |
| P16 Hold nuker | windup on data attacks | 20 | Hold counter |
| P17 Hold reducer | none | 0 | Support move |
| P18 Reflector | none | 0 | Trait |
| P19 Trait disabler | none | 0 | Trait |
| P20 Type adapter | none | 0 | Trait |
| P21 Doomer | `lethal` blast | 5 | Counter status |
| P22 Gear seizer | none | 0 | Status |
| P23 Swap punisher | none | 0 | Ultra priority |
| P24 Branching evolver | none | 0 | Data |
| T1-T12 Roster by type (12 families) | finished models for most families (see section 5 B) | 40 | Bodies exist; types, techniques, stats do not |
| W1 Wild encounter | `_try_spawn` spawns near the player | 20 | Zone step roll |
| W2 Wild technique AI | creature AI picks first fitting attack | 20 | Battle AI |
| W3 Wild flee | passive flees when hit | 30 | Rule |
| W4 Rare variant | none | 0 | Modifier |
| A1 Route tamer | `h_*` actors idle; no duels | 20 | Actors that challenge on sight |
| A2 Dojo master | none | 10 | Squad data |
| A3 Clan soldier | none | 10 | Same |
| A4 Clan chief | none | 10 | Same |
| A5 Archtamers | none | 5 | Same |
| A6 Arena opponents | none | 5 | Same |
| A7 Competitive bot | none | 0 | Chooser |
| A8 Co-op partner | none | 0 | Ally AI |
| A9 Shopkeepers, healers | villager barter; `h_healer`, `h_farmer` | 45 | Add a heal and a shop |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Six-island layout | endless world; fixed levels with `next` chain | 40 | Six records chained |
| F2 Dojo count (8) | none | 5 | Eight hand-built arenas |
| F3 Island themes by type | biome words, realms with own sky | 50 | Realm-like zones |
| F4 Gated areas by tools | realm gateways | 45 | Same rule |
| F5 Towns with shops and healing | village cluster, huts, barter | 50 | Town variants |
| F6 Story with villain clan | none | 5 | Few lines of text |
| F7 Tempedia | achievements list; stat tallies | 20 | Seen/caught list |
| F8 Achievements | `achievements.cpp` | 80 | New list |
| F9 Streamer reactions | `REACTS`: win, died | 85 | As is |
| F10 Title, menu, loading | `_menu`, `_loading_screen` | 85 | As is |
| F11 Auto-player | walking-sim bot A* plus a goal loop in sandbox | 25 | Walk routes, pick techniques |
| F12 Music and ambience | `music_walk`, `ambience` | 70 | Reuse |
| F13 Base for the genre | none | 5 | New base: walking sim plus battle scene |

**Counts:** 40 mechanics, 38 AI things (24 patterns, 1 type-family row, 4 wild, 9 tamers), 13 features = 91 rows.
At 80 or more: 4 of 91 (M4, F8, F9, F10): 4%. Under 80: 87.

## 9. To build (everything under 80)

### Code
1. **Turn-based double battle engine**: turn order by priority and speed, damage formula, 12-type chart, same-type bonus, stat stages, targeting (M8 0, M9 25, M10 0, M11 0, M12 0, M17 0, M18 0, M21 0).
2. **Stamina, overexertion, rest and hold** (M13 25, M14 25, M15 35, P5, P6, P16, P17).
3. **Synergy** (M16 0, P7, P22).
4. **Status conditions and traits** (M19 15, M20 30, P8-P15, P18-P21).
5. **Taming, squad and storage, healing station, loss rule** (M24 30, M28 15, M29 45, M30 55, A9 45).
6. **Growth**: stats with hidden values, XP split, evolution (M25 10, M26 40, M27 0).
7. **Encounter zones and wild AI** (W1 20, W2 20, W3 30).
8. **Tamer AI and boss squads**: sight challenge, rematch, dojo masters, chiefs, gauntlet (A1-A6, M35 5).
9. **Battle AI for opponents and the competitive bot** (A7 0, A8 0, M36 0).
10. **Breeding, rare variant, weekly clock** (M32 0, M33 0, M34 0) and endgame park minigames (M37 0).
11. **Battle screen and squad screens** over the TV picture (M2 5, M3 35).
12. **Auto-player that fights**: type-chart chooser and route walker (F11 25).

### Model / art
- A roster of about 36 base creature bodies with part and colour modifiers (T1-T12 40), reusing the finished bodies named above.
- Battle backdrops per type theme (`library/catalog` textures cover grass, sand, rock, snow, mud).
- Small `h_*` tamer actors already exist; creature attack and hit clips are missing (WHAT_WE_HAVE F20-style gap).
- picture wanted: the battle screen with two creatures per side, four technique buttons and a stamina bar, for layout.

## 10. Not verified

- Looked up on temtem.wiki.gg: stamina, squad, priority, combat, techniques, traits, status conditions, stats, taming,
  breeding, luma, evolution, experience, dojo, Saipark, Omninesia, islands, Tamer's Paradise, Temporium, All Temtem (165
  species, per-primary-type counts: 19 digital, 17 water, 18 nature, 13 neutral, 11 toxic, 10 melee, 13 wind, 13 electric,
  14 earth, 11 fire, 12 crystal, 14 mental), Clan Belsoto; Wikipedia for dates and modes. The 165 figure is the wiki's
  count at patch 1.5.2; 1.0's own count was not found.
- From memory or unconfirmed: the exact type-chart grid (the page gave only the water-over-fire example and counts of weaknesses); overworld
  camera angle; how wild encounters trigger (the wiki page 404ed); route tamer team sizes; save points; fast travel
  rules; story length; whether wild creatures can flee; exact trait and technique lists; the number of techniques in
  total; numbers of stages per species.
- The islands' wiki page says six islands and an endgame island was added in 1.0; the Omninesia page says only
  three islets for that island. The dojo page names Mokupuni and Mokopuni inconsistently.
- Our side from `WHAT_WE_HAVE.md` only; no code read.
- Trademark-like behaviour: the stamina-with-overexertion, hold and partner-synergy battle trio is this game's
  signature; mechanics kept, names changed, flagged for the owner. Also flagged: the roster size (165) versus our
  composed set, and whether the owner wants the online features dropped.
