# Breakdown: Death Stranding (2019 original release, single player; the other players' structures become AI-placed ones)

Facts came from Wikipedia, Game Informer's term list, the developer's own tips page (kojimaproductions.jp), a Chinese fan wiki page on BTs (biligame) and search summaries. Anything marked "(memory)" was not confirmed.
Edition: the 2019 PS4 game. The 2021 Director's Cut additions (cargo catapult, jump ramps, extra weapons, a race track) are NOT counted; Death Stranding 2 is not counted.

## 1. Core idea

A slow walking game about carrying too much over rough ground. You are a courier: you take orders to far places, pack a heavy stack of cargo on your back, and walk it over an empty land where the ground tilts, rivers rise, rain ages everything it touches and invisible things hunt by sound. The fun is route planning and body balance: weight shifts your centre, steep slopes and water make you stagger, a fall damages the cargo, and a good delivery earns "likes" that make you stronger. Tools you build (ropes, ladders, bridges, roads, power points) stay in the world and make the next walk easier. What cannot be removed: heavy cargo that changes how you walk, ground that matters (slope, depth of water, rock), scanning ahead to pick a route, danger you avoid by being quiet more than by fighting, and a world slowly made easier by things you (or others) leave behind.

## 2. Mechanics

1. **Third-person follow camera**: over-the-shoulder, free orbit with the mouse, shows the cargo stack on the back. Not looked up in detail; kept as plain third person.
2. **Walk, run and stop**: walking speed depends on the stick push; running tires you; stopping to look is encouraged. Speed falls with load (the exact curve is not published; (memory) heavy loads cut speed about a third).
3. **Balance**: cargo weight and where it sits make you lean; holding both shoulder buttons steadies you and tilting the stick leans against the sway. Too much sway means a stumble and a fall. The developer tips say jumping while steady also dodges attacks.
4. **Stumble and fall**: on steep slopes, in strong current, or when hit, you fall; cargo takes damage by the impact and by the fall.
5. **Stamina**: runs down while walking and carrying; low stamina weakens balance and raises the risk of trips (developer tips). You drink from a canteen to refill it and rest on the ground to recover it; resting by a cairn is faster.
6. **Cargo weight and capacity**: total weight of everything on your back and hands decides speed and balance; your capacity rises with level-ups from likes. The kg figures are (memory) and are only a guide.
7. **Cargo stacking and packing**: you place containers by hand on the back, sides and top; the arrangement changes your centre of gravity. Auto-arrange exists.
8. **Cargo damage**: each package has a condition bar; falls, hits, rain and being thrown wear it. Damaged cargo lowers the delivery rating. Repair spray fixes containers; a cuff reading shows the damage rate.
9. **Throwing and melee with cargo**: cargo can be swung or thrown to hit people; it damages the cargo, so fragile loads should not be used (developer tips).
10. **Orders**: a list of deliveries, each with items, a weight, a time limit (often none), a rating sheet; standard, optional, premium and "lost cargo recovery" kinds. The 2019 game has a story order chain plus many free orders.
11. **Delivery rating and likes**: on delivery a grade comes from time, cargo condition, and quantity; likes are added to a score that levels up your stats and your standing with each place. Other people's structures also earn them likes when used.
12. **Level-ups of the body**: stats gain from likes and from walking (stamina, balance, capacity, strength); a "grade" grows. Exact points (memory).
13. **Odradek scanner**: a sweep that shows ground steepness, structures, and (with the detector on) things in the rain; it pings and shows arrows toward cargo and ranges. The Game Informer list also says it maps steepness and finds structures.
14. **Route planning on a map**: the map shows ground steepness colour only after scanning; you place a path marker; walking shows footpaths that wear in where many people walk.
15. **Ropes, ladders and climbing anchors**: placed by hand: a ladder bridges a gap or a short cliff; anchors let you rope up and down a wall; ropes are carried and hang from posts. Placed items are not saved forever (see 22).
16. **Building with the constructor**: a portable machine prints structures from a blueprint plus materials (ceramics, metals, resin, chiral crystals); the list includes bridges, watchtowers, generators, postboxes, safe houses, roads (roads are a later thing; (memory) from chapter 3 onward), jump pads (2019 had zipline later; (memory)).
17. **Generators and power**: vehicles and exoskeletons need a charge; a generator charges those within a radius; battery drains faster in water and in rain.
18. **Vehicles**: a reverse trike (three-wheel bike, one rider, small cargo shelf) and a truck (large load, MULEs can disable it with electric spears). Both can cross rivers to a limited depth; red markers show a depth that sinks the vehicle (developer tips). Rough ground can damage or stick them.
19. **Exoskeletons**: legs-and-back frames that raise capacity and speed but drain a battery (power skeleton for load, speed skeleton for pace); (memory) they unlock later.
20. **Rivers and water crossing**: shallow water slows you; deep water pushes you and floats away your cargo; you check depth by scanning and walking in with the foot gauge.
21. **Timefall (rain)**: a weather state that ages anything under it: cargo conditions fall faster, equipment wears, and the rain also marks BT danger. Postboxes and safe houses give shelter; a cape or umbrella (memory) reduces the damage.
22. **Structure decay**: things you build stay a long time but erode in the rain; a structure used by others is kept longer; Wikipedia says structures left online are eventually destroyed by timefall. In our single-player version: the world places AI "visitor" structures near good spots and they erode too.
23. **Likes and shared structures**: structures built by other real players appear in your world and can be used; you can like them. We replace this with a deterministic AI placer (section 5, AI row E15).
24. **Postboxes and the private room**: a postbox stores cargo safely for orders and shelter; the private room at a base saves, restores health and lets you shower, change gear and see likes.
25. **Cargo scanning by enemies**: enemy camps ping a cargo reading when you enter their pole line (developer tips); they are drawn toward the ping.
26. **Stealth**: crouch, grass cover, rocks, a blind-spot approach, a silent hold-up from behind with the rope (developer tips).
27. **Holding your breath**: stops noise and lets you pass a hunting BT (powerpyx). It drains a short breath bar.
28. **Detecting BTs**: a baby in a jar (detector) feeds the scanner; without it the BT is shown only by footprints and sound; the scanner arrow shows distance.
29. **Weapons that use your blood**: grenades and bullets made from blood; hematic grenades damage BTs; blood bags refill your blood; too little causes anaemia (developer tips). Ammo kinds in the 2019 game: handgun, assault rifle, bola gun, lethal and non-lethal grenades and strand weapons (memory).
30. **Strand (rope) as a weapon**: used to parry and subdue attackers, binds them; a counter on a hit that opens them up (developer tips).
31. **Cutting a BT's cord**: close-up stealth kill of a BT you scan; cords tie them to the world; red BTs ignore blood weapons so only cords or other ammo hurt them (biligame).
32. **Boss fights against giant BTs**: a captured player is dragged into a tar zone with a big BT; weak spot to hit; survive or lose cargo (biligame).
33. **Void-out**: when a BT devours a person or a dead body is left, a crater is blown; craters stay as permanent untraversable pits (Wikipedia).
34. **Corpses**: dead bodies must be taken to an incinerator or they turn; carrying a body is a cargo task.
35. **Chiral network and shared cargo**: players can leave lost cargo and tools; a pick-up of someone else's lost cargo is an order. In our version AI porters "lose" cargo on the map.
36. **Saving**: save at your private rooms and at safe houses; autosave on delivery.
37. **Rest and shower**: rest at a shelter bed to regain stamina; an item breaks sleep tension; (memory) 3 sleep modes.
38. **Chapter and region structure**: story chapters called episodes (number (memory) 14); three regions east to west (search summary); gated by a restore-the-network goal in each place.
39. **Cutscene-heavy story**: long cinematics between travel; replace entirely with our own short text intros.
40. **Photo mode and strand contract list**: not needed.

