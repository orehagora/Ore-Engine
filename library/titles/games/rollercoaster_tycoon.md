# Breakdown: RollerCoaster Tycoon (1999, single player, the first game; scenario mode)

Facts came from Wikipedia's article on the game and from the open-source OpenRCT2 source code (it re-implements the second game's engine, which shares the first game's rules; where the first game differed, the code has a "first game" flag, noted below). No wiki that blocks automated reads was used. Every number not marked "(memory)" was read on 28 Nov 2026. Guests and staff are the AI.

## 1. Core idea

An isometric park builder: you place paths, rides, stalls and scenery on a tile map, set prices, hire staff and manage money, while hundreds of tiny guests walk about the park, each with its own needs and taste, and decide for themselves which ride to try, whether to buy food, and when to go home. The fun is watching the crowd react to what you built, designing your own roller coasters, and nursing a park rating that decides how many guests arrive. What cannot be removed: the tile map with paths, the personal need meters of every guest, ride ratings of excitement, intensity and nausea, prices and loans, maintenance staff and breakdowns, and a scenario goal with a pass-or-fail deadline.

## 2. Mechanics

Camera and view
- **Isometric view**: a fixed diagonal view of a tile map; four rotations in 90 degree steps; scroll by dragging or edges; zoom levels (counts not looked up, memory).
- **Tile map (grid building)**: land is a grid of tiles with corner heights; slopes, tunnels and water; everything snaps to tiles.
- **Underground and see-through views (new mechanic)**: switch to see tracks under land or hide scenery (memory).

Building
- **Paths and queues (new mechanic)**: guests may walk only on paths; paths can be sloped, can be bridged or tunnelled; a queue path leads to a ride entrance.
- **Ride building**: pick a ride type, place its entrance and exit; fixed rides (carousel-like, big wheel, ship) are one placement; track rides are built piece by piece in a tile-based designer.
- **Coaster designer (snap pieces)**: a track is made of pieces (straight, turns flat or banked, sloped, drops, lifts, helices, loops and corkscrews, brakes, boosters, on-ride camera); the designer shows length, speed, drop and G-forces.
- **Ride test (new mechanic)**: a new ride must be tested with an empty train, which measures its ratings, before guests may use it.
- **Stalls and facilities (shops)**: food stalls, drink stalls, souvenir shops, information kiosks, cash machines, toilets, first aid; each stall sells one item type.
- **Scenery (decorating)**: trees, fences, walls, statues, fountains, benches, bins, lamps, and theme groups; scenery boosts how guests feel about the park.
- **Land rights (new mechanic)**: park land may be owned, or construction rights bought; default land price 90, construction rights 40 (OpenRCT2 default).
- **Terrain editing (new mechanic)**: raise, lower, level, paint, water.
- **Removal and refunds (new mechanic)**: demolishing refunds part of the cost (not looked up, memory).

Management
- **Ride prices and entrance fee (market prices)**: set separately; default entrance 10.00. Guests refuse a price above what they judge the ride is worth.
- **Money and loan**: start loan 10,000, maximum loan 20,000 at the start (OpenRCT2 defaults), interest charged on the loan; 14 expenditure types (construction, ride running costs, land purchase, landscaping, entrance tickets, ride tickets, shop sales, shop stock, drink and food sales, drink and food stock, wages, marketing, research, interest).
- **Research (tech tree)**: seven categories (transport, gentle, coaster, thrill, water, shops, scenery); four funding levels (none, minimum, normal, maximum); new rides come in three stages of research each, about 5,250 to 13,100 ticks a stage by funding (code constants).
- **Marketing campaigns (new mechanic)**: six kinds: free entry, free ride, half price entry, free food and drink, park advertising, ride advertising; each costs 50 a week (vouchers) or 200-350 a week (adverts); only one of each kind at a time; weeks are chosen when bought.
- **Staff hiring (new mechanic)**: handymen, mechanics, security guards and entertainers; each has a patrol area and orders (sweep, mow, water, empty bins; fix or inspect rides).
- **Inspection interval (new mechanic)**: choose how often a mechanic inspects a ride: 10, 20, 30, 45, 60 or 120 minutes, or never.
- **Park rating (new mechanic)**: a number 0-999 recalculated every 512 ticks; base 1150, minus penalties for few or unhappy guests, ride downtime, low ride ratings, litter (up to -600), lost guests and accidents; it sets how many guests arrive.
- **Park awards (new mechanic)**: positive or negative badges for things like the cleanest park, best value, most beautiful; each positive adds 25% to arrivals and each negative cuts 25%.
- **Scenario goal (missions)**: goals such as guests in the park by a year, park value, ride income, a set number of coasters with minimum excitement; fail if the park rating stays too low for weeks (warnings at 4, 3, 2 and 1 weeks left; the rating limit is 700, memory).
- **Park open and close, speed control (time speed)**: pause, normal, fast and very fast game speeds.

