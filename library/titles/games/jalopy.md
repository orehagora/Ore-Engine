# Breakdown: Jalopy (2018 PC release; 1.0 on 28 March 2018 after Early Access from April 2016; single player)

Facts came from Wikipedia, the Steam store page, an Xbox news preview, search summaries of a PC Gamer article, a parts-guide page and a community-wiki snippet. The PC Gamer article body, the Fandom wiki and the parts guide itself could not be read, so detail numbers are "(memory)".
Edition: the 1.0 release. Patches added things over time (for example fines for stolen goods and motel-guest search chances, from a patch-note summary); these are marked.

## 1. Core idea

A road-trip survival driving game. You drive a worn-out two-stroke eastern-bloc car from East Berlin to Istanbul in the 1990s with your uncle in the passenger seat. The car breaks down every few hundred kilometres, so you keep it alive by fixing, replacing and upgrading parts, topping up fuel, oil and water, and earning money by smuggling goods across borders. Each night you must pay for a motel; if you cannot pay, or the car dies and you cannot fix it, the trip ends. Without hands-on car upkeep, the money squeeze and the long road, it stops being this game.

## 2. Mechanics

### Camera and view
- **First-person driving view**: sit in the driver seat; look around with the mouse; glance at the uncle (Wikipedia; memory for look limits).
- **First-person on foot**: leave the car to walk, search boxes and shop (Wikipedia).
- **Bonnet and boot views**: lift the bonnet and look into the engine bay; open the boot (memory).
- **Interior props**: dashboard gauges, glove compartment, radio, hand-written map (memory).

### Driving and the car
- **Driving model**: a light, rear-or-front drive car with a gearbox, clutch and handbrake; manual gearbox (memory).
- **Engine block condition**: affects acceleration and top speed (Xbox preview).
- **Carburettor**: sets fuel use; a well-kept one burns less (Xbox preview).
- **Fuel tank and fuel gauge**: petrol runs down with distance; refuel at stations (Wikipedia, Steam).
- **Two-stroke oil mix**: oil must be added to the fuel; skipping it wears the engine faster; too much hurts performance (Xbox preview; search summary).
- **Water tank**: feeds the windscreen washer; leaks drain it (Xbox preview).
- **Tyres**: wear and puncture; changeable; four wheels plus a spare (Steam page; memory for spare).
- **Other parts**: battery, spark plugs, fan belt, brakes, exhaust, lights, wipers, suspension (memory: the exact list; the Wikipedia article names engine, carburettor, tyres).
- **Part health**: each part has a condition that falls with use; a worn part gives poor performance then fails (memory).
- **Part tiers**: reliable and performance variants; upgraded parts last longer or perform better (search summary of a parts guide: durability tier and performance tier).
- **Repair vs replace**: fix a part with a tool and spares or buy a new one (Wikipedia).
- **Tools**: wrench, crowbar, jack and similar; a golden wrench repairs everything (search summary).
- **Breakdown events**: engine stalls, overheating, a flat, a fault code with smoke; cause depends on part condition (memory).
- **Cargo weight and handling**: load changes how the car handles (Steam page).
- **Trunk space**: limited slots in the boot (Wikipedia).
- **Glove compartment wallet**: money is kept there and must be taken along when you walk away from the car (Wikipedia).
- **Abandoned cars**: wrecks by the roadside for scavenging parts; they cannot be repaired (community wiki snippet).
- **Car upgrades**: bull bars and similar fit-once parts that never wear (search summary); other upgrades handle conditions (Steam page).

### Road and world
- **Procedural road**: the road and what appears on it are generated (Steam page, Xbox preview).
- **Route**: East Berlin, East Germany, the Czech and Slovak republic of that time, Hungary, Yugoslavia, Bulgaria, Istanbul (Wikipedia).
- **Day and night cycle**: headlights and fatigue; stops at dusk are wise (Steam page; memory for the fatigue).
- **Weather**: rain and shine; mud on some terrain (Steam page).
- **Stops**: fuel stations, shops, car dealers, scrapyards, motels, roadside boxes, hitch spots (Wikipedia, memory).
- **Walking to help**: if the car dies or is dry, walk to the nearest shop (Wikipedia).