## 3. Themes and features

- Lonely, grand, quiet walking through huge mossy and rocky land with sparse ruins; large open sky.
- Rain that ages things: a clean "weather is a hazard" mood.
- Heavy bodies: effort shown by posture, sway and breathing.
- Distant human settlements as relief, with friendly staff and a short order board.
- Hostile remnants: scavenger gangs who steal cargo and a rival cell who kill porters.
- Ghosts in the rain: invisible things you can only sense by sound and a gauge.
- A "give and take" network: things left behind by strangers help you.
- Our tone: a post-flood courier game; no afterlife or birth lore. The invisible danger is "fog wisps" (new name), the rain is "dust rain" or "salt rain".

## 4. Level layout and count

- One huge walk-through land in three regions laid east to west (search summary); the 2019 map is one continuous map with scattered settlements (Wikipedia: Knot Cities and survivalist shelters). Exact settlement counts (memory): about a dozen central towns/shelters.
- Travel is free-roaming with gates: each region opens when the story chain reaches its goal (a network restore); you cannot skip ahead because the road is long.
- Ground types: steep rock, mud, scree, snow fields, river valleys, wetland, lava fields, tar zones; slope rules matter more than scenery.
- Enemy zones: BT patches in rain (a few per region), scavenger camps (about 15 to 20 across the map ((memory))), rival-cell camps near story points.
- Pacing: a run is about 40 to 60 hours (memory); delivery trips are 5 to 20 min each.
- Our layout: a smooth endless world (worldgen) with a fixed set of 8 to 12 "depots" (our base kind) spread out; each order links two depots; rain zones and camps seeded by `worldgen`; a goal of "restore the line" in 3 stages. Layout recorded as style: wide valleys, ridges, rivers; never a copy of the original map.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Floating BT (the small drifting kind seen first) | Roams a patch in rain; no sight, hearing only; any run or noise near it attracts it, it grabs the player and drags them to a big one (powerpyx, biligame); holding breath hides you; cord cut kills; blood grenade stuns it for a while; bola binds ~20 s (biligame) | `jellyfish` (drifting bell) |
| E2 | Standard humanoid BT (most common) | Same sound sense; patrols a loop in the rain; HP by difficulty; the capture circle (about 15 m, tar) pulls you down (biligame) | `wrapped_shambler` |
| E3 | Fat BT | Same, bigger HP (biligame) | `armoured_ogre` |
| E4 | Baby BT | Tiny, low HP, hard to see, grabs unnoticed | `rat` |
| E5 | Hunter (gold) BT | Glows, moves fast, wide patrol, high HP, cord hard to cut, drops big crystal reward (biligame) | `wasp_swarm` |
| E6 | Red BT | Immune to blood weapons; killed only by cord or special ammo (biligame) | `ghost` in red tint (colour change only) |
| E7 | Giant BT | At least twice normal size; no binding or cord; killed by guns (biligame) | `stone_golem` |
| E8 | Catcher boss: dolphin type | Leaps from the ground; head is weak spot (biligame) | `sand_worm` |
| E9 | Catcher boss: octopus type | Mouth weak spot behind tentacles; strong urge to devour (biligame) | `spider_queen` (new look wanted: arms in front) |
| E10 | Catcher boss: lion type | Head weak spot; 2-4 per zone by difficulty (biligame) | `wyrm` |
| E11 | Scavenger gang (MULEs) | Patrol camps with sensor poles; cargo scan ping when you enter (kojima tips); they alert and run to the ping; group melee, stun spear that disables vehicles; trucks patrol; defeat by binding, hold-up from behind; loot respawns after they recover | `goblin` and `orc_brute` leaders (keep kit as scavenger hunters) |
| E12 | Rival cell fighters (Demens / terrorists) | Armed with guns and kill porters; ambush on story routes; stronger and lethal; Higgs boss is a one-off duel (story; not copied) | `s_ninja`-style bandits in dark clothes with `knife` (new colour only); duel boss: `knight_enemy` |
| E13 | Truck-driving patrol | A truck that chases porters on roads; electric spear disables vehicles | `go_kart` as enemy vehicle (new model wanted: a roofed scavenger truck) |
| E14 | Friendly settlement staff | Give orders, hand out items, thank by likes; no AI behaviour besides standing | `h_farmer`, `h_builder`, `h_healer` |
| E15 | Other players' structures and tools | Appear in the world as ropes, ladders, bridges, generators; wear down by rain; need liking | AI placer: from the world seed it places 1 structure per 150 m on the likeliest route (steep and wet spots), with a "like" counter. Needs a model: `rope_bridge`, `ladder`, `bridge_segment`, `torch_pole` |
| E16 | Lost cargo of other porters | Lies on the ground to be recovered for a reward | Spawned `cardboard_box` with a marker |
| E17 | Wild animals in rain land | Not a real mechanic in 2019 (memory: only some crab-like things); skip | none |

