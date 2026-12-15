# Breakdown: Theme Park (1994, the single-player PC release; console ports noted only where they differ)

Facts came from Wikipedia's article on the game and a web-search digest of fan and archive pages. Anything not confirmed is marked "(memory)".
Our own facts come from `library/titles/WHAT_WE_HAVE.md` (build of 130681b1); no code was opened.

## 1. Core idea

You start with a bare plot of land and some cash, lay footpaths, buy rides, shops and toilets, hire staff, set prices and
research better things. Visitors arrive by bus, wander the paths on their own, spend money and leave. You watch the
money, the queues and the broken rides, and tune the park until it is worth selling for a bigger plot. What cannot go:
the unseen guests who decide for themselves where to go, the money loop (income from entry, goods and rides against wages
and purchases), and the strain of keeping rides repaired and paths clean.

## 2. Mechanics

**Camera and view**
- **Fixed isometric view**: the park is seen from a raised diagonal angle and scrolled with the mouse; turning the view is not in the original (memory).
- **Mouse-driven building**: everything is placed and selected with a pointer and menus; the player has no avatar.

**Movement**
- **Path network (new mechanic)**: guests only walk on laid footpaths; layout decides how well they find rides. The player has no control over guests.
- **Guest buses (new mechanic)**: guests arrive and leave by bus; research can enlarge the buses. Number of buses and capacity are not published (memory).

**Combat (none) and trouble**
- **Vandals (new mechanic)**: unhappy guests can bring thugs who pop balloons, steal food and beat up entertainers. Security guards deal with them.
- **Ride explosion (new mechanic)**: rides need regular maintenance; a long-neglected ride explodes.

**Resources and crafting**
- **Money**: a few hundred thousand pounds at the start (memory for the exact sum). Income is entry tickets, goods and refreshments; costs are rides, shops, staff.
- **Entry price and loans**: the player sets the entry price and may take loans.
- **Shops**: over thirty attractions in total (rides and acts counted together); shops sell food, soft drinks, souvenirs and run games. Recipe tweaks (such as sugar in ice cream) change how often guests return.
- **Research (research tree)**: the player sets how much money goes to research; it unlocks new items, makes rides tougher, makes staff more efficient and enlarges buses. Start set is limited.
- **Negotiation (new mechanic)**: wages and the price of goods are negotiated; failed talks cause strikes or lost deliveries. Full simulation level only.
- **Stocks and shares (new mechanic)**: bought and sold, including shares in other parks. Full simulation level only.
- **Three simulation levels**: full (research, negotiation, stocks), a middle one, and a sandbox without them (middle contents: memory).

**World rules**
- **Staff (new mechanic)**: four kinds: handyman (sweeps paths), mechanic (repairs rides), entertainer, security guard. Too few staff means litter, breakdowns, crime and unhappy guests.
- **Guest needs (population needs)**: hunger, thirst, toilet and boredom exist as needs (memory; the search digest could not confirm exact meters). Toilets and scenery (trees, fountains) can be bought.
- **Ride tuning (new mechanic)**: rides have settings such as speed and capacity (memory).

**Survival and time**
- **Calendar (new mechanic)**: time runs on a calendar; at the end of each year the park is compared with rivals.
- **Selling the park (new mechanic)**: once rich enough the park is auctioned and a new plot elsewhere is bought. Plots differ in economy, weather, terrain and land value.

**Saving and UI**
- **Awards (new mechanic)**: cash prizes and trophies for achievements such as the longest roller coaster.
- **Saving (new mechanic)**: save and load of the park (memory).

## 3. Themes and features

- Seaside-fairground cheerfulness with a business edge: cartoon guests, brass-band jingles, humorous ride names.
- Rides from a bouncy castle and tree house to roller coasters and big wheels; acts such as clowns (the PlayStation port drops two show themes).
- Rival parks and shares in them; strikes, thugs and exploding rides as comic trouble.
- Distinct climates and land values per plot (a desert and a glacier setting appear in the console ports).
- Original sold over 15 million copies on about 18 platforms; Japanese and later remakes exist but are not covered here.

## 4. Level layout and count

- **Layout style**: an open rectangular plot on a tile grid; no fixed puzzle level. Footpaths join an entrance gate and a bus stop to everything.
- **Count**: one plot per park, a chain of plots bought after each sale. Number of plots in the original was not confirmed (memory: a handful of worlds).
- **Gates and pacing**: progress is by money and research, not by locked areas. A park is sold when wealthy enough; no fixed target number was found.
- **Run length**: open-ended; a park takes many in-game years (memory).

