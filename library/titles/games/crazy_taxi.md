# Breakdown: Crazy Taxi (1999 arcade, 2000 Dreamcast; single player, Arcade and Original modes plus Crazy Box)

Looked up 28 Nov 2026 on Wikipedia (modes, drivers, stages, destinations, music) and search-result summaries of the Dreamcast manual, GameFAQs, a Dreamcast review site and a speedrun forum. StrategyWiki, Fandom, GameFAQs and Sega Retro refused direct reads, so most numbers (fares, timers, tips) were not found and are marked (memory). Our side comes only from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

You are a taxi driver in a sunny hilly coastal city. Customers wave from the kerb; you pull up, they pick a destination, and you race there through traffic before their personal timer runs out. Money comes from the fare, from tips for risky driving (close passes, drifts, jumps, dashes) and from a time bonus for being early. A global clock ends the run. Remove the speed, the dense traffic you weave through, the per-customer countdown and the stunt tips, and it stops being this game.

## 2. Mechanics

### Camera and view
- **Chase camera**: behind and above the cab, swings with steering; no first person (memory).
- **Destination arrow and distance**: an arrow over the HUD points to the drop-off zone; a ring marks the stop spot.

### Driving
- **Car handling**: arcade driving, fast, light and loose; hills launch the cab into the air. Four drivers each have a different cab with slightly different attributes (Wikipedia).
- **Gears**: automatic or manual option, with reverse (memory).
- **Crazy Dash**: a gear-change trick that gives a burst of speed (name from search summaries; exact input and gain memory).
- **Crazy Drift**: a sliding turn that pays a tip (memory for exact rule).
- **Crazy Hop / Jump**: a small hop off the ground that can clear obstacles, and big air off hills pays a tip.
- **Crazy Through**: a near miss on another car without touching; oncoming traffic pays more; consecutive near misses multiply the tip; any collision resets the combo (search summaries).
- **Collisions**: cars bump and are slowed; no damage and no repair (memory).
- **Pedestrians**: jump aside; not a scoring item (memory).

### Fares and time
- **Customer**: stands at a marker. Marker colour tells trip length: red short, yellow medium, green long (manual summary). The size of the stop zone tells how hard the drop-off is.
- **Pick-up**: stop beside them; they get in and ask for a destination (memory: one to three options shown).
- **Customer timer**: each rider has their own countdown; if it ends, they jump out and pay nothing (Wikipedia). Duration depends on distance (memory).
- **Fare**: base fare from distance plus tips plus a time bonus from leftover rider time (manual summary). The base rises while riding (summary).
- **Run clock**: Arcade rules start at 1 minute and extend by time bonus (Wikipedia). Original rules use a fixed run of 3, 5 or 10 minutes; the cab stops when time ends (Wikipedia).
- **Licence at end**: letters S, A, B, C, D, E or none from total earned (manual summary); money thresholds are memory.
- **Free rides**: after drop-off the next customer is picked by driving to any marker; several customers wait at once (memory).

### Other
- **Crazy Box**: a set of mini challenges that teach tricks (bowling with the cab, popping balloons). One review counted nine plus four unlocked, 13 (summary); Wikipedia says over 100 ideas were cut down.
- **Unlocks**: top licence with all four drivers opens extra Crazy Box levels and special cabs (summary).
- **HUD**: score in money, time left, customer timer, arrow, a small speed meter, ranking at the end (memory).
- **Save**: high scores only (memory).

## 3. Themes and features

- Sunny, loud, bright coast city with steep hills, bridges and a park; no night.
- Four drivers with different cabs and personalities.
- Pop-punk soundtrack and shouted voice lines (rider praise, "crazy" call-outs).
- Real shop and food chains as drop-off targets.
- Short, replayable score-attack runs; a training mode.
- Console versions add a second city map.

## 4. Level layout and count