Behaviour patterns to cover: E1-E4 = sound-only hunters; E5 = fast roaming hunter; E6 = immune type; E7 = big armoured slow; E8-E10 = boss capture patterns (leap, tentacle, lunge); E11 = alarmed group; E12 = armed ambusher; E13 = vehicle patrol; E15 = world-placed helpers.

## 6. Goals and achievements

Win: restore the network across all three regions by completing the story order chain. Lose: none outright; a death in the story returns you to a checkpoint ((memory) you wake at the last private room); cargo destroyed ends that order.

Achievement kinds (our words): finish the first delivery; deliver without any damage; deliver 10, 50, 100 orders; reach a certain total of likes; build a first bridge; build a first road piece; use a stranger's structure and like it; cross a deep river without falling; carry the maximum load; survive a capture and escape; bind a scavenger; take a camp without being seen; use the cord on a rain-ghost; reach each of the three regions; own a vehicle; reach full stamina level; repair 20 containers; never run out of blood.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Sam, the company names, all story characters | Our courier "the walker" (`h_survivor`) and a depot clerk; names generated |
| Odradek, BB, chiral network and terms | "scout wand", "lamp jar", "line network" |
| BTs and beached things | "fog wisps" (name); models in section 5 |
| MULEs, Demens, Homo Demens | "hoarders" and "breakers" |
| Timefall | "dust rain" |
| Bridges, UCA, Knot Cities | "the Line", "depots" |
| Strand weapon | "tether" |
| The map, towns, orders, cutscenes | New generated map; own short order texts |
| Soundtrack | Own `music_walk` loop |

