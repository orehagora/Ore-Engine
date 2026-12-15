# Breakdown: Harvest Moon (1996 SNES, first game; single player)

Facts: Wikipedia "Harvest Moon (video game)" (premise, crops, animals, night rule, release dates); a fan wiki on ranchstory.miraheze.org (length, bachelorettes, stamina spring, endings); web-search summaries of review pages (season length, day hours, shipping box, cow rules). Sites that refused or were skipped: Fandom, Giant Bomb, GameFAQs. Numbers not confirmed are marked "(memory)" and listed in section 10. Edition: the first game only. Later-series things left out: horses, dogs as a bonded pet (memory: the first game has a dog, unconfirmed), mines, many crop kinds, a second town, cooking, fishing contests.
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

You inherit a run-down farm. Each day you clear land, plant crops, water, tend chickens and cows, ship goods and talk to townsfolk, then sleep. Four seasons of 30 days each decide what grows. A day ends at dusk and the clock stops after dark, so you only stop when your stamina does. The aim is to build a thriving farm, marry one of the town's women, and have your life judged at the end. Remove the daily care of living animals, the season gate on crops, the stamina limit or the marriage goal and it stops being this game.

## 2. Mechanics

**Camera and view**
- **Top-down 2D**: four-direction walking; indoors in rooms (memory).
- **HUD**: stamina meter, date and time, money, tool held (memory).

**Time and survival**
- **Calendar**: four seasons of 30 days each; each day runs from 6 in the morning to 6 in the evening, then dark and the clock stops (search summary). Whole game is about two and a half years (fan wiki).
- **Stamina**: tools cost stamina; at zero the character gets dizzy and collapses (search summary). Hot spring baths and herbs restore it (summary); about 5 trips in and out restore it (fan wiki).
- **Night**: after dark the bar is the only town place open (Wikipedia).
- **Weather**: rain, storms and a rare hurricane (search summary); hurricanes can destroy things and storms can blow chickens away (Wikipedia).

**Farming**
- **Fields**: clear stones, weeds and stumps; hoe the soil; sow seeds; water every day. Missing water does not kill a crop but stops growth (Wikipedia).
- **Crops by season**: each crop belongs to a season; no cash crops grow in autumn or winter, so the first seasons are spent building livestock (search summary).
- **Sprinklers**: an upgrade that waters for you (fan wiki).
- **Shipping**: crops, eggs and milk go into a collection box; the shipper collects around 4 or 5 in the evening (search summary) and pays by the next morning.

**Animals**
- **Chickens**: feed once a day; they may die outside to storms or wild dogs (Wikipedia).
- **Cows**: feed, talk to and brush once a day; milk quality follows their mood; a cow unfed for a day may sicken and may die if ignored (Wikipedia and summary). A calf matures in about 21 days, then you need a milker from the tool shop (search summary).
- **Wild dogs**: a hazard to animals left outside (Wikipedia).

**Tools and upgrades**
- Hoe, watering can, axe, hammer, sickle and the like (memory: exact set); upgraded free at a pond where a harvest goddess lives (search summary).
- **Power berries**: a rare find that raises your stamina cap (fan wiki).

**People and marriage**
- **Bachelorettes**: five can be married: five named women (fan wiki); one appears at the bar, one asks questions that change affection, another is won with a gift of mushrooms or eggs (search summary). Affection rises by talking and gifts; marriage needs high affection (summary).
- **Marriage and a child**: a home upgrade and later children (fan wiki).

**World and goals**
- **Festivals**: many days of the year hold a festival (flower, new year and others, memory); you dance with the girls (summary).
- **Twenty endings**: the end of the game scores the farm, home, animals and love (fan wiki).
- **Satellaview side version** (1996, four episodes): not our base.

**Saving and UI**
- Save by sleeping or at a set place (memory). Inventory is a rucksack with one item held (memory). Alcohol was renamed "juice" in the English release (Wikipedia).

## 3. Themes and features

- Warm rural life, small town, gentle seasonal change; no enemies.
- Daily chores with a visible reward each morning.
- Animals that depend on your care and can be lost.
- A long goal: marry, grow the farm, earn an ending.
- Many festivals; a hot spring; a goddess pond.

## 4. Level layout and count