Rides and guests (rules)
- **Ride ratings (new mechanic)**: each ride has excitement, intensity and nausea from its design: length, speed, drops, turns, inversions, G-forces, scenery within 5 tiles, nearby tracks (reduce), shelter. For example drops add about 11 excitement each up to the first nine; when intensity passes 1000, 1100, 1200, 1320 and 1450 excitement is cut by a quarter at each step.
- **Ride breakdowns (new mechanic)**: a check every 256 ticks lowers reliability; breakdown chance rises as reliability falls (about 0.8% per check at full reliability, comment in code); age raises wear (none at year 0, x1/8 at 1, x1/4 at 2, x1/2 at 3-4, x1 at 5-7, x2 from 8 years). Kinds with weights: safety cut-out 25, doors stuck closed 13, restraints stuck closed 12, restraints stuck open 10, doors stuck open 10, vehicle malfunction 6, brake failure 3, control failure 3.
- **Crashes (new mechanic)**: a coaster with brake failure can crash, kill guests and cost rating (details not looked up, memory).
- **Ride value and income (budget)**: income per hour is customers per hour times (price minus costs); a second open ride of the same type has its value cut 25%.
- **Guest generation (new mechanic)**: each 512 ticks the park rolls an arrival chance of 50 + (rating - 200) out of 65536, limited 0-650 (so 50 at rating 200 or lower, 700 at 850 or above); chance divided by 4 when the park is over its suggested guest maximum or the entrance fee is above total ride value.
- **Weather and time**: rain, sun and heat change what guests buy (umbrellas in rain); a calendar of months and years drives the scenario clock.
- **Saving and scenarios (save load)**: save any time; the 21 base scenarios unlock one after another; each scenario has a fixed starting map and goal; expansions bring more; a sandbox park with no goal unlocks after all base ones.
- **Music and sounds (music ambience)**: chiptune tracks per ride and park ambience; screams, rides, crowd noise.

## 3. Themes and features

- **Tone**: cheerful, bright and slightly silly; deadpan sadness only when a coaster crashes.
- **Park themes** (as style): forest, lakeside, desert, ice and snow, jungle, a pirate or fairy-tale look, and a haunted-house look, mostly through scenery sets.
- **Rides by family**: gentle (carousels, ferris wheels), thrill (spinners, swings, drop towers), water (log flumes, rapids), transport (monorails, chairlifts, trains), and many coaster types.
- **Modes**: scenario campaign, then a free sandbox park; custom ride designs can be saved and shared (memory).
- **Silly guest thoughts**: guests show a thought bubble ("I'm hungry", "this park is really clean").
- **Expansions**: two add more rides, scenery and 60 scenarios (30 each).

## 4. Level layout and count

Counts: 21 scenarios in the base game, 30 in the first expansion, 30 in the second, 81 in all (Wikipedia). Completing one unlocks the next. A final free park has no goal beyond "have fun" and a 50,000 loan.