- **Counts**: 1 city in the arcade version; 2 in the console versions (arcade map and an Original map, Wikipedia). Map size in metres not found (memory: roughly 2 km across).
- **Destinations**: 3 generic (police station, rail terminal, lookout) and 5 brand shops in the first release (Wikipedia); many more spots are in the maps (memory, about 20-40 per map).
- **Layout style**: a dense street grid cut by hills, a harbour, bridges, ramps, a park and a stadium-like area; shortcuts through alleys and over rooftops; no loading.
- **Pacing**: no levels; difficulty comes from distance, traffic and the rider timer. Run length 1-10 minutes; mastery takes many runs.
- **Scaled for us**: one 300 x 300 m hilly city of block and ramp pieces, 6 customer spots, 12 destinations, 3-minute run.

picture wanted: a loose top-down sketch of a hilly city grid with markers and destination ring, our own shape.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Waiting customers (about 10-20 variants of people at markers) | Stand at a spot, wave; marker colour = trip length; ride in the cab; leave unpaid if their timer ends; cheer or comment on stunts (memory) | Villager-style bodies `s_pupil`, `s_granny`, `s_gent`, `s_biker`, `s_skater`, `s_cowboy` |
| E2 | Traffic cars (cars, buses, trucks, vans) | Drive lanes on a fixed loop, steady speed, do not dodge you much; solid bump; oncoming lane is a risk and reward | `car_sedan`, `bus_city`, `truck_pickup`, `van_delivery`, re-tinted |
| E3 | Pedestrians | Walk the pavement, jump aside when a cab comes; not scoring (memory) | `s_farmer`, `s_chef`, `s_worker` |
| E4 | Rival taxis (other cabs on the road) | Drive as traffic and may take customers? (not confirmed; memory says only traffic) | `car_taxi` in other tints (as traffic only) |
| E5 | The four drivers (player picks one) | Player-controlled; different top speed, pickup and grip numbers (memory) | `h_driver` and three other bodies (`h_mascot`, `h_hunter`, `s_biker`) |
| E6 | Crazy Box helpers (bowling pins, balloons) | Static targets that react to a hit | `traffic_cone`, `soda_can`, `bomb` |

Notes: there are no police, enemies or bosses. Traffic keeps lanes and ignores the player; the only AI that matters is customers appearing and the traffic loop.

## 6. Goals and achievements

Win: reach the highest licence and score before the clock ends. Lose: the clock ends; nothing is lost.

Achievement kinds (our words): 1. Deliver your first rider. 2. Deliver 5 riders in one run. 3. Deliver a green (long) rider. 4. Beat a rider timer with 10 seconds left. 5. Earn a chain of three close passes. 6. Earn a tip from a drift. 7. Earn a tip from a big jump. 8. Run a dash then drift. 9. Reach licence D, C, B, A, S. 10. Finish a 10-minute run. 11. Finish a 3-minute run. 12. Take one rider to every kind of place. 13. Go a full run without a bump. 14. Beat a rider timer on a short trip. 15. Pass every Crazy Box challenge. 16. Unlock the special cab. 17. Use every driver. 18. Score a record. 19. Earn a big single fare. 20. Finish with a score above a target.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the four drivers' names and looks | Our own cab driver crew, new names (names list) |
| Real brands as destinations: pizza chain, record store, sportswear, jeans, fried-chicken chain | Our invented shop signs (`shop_front`, `tavern_front`, `market_stall` retinted) |
| Licensed music (two pop-punk bands; PC version had three other bands) | Our own audio, two loops now (`music_walk`); needs new music |
| The two city maps and every specific street, hill and ramp | Our generated or hand-built city, same style and counts |
| The "Crazy" trick names (Through, Dash, Drift, Hop) | Plain names: close pass, dash, slide, hop |
| Voice lines and shouts | Our own lines |
| The taxi look (yellow cab with sign) | A differently coloured, differently shaped cab (`car_taxi` retinted and a new sign) |

Not allowed: no real brand name or logo, no band or song, no original street or district names, no voice clip, no driver name or copied cab design, "Crazy Taxi" as a title.

## 8. Match against what we already have