- One farm plot with house, barn, chicken house, field and shipping box; one village with about 10 houses and shops, a church, a bar, a tool shop, a flower shop, a ranch, a spring and a mountain (memory).
- Number of fixed places about 15 (memory); no loading levels beyond room doors.
- Our version: one farm and one village of 8 homes, a spring and a bluff, built in our style.
- Progression: no gates; limits are money, season and stamina; the first year gets livestock, the second grows the home and marriage.
- Run length: 2.5 years of 30-day seasons, about 10 hours (memory).

## 5. Everything with AI

Health class: nobody fights. Animals have "health" as care moods.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Villagers (about 15, memory) | Follow a daily path and shop hours (memory); talk once for affection; shop by the clock; church and bar after dark | **New townsfolk**: `h_farmer`, `h_builder`, `h_healer`, `s_granny`, `s_chef`, `s_pupil`, `s_gent`, `s_worker`, `s_maid`, `s_flat` |
| A2 | Five bachelorettes | Affection by talking and gifts; ask questions that raise or lower it; accept a proposal at high affection (summary) | `s_kimono`, `s_maid`, `h_rookie`, `s_bunny`, `h_trainer` placed as different looks; **any five** with new names |
| A3 | Cows | Fed, talked to, brushed; mood sets milk; grow in about 21 days; sicken and die if ignored | `boar`, `woolly`, `goat` as **ridge cows** and **fleeceback** |
| A4 | Chickens | Fed once a day; lay eggs; die if left out in storms or to wild dogs | `bird`, `snow_slider` as **plump hens** |
| A5 | Wild dogs | Attack outside animals at night or in storms (Wikipedia) | `wolf` shape: **ridge hound** |
| A6 | Pet dog and farm helpers | Follows the player (memory) | `rat` small pet **burrow pup** |
| A7 | Shopkeepers | Open and close by the clock and day of week; sell seeds, tools; buy nothing from you | `s_chef`, `s_pirate`, `s_gent` at `market_stall` |
| A8 | Shipper | Visits the box at 4 or 5 in the evening, takes goods | `s_worker` or a cart `cart` |
| A9 | Harvest goddess | Appears at the pond; upgrades tools for free | **Pond spirit**: `ghost` tinted blue |
| A10 | Festival crowd | Everyone gathers at a set place on set days; dance partner | Same townsfolk |
| A11 | Weather and disaster | A weather roll each morning; a hurricane breaks fences and kills loose animals | Rule, not a body |

Roster is small (11 rows); the 20-pattern rule does not apply.

## 6. Goals and achievements

- Goal: after about 2.5 years, an ending is judged from the farm, home, animals, marriage and child (twenty endings). Lose: no fail state; neglect kills animals and costs money.
- Achievements: first crop shipped; ship ten crops in a day; first egg; first milk; a cow reaches adulthood; first rain day; first season finished; first year finished; win a festival game; dance at a festival; first gift; marry; first child; upgrade a tool at the pond; reach the maximum stamina cap; build a sprinkler; own 5 cows; own 10 hens; survive a hurricane with all animals; reach every season's last day; earn every ending kind (long run); clear the whole field in a season.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Harvest Moon" | **Valley Hearth** |
| Hero, grandfather, the five women, every townsperson and their names | Our made-up farmer and townsfolk on `h_*`, `s_*` bodies |
| The harvest goddess and her look | **Pond spirit** (new) |
| The village layout, the farm layout and the shop names | Our own village built from level pieces |
| The festival list and their dates | Our own set, same count (kinds only) |
| The crop list, prices and seed names | Our own crops: kinds (leaf, root, grain, fruit) and our own prices |
| The tool names and their look | **Hoe, can, axe, hammer, sickle** under our own icon set |
| Music and sound | Our `music_walk`, `chest`, `pickup_*`, `door` sounds |
| The alcohol and the bar | Our **tea house** |

Not-allowed list: the title; every character and goddess; the town layout; the festival names and dates; the crop and price lists; the music; the maze of exact twenty ending conditions.

## 8. Match against what we already have