Rules and style (not a map):
- **Each scenario is a different starting map**: a small blank or half-built park with fixed land features (lakes, hills, forests), a starting cash and loan, a goal and a deadline (usually in years).
- **Starting conditions differ**: some start with rides and a crowd, some start empty with only a small loan; some limit research to a few rides.
- **Gates**: goal reached by deadline unlocks the next scenario; a failed rating ends the scenario.
- **Goal types**: guests and rating at a given year, park value, a set number of coasters (with min length or excitement), loan repaid and value, ride income per month, and no goal.
- **Pacing**: the first scenarios are small and teach paths and a few rides; later scenarios have cramped land, harsh rating limits or only a few ride types.
- **Run length**: a scenario takes roughly one to three hours of play (memory).

**Units in play order** (the original's own units; sources in section 10). The 21 base scenarios, in the list's order, grouped:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Scenario 1: a small empty park in forest land | small map, little cash (memory for size) | about 40-60 minutes (memory; called the shortest scenario) | paths, a few gentle rides and stalls, staff; goal 250 guests by the end of October of year 1 (one source adds rating 600) |
| 2 | Scenario 2: desert land | small to mid map (memory) | about 1 hour (memory) | a guest-count goal in harder ground; first coasters to build (memory) |
| 3 | Scenarios 3-4: a lakeside park, then a half-built hill park (memory) | mid maps | 1-2 hours each (memory) | water and slopes to build on, a park bought with rides already in it (memory) |
| 4 | Scenarios 5-10: mixed land (gardens, beach, islands, a run-down park) (memory) | mid maps | 1-2 hours each (memory) | park value and ride income goals, cramped land, loans to repay |
| 5 | Scenarios 11-21: mines, mountains, pyramids, pier, valley parks (memory) | mid to large maps | 2-3 hours each (memory) | strict limits: few ride types, no tree removal, high coaster counts |
| 6 | Free park after the base scenarios | the largest map | no end | no goal, a 50,000 loan |

**Unit 1 for our build**: scenario 1: a small empty park in forest land, about 40-60 minutes, goal 250 guests in the first year.

Scaled for our TV game (suggestion): one park map 64 by 64 tiles, 6 scenario rules, 12 ride kinds, 6 stall kinds, a 20-30 minute auto-play run.

picture wanted: a tile sketch of a park with an entrance, a main path, one queue, three rides and two stalls, in our own symbols.

## 5. Everything with AI

Guests and staff are agents with needs; each guest has a hidden intensity and nausea taste. Behaviour numbers are OpenRCT2's (the game's engine rules).

### Guests

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| G1 | The guest body (general state) | six stats 0-255: happiness, hunger, thirst, energy, nausea, toilet; started with hunger and thirst 200, happiness 128, cash 0-300 above the scenario base; updates every 128 ticks (stats) and 512 ticks (full routine) | **Park-goer critters** [`goat`, `woolly`, `snow_slider`, `bird` as four body kinds] |
| G2 | The hungry guest | when hunger is 10 or lower it thinks "hungry" and seeks a food stall; above 75 it refuses food; eating raises it by 7 per tick of eating | same body, hunger seeker (routine) |
| G3 | The thirsty guest | when thirst is 25 or lower it seeks a drink stall; above 75 it refuses drinks; eating cuts thirst by 3; sitting by 4 | same body |
| G4 | The toilet seeker | at toilet 160 or higher it thinks about a toilet and looks for one; at 195 happiness falls; will not use a toilet if under 70; toilet rises with food (+2), sitting (+3) and a flag every 512 ticks (+50 up to 180) | same body |
| G5 | The nauseous guest | nausea moves 4 a step toward a target; at 128 or higher it may vomit (chance rises); 140 shows "sick"; 200 shows "very sick" and seeks first aid; sitting cuts it by 6 | same body |
| G6 | The tired guest | energy moves toward a target (down 2, up 4); at 70 or lower with happiness under 128 it feels tired; at 50 or lower happiness falls; sitting on a bench restores | same body |
| G7 | The ride chooser | picks a ride by its excitement, intensity and nausea against its own tastes (highest tolerated intensity 3-10 or 15, lowest 0-4; nausea tolerance none/low/average/high), price versus value (value at or above price scores best), queue length; will ride again only with intensity at or below 10, happiness 180+, energy 100+, nausea 160 or under, hunger 30+, thirst 20+, toilet 170 or under; about 75% to repeat when a guest has 7 or fewer rides, 50% after | same body |
| G8 | The queue-waiter | waits in the queue; a check at 4300 ticks of waiting: unhappy guests (65 or less) leave with about 3.3% chance a tick; at 3500 ticks a "waiting ages" thought; eats after 2000 ticks | same body |
| G9 | The litterer | drops litter with about 6.25% chance per check when off a surface tile; carried empties (can, rubbish, burger box, cup) are dropped; with nothing left a sick guest vomits | same body |
| G10 | The vandal | an unhappy guest (under 48), with energy 85 or more, on a dirty path, rolls about 5%; breaks a nearby bench that has nobody seated; security staff within 224 units stop it; the guest becomes angry (level 16) | **Grudge critter** (same four bodies, red tint) |
| G11 | The lost guest | a guest with fewer than 2 rides, or unable to find a ride, loses 30 happiness target; searches within 10 tiles or the whole park with a map; stuck guests (after a ride type changes) warn every 3000 ticks | same body |
| G12 | The leaver | leaves when energy is under 55, happiness under 45 and cash under 5 (with no money: energy under 70 and happiness under 60), else only a 5% chance; an idle guest with no ride after about 10,240 ticks loses happiness and leaves | same body |
| G13 | The watcher and sitter | watches rides about 20% of the time with food or drink (4.3% without) if nausea is 140 or lower, happiness 120 or more, toilet 140 or lower; sits on benches | same body |
| G14 | The shopper | buys balloons, hats, sunglasses, food and drinks (31 shop items) from stalls; a balloon floats away with about 0.5% chance a check and pops 20% of the time; uses an umbrella in rain | same body |
| G15 | The cash seeker | when cash 20 or lower, energy 80 or more and a happiness roll passes, visits a cash machine to withdraw 50 | same body |
| G16 | The special-offer guest | guests generated by a marketing campaign carry a voucher (free entry, half price entry, free ride, free item) or head to the advertised ride | same body |