### Economy and trade
- **Money**: earned from selling goods; spent on parts, fuel, motel, fines (Wikipedia, search summary).
- **Motel per night**: price rises per country or city (search summary of a review).
- **Roadside boxes**: found goods; some padlocked, needing a crowbar (Wikipedia).
- **Buy and sell goods**: goods bought in one country and sold in another for profit (Wikipedia).
- **Borders and contraband**: some items are contraband at borders; guards may search the car (Wikipedia, search summary).
- **Search chance**: a chance a guard searches the boot; getting caught means a fine or loss of the goods (search summary; numbers memory).
- **Fines for stolen goods**: patch added (patch-note summary).
- **Scrap selling**: small returns from scrap (Steam page).

### Failure and goals
- **Game over**: broke and stuck, or no money for the motel (Wikipedia).
- **Journey end**: reach Istanbul; then free play (Wikipedia).
- **Uncle and the story**: notes found in motel stops tell the family story; ashes to scatter on the Bosporus (Wikipedia).
- **Radio and music**: a car radio with licensed-style tunes; a soundtrack by a composer (Wikipedia: Jeremy Warmsley).
- **Saving**: auto-save at the motel (memory).

## 3. Themes and features

- Late-twentieth-century eastern Europe, grey and brown, worn paint, concrete and fields; tone: wry, nostalgic, low-key.
- A tiny car as a character; every wrench turn is a small drama.
- Border crossings as tension scenes; smuggling as a risk choice.
- Procedural road: no two trips have the same stops.
- Soft story told through notes, a talkative uncle and the final scene.
- Modes: the trip; free play after arrival (Wikipedia).

## 4. Level layout and count

- **Layout**: one long road in six country chapters, joined by 5 border crossings (counted from the route in Wikipedia: Germany to the Czech and Slovak republic, to Hungary, to Yugoslavia, to Bulgaria, to Turkey).
- **Per chapter**: a generated road of towns, fuel stations, motels and roadside stops; a border at the end (memory).
- **Size**: the whole trip is a few thousand km in-world, compressed (memory).
- **Pacing**: a day of driving ends at a motel; each border raises the stakes; the last stretch ends at the final city.
- **Run length**: about 8-12 hours for one trip (memory).
- **Our layout**: 6 invented regions along a road, 5 borders, each region built by rules from a seed; no real route or town.

## 5. Everything with AI

Jalopy has few creatures: its "AI things" are people and traffic. Replacements keep the behaviour and look different.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Uncle (passenger, ever-present) | Sits in the passenger seat; speaks lines on events: breakdowns, borders, night, arrival; drives no part of the car; leaves at the end (Wikipedia; lines memory) | **Co-rider** [`h_civilian`]: grey-haired older man in a brown coat, talks in short text lines |
| A2 | Border guards | Stand at a booth; stop the car; ask for papers; with a chance (memory: per-trip roll) search the boot; contraband found means a fine or the goods taken (search summary) | **Gatekeeper** [`h_soldier`, `s_worker`]: helmeted post-keeper; rolls a search chance |
| A3 | Fuel station attendant and shop clerk | Stand at the counter; open a buy list; fixed prices that vary by country (memory) | **Pump hand** [`h_farmer`]: cheerful stall woman |
| A4 | Car dealer | Stand in the lot; sell better parts at higher prices (Wikipedia) | **Parts hawker** [`h_builder`] |
| A5 | Motel keeper | Rents a room each night for a price that rises (search summary); gives a notes-found moment | **Lodge keeper** [`s_granny`] |
| A6 | Other road traffic | Cars and lorries drive at set speeds on the road; overtake and honk; a collision hurts the car (memory) | **Traffic** [`car_sedan`, `van_delivery`, `truck_pickup`, `bus_city`]: drive a loop on the road; change lane to pass |
| A7 | Hitchhikers or roadside people (memory) | Stand by the road; wave; a few offer a trade or a tip (memory; unsure) | **Wayfarer** [`s_*`]: stands, waves |
| A8 | Scrapyard keeper | Sells salvaged parts cheaply, worn (search summary) | **Junk dealer** [`s_flat`] |
| A9 | Roadside animals (memory) | A few cattle or dogs wander near the road (memory) | **Goat** [`goat`]: wander 1.5 m |
| A10 | Abandoned car wrecks | Static; give parts when searched (community wiki) | **Wreck** [`car_taxi`, `van_delivery`, retinted] |
| A11 | Customs fine officer (patch addition) | Fines you for stolen goods (patch-note summary) | Folded into A2 |