Base: none fits. The **walking sim** has smooth ground and goals but no vehicles, no physics, no timers on screen; the **block sandbox** has combat and creatures but a block world. Every vehicle game scores 0-10 (WHAT_WE_HAVE section 1).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Chase camera | `cam.offset` third person camera | 40 | Needs follow with speed and lag |
| M2 Car handling and speed | walking body, `mover` speed | 5 | A vehicle body is new |
| M3 Hills and air | ground sheet, gravity | 15 | Launch and landing |
| M4 Crazy dash | none | 0 | Speed burst |
| M5 Drift | none | 0 | Slide model |
| M6 Hop | jump | 15 | Cab hop |
| M7 Close-pass tip | none | 0 | Near-miss detection |
| M8 Collisions with traffic | creature hits | 10 | Car bumps |
| M9 Customer marker and colours | gate/notable markers | 10 | Colour by distance |
| M10 Pick-up and drop-off zones | goal reach | 25 | Zone with stop check |
| M11 Rider timer | none | 0 | Per-rider countdown |
| M12 Fare, tips, time bonus | none | 0 | Money counters |
| M13 Run clock | none | 0 | Global clock |
| M14 Licence rank | achievements list | 20 | Rank from total |
| M15 Destination arrow | none | 0 | World-pointing HUD |
| M16 Crazy Box | none | 0 | Challenge set |
| M17 Unlocks | achievements | 20 | Data |
| M18 Score HUD | one text label | 20 | Counters |
| M19 Four drivers | none | 5 | Four tuned cabs |
| M20 Save high scores | progress file | 20 | New file |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Customers | villager code, people models | 30 | Standing and waving |
| E2 Traffic cars | `car_sedan`, `bus_city` models; no vehicle AI | 10 | Lane follower |
| E3 Pedestrians | villager stroll | 40 | Jump-aside |
| E4 Rival taxis | `car_taxi` | 10 | Traffic only |
| E5 Drivers | `h_driver` | 20 | Four rigs |
| E6 Crazy Box helpers | `traffic_cone` | 25 | Physics knock |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 City map | `worldgen` and fixed level | 25 | Hilly roads and ramps missing |
| F2 Hills and ramps | ground sheet | 20 | Ramp pieces needed |
| F3 Destinations | `shop_front`, `tavern_front` | 40 | Placement and tags |
| F4 Second map | records | 25 | Another level |
| F5 PS1 look | PS1 renderer | 90 | Matches |
| F6 Music | 2 loops | 25 | Need pop tracks |
| F7 Menu | main menu | 85 | Data |
| F8 Achievements | list | 80 | Data |
| F9 Auto-player | walking-sim bot | 5 | Cannot drive |

Counts: mechanics 20, AI things 6, features 9; total 35. At 80 or more: 3 of 35 (8.6%): F5, F7 (85), F8.

## 9. To build (everything under 80)

Code:
1. **Vehicle body**: speed, steering, slide, hop, hills, collisions, chase camera. Lifts M1-M6, M8, E5.
2. **Fare loop**: customer markers, rider timer, fares, tips, time bonus, run clock, licence rank, destination arrow. Lifts M7, M9-M15, M18, M20.
3. **Traffic and pedestrian AI**: lane loops, jump-aside. Lifts E2, E3.
4. **Auto-player that drives a route.** Lifts F9.
5. **Crazy Box style challenges.** Lifts M16, E6.

Model / art:
- Re-tinted `car_taxi`; a new cab family of four.
- Ramps, bridges, hill-road pieces, shop signs (invented), customer markers.
- picture wanted: our four cabs and driver heads.
- New music (pop-punk style, our own).

## 10. Not verified

Looked up: Wikipedia (modes 3/5/10 minutes, arcade start 1 minute, four drivers, two stages, 3+5 destinations, two bands' music); search summaries of the Dreamcast manual (marker colours, licence letters, fare parts), a GameFAQs guide and a forum (near-miss multiplier, combo reset); a review (Crazy Box 13). From memory: all fares, tips, timers, map size, destination counts, pedestrian behaviour, gear options, camera, rival cabs, HUD, voice. The names of the stunts come from fan text and are trademark-like; flag for the owner. Our project: WHAT_WE_HAVE only.