Base it would run on: Block sandbox for daily clock, hunger, farming (hoe, wheat in 4 stages, bread), villagers who go home at night, a trade list, a pet that follows, saving and passive animals. It is first person only and has no calendar, no animals that need care, no tool stamina and no marriage. The walking sim has a third person camera but no farming at all.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down or third-person view | third person `cam.offset` (walking sim) | 35 | Sandbox is first person only |
| M2 Day clock 6 to 6 | sandbox `day` | 55 | Needs a visible clock and a stop after dark |
| M3 30-day seasons | none | 5 | New calendar |
| M4 Stamina | hunger, health | 25 | New meter used by tools |
| M5 Collapse at zero | knocked out, wake at bed | 55 | Adapt |
| M6 Hoe, sow, water daily | hoe, seeds, wheat in 4 stages | 55 | Add water, seasons, more crops |
| M7 Crops by season | none | 5 | New |
| M8 Shipping box | none | 5 | New |
| M9 Cow care | passive animals | 15 | New moods, feeding, milking |
| M10 Chicken care | passive animals | 15 | New eggs and loss rule |
| M11 Tool upgrades at pond | tool tiers | 30 | New free-upgrade rule |
| M12 Sprinklers | none | 0 | New |
| M13 Weather and hurricane | none | 0 | New |
| M14 Affection and gifts | trade list | 15 | New |
| M15 Marriage and child | none | 0 | New |
| M16 Festivals | none | 5 | New events |
| M17 Hot spring | none | 0 | Place plus rule |
| M18 Endings | achievements | 25 | Scored endings new |
| M19 Saving | sandbox save | 80 | One-slot reuse |
| M20 HUD | sandbox HUD | 45 | Add clock and stamina |
| M21 Sound | `chest`, `door`, `pickup_*`, `music_walk` | 85 | Data only |
| M22 Night rule (shops shut) | villager goes home | 55 | Adapt |
| M23 Hunger vs stamina separation | hunger | 30 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Villagers on routines | villager (strolls, night in hut) | 45 | New hourly schedule |
| A2 Bachelorettes | people bodies | 30 | Data per person plus affection |
| A3 Cows | `boar`, `woolly`; passive | 30 | Care needs new |
| A4 Chickens | `bird`; passive | 30 | Eggs, loss |
| A5 Wild dogs | `wolf` hostile | 55 | Targets animals not just the player |
| A6 Pet | tamed pet follows | 70 | Small change |
| A7 Shopkeepers | trade list; villagers | 40 | Hours, prices |
| A8 Shipper | none | 5 | New |
| A9 Pond spirit | `ghost` model | 30 | Dialogue and rule new |
| A10 Festival crowds | villagers | 20 | New gather rule |
| A11 Weather roll | none | 0 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Farm and village | village.cpp, level pieces | 50 | Different layout |
| F2 Year length 2.5 years | day timer | 20 | New calendar |
| F3 Twenty-ending scoring | achievements | 20 | New |
| F4 Main menu, pause | `game.cpp _menu`, `pause_menu` | 85 | Reuse |
| F5 Achievements | `achievements.cpp` | 60 | New counters |
| F6 Auto-player | sandbox bot | 25 | Knows nothing of chores |

Counts: mechanics 23 + AI 11 + features 6 = 40 rows. At 80 or more: 3 of 40 (8%) (M19, M21, F4).

## 9. To build (everything under 80)

**Code**
1. Calendar and clock: 30-day seasons, visible time, stop after dark, weather (lifts M2, M3, M13, F2).
2. Farm loop: water daily, crops by season, shipping box, sprinklers (lifts M6-M8, M12).
3. Animal care: feeding, brushing, moods, eggs and milk, growth, loss rules (lifts M9, M10, A3-A5).
4. Stamina and recovery: meter, collapse, hot spring (lifts M4, M5, M17, M23).
5. People: schedules, affection, gifts, marriage, child, festivals (lifts M14-M16, A1, A2, A7, A10).
6. Endings and achievements (lifts M18, F3, F5).
7. Third-person farm view (lifts M1, M20).
8. Tool upgrades at the pond (lifts M11, A9).
9. Auto-player for chores (lifts F6).

**Model / art**
- New models: pond spirit tint, hen, cow in two shapes, field plot, watering can.
- picture wanted: a morning scene of the farm at 276 x 191 with the farmer, fleeceback and hen.

## 10. Not verified

- Looked up: Wikipedia (premise, crops need water daily, chickens and cows rules, night rule, release dates); a fan wiki (about 2.5 years, five bachelorettes, hot spring stamina, 20 endings, sprinklers, power berries); search summaries of review pages (30-day seasons, 6am-6pm day, shipping pickup time, cow care and 21-day growth, goddess pond upgrades, no cash crops in autumn and winter).
- From memory: tool list, stamina size, village size, festival names and count, dog, save method, run length, the exact bachelorette traits, hurricane frequency.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the living-animal care and the marriage goal are the signature; kept as mechanics, redesigned.