**Units in play order** (the original's own units; sources in section 10). The unit is one park on one plot; each sale buys the next plot on a world map. The plot count was not found, so later plots are grouped:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | First park on the free home plot (flat grassy plot) | one plot, a few hundred thousand in cash | about 1-3 hours to a first good year (memory) | paths, the first rides and shops, toilets, staff hire, entry price, the first yearly comparison |
| 2 | First sale and the second plot | one plot | about 1-2 hours (memory) | the auction, choosing a plot by price and economy, a richer research list |
| 3 | Plots with harsher conditions (cold, dry or costly land) | several plots (count memory) | 1-3 hours each (memory) | weather and terrain that change guest numbers, higher land value |
| 4 | Full simulation level on any plot | same plots | adds hours (memory) | negotiation, strikes, stocks and shares in rival parks |
| 5 | Late plots across the whole map | the rest of the map | many hours (memory) | top rides from research, award chasing, the richest economies |

**Unit 1 for our build**: the first park on one flat plot in the sandbox simulation level (no negotiation or shares), through its first in-game year, about 1-2 hours.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Park guests (child, adult, teen kinds, memory) | Arrive by bus, walk paths, pick rides and shops by need and queue length, spend money, litter, leave; unhappy ones may bring thugs; uncontrollable | New model: tinted `h_civilian` bodies with a different hair/hat set, small cartoon proportions (see doubt in 10) |
| E2 | Handyman | Walks assigned zones, sweeps litter, waters/tends scenery (memory) | `h_builder` with a bucket-and-broom look, new tint |
| E3 | Mechanic | Walks to a broken or worn ride and repairs it; paid wages | `h_survivor`, workshop tint |
| E4 | Entertainer | Walks among guests, raises their mood; targeted by thugs | `h_critter` mascot (not the original's costumes) |
| E5 | Security guard | Patrols, chases and removes thugs | `h_soldier`, new tint, no police look |
| E6 | Thugs | Attack, burst balloons, steal food, beat entertainers | `goblin` |
| E7 | Rival parks and share market | Numbers only: yearly comparison, share prices move | no model; a number table |

## 6. Goals and achievements

- **Goal**: grow park value and cash, sell and move to bigger plots.
- **Win**: there is no final win; a park is won when it is worth enough to sell.
- **Lose**: bankruptcy or bank refusal (memory).

**Unit 1 must-complete** (each one a check can tell is done):
- Lay a path from the entrance gate to at least three rides and two shops.
- Hire one of each staff kind.
- Reach a set number of guests in the park on one day (memory: 100 as a fair bar).
- Finish the first in-game year with money above the starting sum.
- Repair a broken ride before it explodes.

- Achievement kinds: first ride built; first profit year; build the longest coaster of a set length; park value reaches a milestone; sell the first park;
  buy the second plot; keep no litter for a season; zero breakdowns for a year; unlock every ride; first shop with a record price;
  hire all four staff kinds; survive a strike; stop a thug raid; own shares in a rival; pay off a loan; reach a guest count in one day; best park of the year;
  buy a new scenic wonder; avoid an explosion for a decade.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Theme Park" and the publisher branding | Prompt-title only; own park name from the record |
| The exact ride, shop and act list (bouncy castle, specific coasters, wheel) | Kinds of building blocks: gentle ride, spinning ride, coaster, drop, dark ride; shops: food, drink, souvenir, game (`library/prompts.json` data, new) |
| Guest, staff and thug looks, mascots | Replacements in section 5 |
| Jingles and sound | Our `music_walk` and sound ids; new music if wanted |
| Specific plots and their names | Generated plots by seed and climate record |
| Real countries and brands for plots or shop goods | Invented regions and goods |

Not-allowed for a building agent: the original's exact ride list and names, guest speech, the ice-cream recipe table, any specific plot, the logo, the music.

## 8. Match against what we already have

Base: neither base fits. Walking sim (one body, no building, no money) and block sandbox (first person, builds 1 m blocks). The nearest start is the block sandbox (placing, inventory, saves, hostile AI) or a new base. A top-down mouse-built management game scores low everywhere.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Isometric scrolling camera | `cam.offset` top-down option (no record uses it) | 15 | Fixed angle plus mouse edge scroll |
| M2 Mouse-driven building and menus | sandbox screens (cursor play) | 20 | Menus exist only inside the sandbox bag screens |
| M3 Footpath and object placement | sandbox block place | 25 | Place pieces on a grid, not blocks in first person |
| M4 Rides: capacity, ride time, excitement, breakdown | none | 0 | New ride simulation |
| M5 Shops, prices, goods | trading list (swaps, no money) | 10 | New price/stock model |
| M6 Staff hire, wages, zones | none | 0 | New |
| M7 Guest needs | hunger meter pattern (`survival.cpp`) | 15 | Per-guest meters |
| M8 Maintenance and explosion | tool wear bars, area attack | 10 | Wear counter plus blast |
| M9 Research | experience levels | 10 | Funding slider unlocking the list |
| M10 Money, loans, entry price | none (no money in the project) | 5 | New economy |
| M11 Negotiation and stocks | none | 0 | New |
| M12 Calendar and yearly review | sandbox day clock | 15 | Year counter and rival table |
| M13 Sell park and move on | level chain `next` | 25 | Chain of seeded plots |
| M14 Guest buses | spawning pool | 10 | Timed arrivals |
| M15 Thugs and vandalism | hostile AI | 30 | Data change plus a targets-other-creatures rule |
| M16 Simulation levels | record data switches | 20 | Flags |
| M17 Saving | sandbox save | 40 | Park state per record |
| M18 Awards and trophies | achievements | 65 | New counters (park value, coaster length) |
| M19 Money/guest-count HUD | HUD text and bars (sandbox) | 20 | Counters and charts |
| M20 Guest path finding for hundreds | A* in the bot only | 15 | A grid path network with crowd cap |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Guests | villager wander and home, wanderers | 25 | Needs-driven goal choice, hundreds on screen |
| E2 Handyman | villager | 15 | Zone task AI |
| E3 Mechanic | villager | 15 | Target-ride task AI |
| E4 Entertainer | villager | 15 | Mood radius |
| E5 Security guard | pet fights hostiles | 30 | Patrol and chase |
| E6 Thugs | hostile melee | 40 | Targets staff and props |
| E7 Rival parks | none | 0 | A number table |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Plot terrain | endless smooth world or fixed level | 40 | Flat buildable plot with grid |
| F2 Plot variety by climate | biomes | 30 | Climate records |
| F3 Ride and shop models | props such as `fountain`, `swing_set`, `market_stall` | 40 | New ride models |
| F4 Music and sound | `music_walk`, pickups | 55 | New fair tune and crowd noise |
| F5 PS1 look | PS1 renderer | 90 | As is |
| F6 Entrance gate and bus stop | `bus_stop_shelter`, `goal_arch` | 55 | Reuse props |
| F7 Plots in play order on a world map | level chain `next` | 25 | One record per plot with price, climate and economy |

Counts: 34 rows (20 + 7 + 7). At 80 or more: 1 of 34 (3%).

## 9. To build (everything under 80)

**Code**
1. Park simulation base: grid, path network, money, ride/shop/staff objects (lifts M1-M6, M10, M12, M19, F1).
2. Guest agent AI with needs and queues, crowd of hundreds (M7, M20, E1-E4).
3. Ride breakdown and maintenance (M8; M4).
4. Research, negotiation, shares tables (M9, M11, E7).
5. Thugs and guards (M15, E5, E6).
6. Plot chain with sale and auction (M13, F2, F7).

**Model / art**
- Ride set: gentle, spinning, coaster, drop, dark ride (F3).
- Shop kiosks and toilets (F3).
- Guest and staff tints (E1-E5).
- picture wanted: a top-down view of a path network with queues, for the guest AI builder.

## 10. Not verified

- Looked up: Wikipedia (gameplay, staff, research, selling, sales); a search digest of Wikipedia, an archive page and a fan wiki for visitor needs and shares.
- From memory: exact starting money, number of plots/worlds, guest kinds, number of buses, ride settings, middle simulation level, guest need meters, loss condition, run length, camera rotation.
- Project: all scores come from WHAT_WE_HAVE only; no code opened.
- Doubt: `h_` bodies are people bodies of the streamer kit; reuse as guests with new tints needs the owner's yes.
- Page text addressing me: none.
- Deepen pass (30 Nov 2026): one web search (summaries of Wikipedia mirrors, MobyGames, a GameBytes review): the first plot is free and in the UK, the map runs from America to China and to cold places, each plot costs a different sum; no plot count found. New (memory): every minute range in the unit table, the plot groups, the 100-guest unit 1 bar.