Not allowed for a building agent: the original's map layout, city names, order list, story, cutscenes, voices, cast, songs, the exact weapon and gear list.

## 8. Match against what we already have

Base: Walking sim (smooth world, one body, pickup). Combat, health, creatures live only in the block sandbox and cannot be used in the walking sim without a move.

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 third person camera | Walking sim third person, fixed offset | 60 | Add mouse orbit |
| M2 walk, run | Walking sim `_move` (speed 4, no sprint) | 50 | Add sprint and stamina use |
| M3 balance | none | 0 | New lean/sway model |
| M4 stumble and fall | Fall out of world only | 10 | New ragdoll-less stagger state |
| M5 stamina | none outside hunger | 10 | New bar and low-stamina effect |
| M6 cargo weight capacity | none | 0 | New carried-mass value that scales speed |
| M7 cargo stacking | Inventory (sandbox, 36 slots) | 20 | New back-stack visual |
| M8 cargo damage | Tool wear bars | 30 | Reuse wear idea for packages |
| M9 throw and melee with cargo | none | 0 | New throw |
| M10 orders | Achievements and `next` level chain | 20 | New order list and rating |
| M11 delivery rating, likes | Achievements counters | 20 | New rating score |
| M12 body level-ups | Sandbox xp levels | 40 | Move xp, tie to stats |
| M13 scanner | none (auto-player map only) | 10 | New terrain overlay |
| M14 route map | none | 0 | New map UI |
| M15 ropes, ladders | Ladder blocks (sandbox) | 30 | Move to smooth world, anchors new |
| M16 constructor | Crafting and placing blocks (sandbox) | 30 | New build menu on smooth world |
| M17 generators | none | 0 | New charge radius |
| M18 vehicles | none | 0 | New vehicle controller |
| M19 exoskeletons | none | 0 | New |
| M20 rivers and water | Flowing water slows 0.55 (sandbox) | 30 | Depth rule new |
| M21 rain weather | Day/night only | 10 | New weather and wear |
| M22 structure decay | Leaves decay rule | 20 | Timer wear |
| M23 shared structures | none | 0 | AI placer |
| M24 postbox, room | Bed and chest (sandbox) | 40 | Reuse bed/chest idea |
| M25 cargo ping | creature notice 16 m | 30 | Cargo trigger |
| M26 stealth | none (no sight cones) | 10 | New |
| M27 hold breath | none | 0 | New |
| M28 BT detection | none | 0 | New |
| M29 blood weapons | bow and bolts | 30 | New ammo kinds |
| M30 strand | none | 0 | New rope hit |
| M31 cord cut | melee | 20 | New |
| M32 boss capture | dragon (code) | 20 | New scripted capture |
| M33 void-out | boomer `area` with breaks_blocks | 50 | Craters need a smooth-ground dent |
| M34 corpses | death bundle | 30 | Carry body |
| M35 lost cargo | death bundle pickup | 50 | Reuse pickup |
| M36 saving | sandbox save | 40 | Walking sim saves only level reached |
| M37 rest and sleep | bed skip to morning | 50 | Reuse |
| M38 regions gates | gates every `gate_every` m | 50 | Region goals |
| M39 cutscenes | loading screen | 10 | Text intros |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1-E4 sound hunters | notice 16 m, chase, no sound sense | 20 | New sound rule; models done |
| E5 fast hunter | `shadow_hound` pack 3.0 speed | 50 | Wire speed and glow |
| E6 immune | none | 10 | Data flag |
| E7 giant | `boss` code only | 30 | Needs a boss kind |
| E8-E10 capture bosses | dragon attacks | 20 | New capture state |
| E11 scavenger group | hostile + data attacks | 40 | Pole line trigger new |
| E12 armed ambusher | ranged creature | 50 | Add `lethal` |
| E13 truck patrol | none | 0 | Vehicle AI |
| E14 staff | villagers | 60 | Orders new |
| E15 AI structure placer | none | 0 | New |
| E16 lost cargo | none | 30 | Spawn item |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 endless smooth world | worldgen chunks | 70 | Add slope and river rules |
| F2 depots | notables and fixed items | 50 | Place by record |
| F3 rain zones | none | 0 | New |
| F4 camps | village generator (blocks) | 20 | New in smooth world |
| F5 three regions | biomes | 50 | Region data |
| F6 HUD | one text label | 10 | New bars |
| F7 menu | main menu | 80 | Rename |
| F8 achievements | achievements.cpp | 70 | Data plus new counters |
| F9 auto-player | walking-sim bot | 30 | Teach orders |
| F10 sound | 54 ids | 60 | Add rain |