## 6. Goals and achievements

- **Goal**: reach the final city with the car in one piece; scatter the ashes (Wikipedia).
- **Win**: arrive; free play follows.
- **Lose**: stuck with no money and no way to fix the car; unable to pay the motel (Wikipedia).
- **Achievement kinds**: first repair; first tyre change; first border crossed; all borders crossed; reach the end; arrive with a full tank; a trip without a breakdown; a trip without a fine; smuggle contraband past a search; get caught once; find a padlocked box; open it with a crowbar; fit every upgrade kind; use the golden wrench; drive at night; drive in mud; sell scrap for a profit; fill the boot; finish with more money than you started; finish in under a set number of days.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title "Jalopy" and the studio and publisher names | Our own prompt title |
| The Laika car, its name and its look (a Trabant-style hatch) | Our own two-stroke car: new model, our name, not a Trabant shape |
| The real route, real countries and real borders | Six invented regions, five invented borders |
| The uncle's name, the family story and the notes | A new passenger, a new short story |
| The soundtrack and the radio tunes | Our `music_walk`, `ambience` |
| The part names and brand names | Our own part list by kind |
| The exact prices, goods lists and contraband lists | Our invented goods by kind |
| The car interior art | Our own |

Not-allowed list for a building agent: no real country or route; no original car name or shape; no original uncle or story; no original tune; no original goods list; no real brand.

## 8. Match against what we already have

**Read first:** there are no vehicles, no driving, no physics bodies and no road anywhere (WHAT_WE_HAVE section 1: "vehicles, mounts, physics: none"). The walking sim has a third-person follow camera, a fixed level, a text label and an endless smooth world; the block sandbox has an inventory, wear bars, trading and a day clock. Props for cars exist as models.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person driving view | first-person eye and look | 45 | Seat position, limited look. |
| M2 Walk on foot | walking sim mover | 85 | As is. |
| M3 Bonnet and boot views | none | 10 | Camera snap to a part. |
| M4 Interior props | prop models | 55 | New dashboard. |
| M5 Driving model | none | 0 | New vehicle controller. |
| M6 Engine condition | tool wear bar | 30 | Wear affects speed. |
| M7 Carburettor | none | 5 | Fuel use multiplier. |
| M8 Fuel and fuel gauge | hunger meter | 30 | Meter pattern. |
| M9 Oil mix | none | 5 | Second meter. |
| M10 Water tank | `pail` water | 25 | Container level. |
| M11 Tyres | none | 5 | Wear per wheel. |
| M12 Other parts | items | 30 | Part list as items. |
| M13 Part health | tool uses | 65 | Same wear data. |
| M14 Part tiers | `items.json` tiers | 70 | Tier data. |
| M15 Repair vs replace | repair crafting (`_repair`) | 60 | Extend. |
| M16 Tools | tool items | 60 | Wrench, crowbar. |
| M17 Breakdown events | none | 5 | Event table. |
| M18 Cargo weight handling | none | 0 | Needs a vehicle. |
| M19 Trunk space | inventory | 55 | Boot container. |
| M20 Glove-compartment wallet | chest container | 50 | Carry rule new. |
| M21 Abandoned wrecks | props, chest loot | 55 | Searchable props. |
| M22 Car upgrades | items | 45 | Fit-once data. |
| M23 Procedural road | endless smooth world | 25 | Roads absent. |
| M24 Route and borders | `gate_every` gates | 40 | Border at each gate. |
| M25 Day and night | `sandbox.day` | 35 | Walking sim lacks a clock. |
| M26 Weather and mud | none | 5 | |
| M27 Stops | notables, village | 40 | Placed buildings. |
| M28 Walk to help | walk | 70 | |
| M29 Money | none (barter only) | 15 | New counter. |
| M30 Motel per night | bed and sleep | 50 | Add price. |
| M31 Roadside boxes | `item_crate`, chest | 70 | Lock needs crowbar. |
| M32 Buy and sell goods | trading list | 40 | Add prices. |
| M33 Contraband and search | none | 5 | Roll and list. |
| M34 Fines | none | 5 | Money loss. |
| M35 Scrap selling | none | 15 | |
| M36 Game over rule | death in sandbox | 20 | Stuck rule. |
| M37 Journey end and free play | LEVEL CLEAR | 55 | |
| M38 Story notes | text label | 35 | Note items. |
| M39 Radio and music | music loops | 40 | Two loops only. |
| M40 Saving | `levels.json` | 40 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Co-rider | `h_civilian` | 30 | Model yes; speaking lines need text label. |
| A2 Gatekeepers | `h_soldier` | 35 | Model yes; search roll new. |
| A3 Pump hand | `h_farmer` villager | 55 | Trade list. |
| A4 Parts hawker | `h_builder` villager | 55 | |
| A5 Lodge keeper | `s_granny` | 50 | |
| A6 Traffic | car models | 15 | No driving AI. |
| A7 Wayfarer | `s_*` | 40 | Wander. |
| A8 Junk dealer | `s_flat` | 50 | |
| A9 Roadside animals | `goat` | 80 | Wander as is. |
| A10 Wrecks | `car_taxi` etc. | 80 | Static props. |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 Six regions | endless biomes | 35 | |
| L2 Five borders | `gate_tower`, `iron_gate`, `goal_arch` | 70 | Barrier props. |
| L3 Roadside props | `street_lamp`, `signpost`, `fence_segment`, `barn` | 85 | As is. |
| L4 Motels and shops | `house_small`, `shop_front` | 60 | Interiors. |
| L5 Fuel station | `fuel_tank`, `pipe_run` | 55 | |
| L6 Cars as models | `car_sedan`, `car_sports`, `truck_pickup` | 75 | Not tuned to a two-stroke look. |
| L7 Engine and car sounds | none | 5 | No engine sound in list. |
| L8 Hand-written map | picture | 20 | |