### Staff

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| S1 | Handyman | tasks by order: sweep litter (within 3 tiles), mow grass (after 12 timeouts), water plants, empty bins; 90% follow litter on ordinary paths, 10% on queue paths; wage 50 a month (OpenRCT2 default) | **Sweep-wheel** [`wheel_sentry`] |
| S2 | Mechanic | answers breakdown calls, fixes the ride, inspects on the interval; gives up after 2500 ticks without reaching the ride (the ride becomes "calling"); each inspection adds reliability; the closest eligible mechanic is chosen; wage 80 | **Wrench drone** [`security_drone`] |
| S3 | Security guard | patrols a set area on paths; stops vandals within 224 units; a crowd of 20 guests within 3 tiles slows its walk; wage 60 | **Gate guard** [`robot_guard`] |
| S4 | Entertainer | within 3 tiles, 25% chance per update to dance (wave or joy half each); walking guests get a happiness target of +4, queuing guests get +3 and their wait cut by 200; wage 55 | **Mascot** [`h_critter`] |

Other agents: park staff as a group are limited only by money; guest count may reach very high numbers (a suggested maximum is computed from the sum of ride bonuses, cap 65535).

## 6. Goals and achievements

- **Goal**: meet the scenario's goal by its deadline (for example enough guests with a good park rating, a park value, a number of coasters, or loan repaid).
- **Win**: the goal is met when the deadline arrives; the next scenario opens.
- **Lose**: the rating stays low for weeks, or the deadline passes. In the sandbox park there is no goal.

**Unit 1 must-complete** (each one a check can tell is done):
- lay a path from the entrance and open the park;
- build, test and open at least 3 rides and 2 stalls;
- hire a handyman and a mechanic;
- reach 250 guests by the end of October of year 1.