Counts: mechanics 39, AI 11 rows, features 10, total 60; at 80 or more: 1 of 60 (2%).

## 9. To build (everything under 80)

Code (most unblocking first):
1. Carried-weight, balance and stamina on the walking body (M2-M7, M3, M5, M6: lifts about 10 rows).
2. Orders, ratings and likes (M10, M11, M12, F8).
3. Weather and wear (M21, M22, F3).
4. Sound-only hunter AI inside the walking sim plus captures (E1-E10, M32).
5. Structure placement, ropes and ladders on smooth ground (M15, M16, M23, E15).
6. Vehicles and power (M17-M19, E13).
7. Scanner and map overlay (M13, M14, M28).

Model / art: `jellyfish` is usable; new models: scavenger truck, small back-pack, carried boxes in 3 sizes, generator, rain cape. picture wanted: a packed back stack, for the cargo model.

## 10. Not verified

- Looked up: Wikipedia (release dates, structures, MULEs), Game Informer terms list, developer tips page (balance, stamina, MULE poles, vehicles), biligame BT page (BT types, capture circle 15 m, bola 20 s, 5 min clear weather).
- Failed: Fandom (refused), GameSpot guide (403).
- Still from memory: episode count (14), settlement and camp counts, weight kilograms, speed curve, ammo list, gear unlock order, run length, exoskeleton details, sleep modes, Director's Cut items.
- Our project: read only WHAT_WE_HAVE, no code.
- Owner decision: BT behaviour is the game's trademark; kept, with different looks and names.
- Page text addressing me: none seen.