Counts: mechanics 40 rows, AI 10, features 8 = 58 rows. At 80 or more: 4 of 58 (7%): M2, A9, A10, L3.

## 9. To build (everything under 80)

Code:
1. **Vehicle driving**: rigid body with wheels, gears, brakes, steering, grip on mud, a driver seat view. Lifts M1, M5, M18, A6.
2. **Car condition model**: per-part health, wear from distance, fuel and oil, breakdown events, repair and upgrades. Lifts M6-M17, M22.
3. **Road generator**: roads, towns, stops, borders, six regions. Lifts M23, M24, M27, L1, L2.
4. **Economy**: money, prices, buy/sell, motel, fines. Lifts M29-M35.
5. **Border search**: guard roll, contraband list, caught result. Lifts M33, M34, A2.
6. **Clock and weather**: night, headlights, rain, mud. Lifts M25, M26.
7. **Lock and carry rules**: crowbar boxes, wallet-in-glovebox rule, boot slots. Lifts M20, M31.

Model / art:
- A new car (our own two-stroke car shape, interior with dashboard, bonnet and boot lids); an engine bay with part models; a roadside box; border booth; tyres, tools, jerry cans.
- picture wanted: a dashboard with fuel, oil and temperature gauges in our own style.
- picture wanted: the car from above with its parts labelled for the repair screen.

## 10. Not verified

- Looked up: Wikipedia (release, setting, route, mechanics, development, motel and wallet rules); Steam store page (route, tyres, carburettor, trunk, procedural world, weather, price); Xbox news preview (engine, carburettor, fuel tank, water tank, the route's countries); search summaries (two-stroke oil effect, part tiers, golden wrench, abandoned cars, patch notes on fines and searches, motel price rising).
- Refused or unread: Fandom wiki, PC Gamer article body, a parts-guide page, the TV Tropes page.
- Still from memory: the full parts list, part wear rates, the gearbox detail, search chance values, fines, prices, motel cost per night, boot size, trip length, hitchhikers, animals, saving, interior details, fatigue.
- Unsure: A7 and A9 (whether people and animals appear at the roadside).
- Edition: version 1.0 and later patches; Early Access builds had fewer countries.
- Owner decisions: the car is a thin copy of a famous real car; keep the behaviour and change the look.
- Read in our project: only `library/titles/WHAT_WE_HAVE.md`.