Achievement kinds (our words):
1. Meet a scenario goal.
2. Meet it before half the deadline.
3. Reach a guest count.
4. Reach a park rating of 900 or more.
5. Repay the whole loan.
6. Build a ride with excitement over 8.
7. Build every ride family.
8. Finish a coaster with every element used.
9. Run a month with no breakdowns.
10. Keep litter at zero for a year.
11. Earn a park award.
12. Survive a scenario with no research.
13. Have 1,000 guests at once.
14. Have no guest leave unhappy for a month.
15. Stop 10 vandals with security.
16. Run all four staff kinds.
17. Make a profit every month of a year.
18. Complete all base scenarios.
19. Win with an entrance fee of zero.
20. Reach park value goal without loan.
21. Open the first coaster in the first park and have a guest ride it.
22. Meet the goal of the first scenario before its deadline.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The game title and publisher branding | our park-builder name |
| Scenario names and their maps | new scenario names; maps built from section 4 rules, not copies |
| Ride names and tracked ride types by brand name | our generic ride names: Loop Rail, Barrel Run, Spin Plate, Sky Wheel |
| Guest sprites (round-headed people), staff sprites and uniforms | critter guests and robot staff (section 5) |
| The 4 music tracks per ride, theme music | our own chiptune loops |
| Thought bubble wordings, newspaper headlines | our own phrases |
| Park award names and the badge art | our own awards (clean, scenic, value) |
| Isometric tile art and the stall pictures | our own PS1 style art |

Not-allowed list for a building agent: no original scenario name, ride name, award name, guest or staff art, music, or newspaper line; no copy of any of the 81 starting maps; no use of the expansion's themed parks. Rules and numbers in section 2 and 5 may be kept. Flag to owner: the hidden per-guest intensity and nausea taste is the design's trademark; mechanics kept, look and names changed.

## 8. Match against what we already have

Base: neither base fits. The walking sim has the fixed-level and top-down camera hooks but no menu building; the block sandbox has place/remove blocks and creature AI but is first person. A tycoon needs a tile-building mode, isometric camera and cursor-only play (WHAT_WE_HAVE section 6: "cursor-only play: none outside the sandbox screens"), so most rows are near 0.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Isometric view with rotation | walking-sim `cam.offset` fixed | 15 | needs a free camera with 4 angles |
| M2 Tile map | voxel grid 1 m blocks | 30 | tile terrain with corner heights |
| M3 Paths and queue paths | none | 5 | path tile kind with queue flag |
| M4 Ride building and entrances | none | 5 | ride entity with entrance/exit |
| M5 Coaster designer | none | 0 | piece-by-piece track editor |
| M6 Ride test | none | 0 | measuring run |
| M7 Stalls and facilities | trade list, chests | 10 | stall entities |
| M8 Scenery | placeable models, level editor | 50 | many props already exist |
| M9 Land rights | none | 0 | owned-tile flag |
| M10 Terrain editing | block place/remove, fill | 40 | smooth heights instead |
| M11 Demolition refund | block break returns drops | 20 | refund money |
| M12 Prices and entrance fee | none (no money in trade) | 5 | money system |
| M13 Money, loan, interest | none | 0 | ledger |
| M14 Research | none | 0 | research tree |
| M15 Marketing campaigns | none | 0 | campaign timers |
| M16 Staff hiring and orders | villagers only | 10 | hire and patrol areas |
| M17 Inspection interval | none | 0 | schedule |
| M18 Park rating | none | 0 | rating formula from section 2 |
| M19 Park awards | achievements counters | 25 | award tallies |
| M20 Scenario goals and failing | goal in fixed levels, achievements | 30 | multi-condition goals |
| M21 Game speed control | pause only | 20 | speed multiplier |
| M22 Ride ratings | none | 0 | formula |
| M23 Ride breakdowns | none | 0 | reliability and failure kinds |
| M24 Crashes | none | 0 | coaster crash |
| M25 Ride value and income | none | 0 | |
| M26 Guest generation | creature spawning | 35 | arrival roll by rating |
| M27 Weather | none | 0 | rain |
| M28 Calendar and scenario clock | day length only | 20 | months and years |
| M29 Save and scenario unlocking | save, `next` chain | 40 | scenario unlock list |
| M30 Music and sound | 54 sounds, 2 loops | 50 | more loops |
| M31 Cursor-only UI (menus for build, windows for rides) | sandbox cursor screens only | 15 | new build UI |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| G1 Guest body and six stats | player hunger meter only | 15 | per-creature stat block |
| G2 Hungry seeker | none (creatures wander) | 5 | goal seeking to a stall |
| G3 Thirsty seeker | none | 5 | same |
| G4 Toilet seeker | none | 5 | same |
| G5 Nauseous and vomit | none | 5 | |
| G6 Tired and bench sitter | none | 5 | |
| G7 Ride chooser | none | 0 | scoring by taste |
| G8 Queue waiter | none | 0 | |
| G9 Litterer | none | 0 | |
| G10 Vandal | none | 0 | |
| G11 Lost guest | none | 0 | |
| G12 Leaver | creature despawn at 56 m | 10 | leave rule |
| G13 Watcher and sitter | none | 5 | |
| G14 Shopper | none | 0 | |
| G15 Cash seeker | none | 0 | |
| G16 Voucher guest | none | 0 | |
| S1 Handyman | none | 5 | |
| S2 Mechanic | none | 0 | |
| S3 Security guard | pet fights hostiles | 15 | |
| S4 Entertainer | none | 0 | area happiness buff |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 Scenario count 21 + expansions | records chain | 30 | 6 for us |
| L2 Distinct starting maps | fixed level `items` | 40 | record per map |
| L3 Goal types | achievements | 30 | |
| L4 Gating by goal and deadline | `next` after LEVEL CLEAR | 40 | |
| L5 Pacing by scenario | record data | 30 | |
| L6 Sandbox park | block sandbox | 25 | |
| L7 Auto-player | `sandbox_bot` | 0 | a bot that manages a park |
| L8 Units in play order (21 scenarios, grouped) | records chain | 30 | one record per scenario kind |

Counts: mechanics 31, AI things 20, features and layout 8 = 59 rows. At 80 or more: 0 of 59 (0%). Closest: M8 scenery at 50, M30 sound at 50.

## 9. To build (everything under 80)

Code (by how much it unblocks)
1. **Tile builder mode with a cursor UI**: path, ride, stall and scenery placement, demolish, a free isometric camera (lifts M1-M4, M7, M9-M11, M31, L6).
2. **Guest agent with six needs and a seek-and-decide loop** with a path finder on the paths (lifts G1-G16, M26).
3. **Ride simulation**: ride ratings, tests, reliability, breakdowns, price vs value (lifts M5, M6, M22-M25).
4. **Staff agents and orders** (lifts S1-S4, M16, M17).
5. **Economy and park rating** (money, loan, research, marketing, rating, awards, goals) (lifts M12-M15, M18-M20, L8).
6. **Auto-player for a park** (lifts L7).

Model / art
- Ride models (a carousel, a wheel, a coaster train) from the prop list as a start; new models for path tiles, stalls, a queue gate.
- picture wanted: our own tile sketch of a park layout with a queue and its path.

## 10. Not verified

- Looked up: Wikipedia (release, designer, 81 scenarios split 21/30/30, objectives, reception); the OpenRCT2 source on GitHub (Park.cpp, Guest.cpp, Staff.cpp, RideRatings.cpp, Ride.cpp, Scenario.cpp, Finance.cpp, Marketing.cpp, Research.cpp).
- OpenRCT2 re-implements the second game; it carries a first-game flag for some rules (for example loan interest). The first game's own numbers for wages (OpenRCT2 shows 50/80/60/55), start loan and guest cash may differ and were not checked against the original.
- The fan wiki (rct.fandom.com) refused automated reads (HTTP 402).
- Still from memory: zoom levels, run length, refund percent, objective numbers and the 700 rating limit, crash details (the code excerpt was partial), the guest-thought list size, number of ride types, saving of custom designs.
- Deepen pass 30 Nov 2026: one web search (a text guide mirror, TV Tropes, a fan guide site, summaries) for the scenario order and the first goal: 250 guests by end of October year 1, one source adds rating 600; first two scenarios are the starters. New (memory): map sizes, minutes per scenario, the kinds of land and goals of scenarios 3-21.
- Our project: only WHAT_WE_HAVE was read; no code opened.
- Flag for owner: the guest-needs-plus-hidden-taste system is the game's core trademark; mechanics kept, look and names changed.
