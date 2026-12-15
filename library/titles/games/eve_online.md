# Breakdown: EVE Online (2003, persistent online space MMO; the other players and corporations are AI here)

Facts looked up on Wikipedia and the EVE University wiki (security status, skills, mining, missions, market, war declarations). Ship stats, capacitor, tracking and warp numbers were not found on a readable page and are from memory, marked "(memory)". Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

You are one pilot in a huge shared galaxy of star systems linked by gates. You fly one ship at a time, earn money by mining, fighting pirates, hauling or trading, and spend it on better ships and skills. Skills train by the clock, not by play. The danger of a place depends on its security level: safe near the home worlds, lawless far out. Everything is owned and made by players: ships are built from mined ore, prices come from the other players, corporations (guilds) hold land and fight wars. Losing a ship is permanent and usual. What cannot be removed: ships you can lose, a map where danger rises with distance, a player-made economy (here AI-made), and skill that grows in real time.

## 2. Mechanics

**Camera and view**
- **Ship camera (orbit camera)**: third-person orbit round the ship, zoom in and out, plus a top "tactical" overlay; you click objects in space, there is no first person. (memory)
- **Overview list (new mechanic)**: a table of everything nearby with distance, name and type; you click rows to target. (memory)

**Movement**
- **Flight by command (click to move)**: you do not steer; you click "approach", "orbit at N km", "keep at range" or "warp to" and the ship obeys. (memory)
- **Warp (warp jump)**: a ship over a minimum distance (about 150 km (memory)) flies at several AU per second to a place in the same system; takes a few seconds to align first (small ships about 2-4 s, big ships 10+ s (memory)).
- **Gates and docking**: a gate jump moves you to the next system; stations are docked at, which saves the ship and lets you trade.
- **Tackle**: a warp scrambler or disruptor stops a target warping while it is within a short range. (memory for ranges; effect confirmed on the EVE University wiki)
- **Cloak and sneaking**: some ships hide from other ships. (memory)

**Combat**
- **Layers (energy shield)**: damage hits shields first, then armour, then hull; at zero hull the ship is lost and the pilot ejects in a capsule. (shield then armour confirmed)
- **Damage kinds (damage types)**: four (electromagnetic, thermal, kinetic, explosive); each layer resists them differently. (memory)
- **Weapons (shooting)**: turrets (hit chance falls with range beyond "optimal" and with target speed across the line of sight) and missiles (flight time, always hit but can be shrunk by size and speed); drones are small remote ships launched from a bay. (memory)
- **Capacitor (new mechanic)**: one energy meter powers weapon cycles, shields boosters, warp drives and tackle; empty means nothing runs. (memory)
- **Lock and target (lock on)**: you lock targets one by one; locking takes seconds and has a range cap (about 20-250 km by ship (memory)). Max simultaneous locks depends on skills.
- **Electronic warfare (jamming)**: jam a lock, dampen range, slow, drain capacitor; used by pilots and rats. (memory)
- **Fitting (equipment slots)**: slots (high for weapons, mid for shield/tackle, low for armour/speed, rigs) limited by power grid and CPU. (CPU and grid confirmed on EVE University wiki)

**Security and law**
- **System security (new mechanic)**: 1.0-0.5 high (police respond), 0.4-0.1 low (some guns, no police), 0.0 to -1.0 null (no law); wormhole space counts as -1.0.
- **Police response (wanted level)**: in high security an unprovoked attack is punished only after it starts; the attacker is destroyed. Suspect (yellow) and criminal (red) timers let anyone shoot you.
- **Personal standing (reputation karma)**: a number from -10 to +10; at -5 you are an outlaw and anyone may shoot you even in safe space; below -2 faction police attack you on arriving in the safest systems, one band per half point down to -4.5 for 0.5 systems.
- **Sentry guns**: invulnerable guns that fire at you while you stay on the grid after a crime.
- **Pod (capsule) (new mechanic)**: after the ship dies you are a capsule; police do not attack capsules; losing it sends you back to your clone at a station. (memory)

**Skills, resources and economy**
- **Skill training (offline progress)**: real-time; you queue skills and they train even offline; the queue holds 50 skills up to 10 years; levels I-V need 250, 1,414, 8,000, 45,255 and 256,000 points at the base rank (250 x rank x 32^(level-1)); an unmodified character gains about 30 points a minute, and half that on the free tier.
- **Attributes (character stats)**: five (intelligence, perception, charisma, willpower, memory); a skill uses a primary and a secondary; implants and a yearly remap change them.
- **Mining**: lock an asteroid, run a laser; one cycle is 15-45 s, ore arrives at the end of the cycle; range about 10 km (strip miner 15 km); the ore hold fills (small miner 5,000 m3, big barge about 11,500 m3); a cycle finishes even if the rock is empty; critical yield 1% chance for +200%.
- **Ore by security (new mechanic)**: simple ores in safe space, coherent in low, complex in null; belts empty and do not refill until the daily server restart.
- **Refining and building**: ore is refined to minerals, minerals plus a blueprint become ships and modules; blueprints are copied and improved with research. (memory for the build times)
- **Market (market prices)**: per-region buy and sell orders; broker fee 3% base (less with skills and standings, minimum 100 ISK), sales tax 7.5% base falling 11% per skill level; orders can part-fill.
- **Missions**: agents give courier, mining, trade and combat ("security") missions; levels 1-5 (1 frigates; 2 cruisers; 3 battlecruisers; 4 battleships, needs the paid tier; 5 group or capital fights in low security only). Rewards: money, loyalty points, bounties, loot. Offer lasts 6-7 days; 7 days to finish after accepting; a bonus timer of 10 minutes to 6 hours; declining twice inside 4 hours costs standing.
- **Loyalty points (new mechanic)**: base x (1.6288 - system security) x (1 + 0.1 per connections level); a 0.5 agent pays 80% more than a 1.0 agent.
- **Standings (factions)**: missions raise standing with the agent's corporation; shooting a faction's ships lowers standing with it; every 16 missions of a level grants a storyline offer.
- **Loss (new mechanic)**: a destroyed ship and cargo are lost (part of it drops as loot and wreck); insurance pays a share. (memory)

**Corporations and war**
- **Corporation (new mechanic)**: a CEO, directors and roles; shared hangar, wallet, tax on member income; corporations form alliances.
- **War declaration (new mechanic)**: only a CEO or director of a corporation that owns a structure; 500 million ISK a week; 24-hour wait, then one week where fighting in safe space is allowed; the defender can make it mutual (no fee, ends only by retract); ends by unpaid fee, surrender, destroyed headquarters; two-week lockout after a surrender.
- **Structures (territory)**: player-owned stations and customs offices that can be shot and taken.

**Saving and UI**
- **Persistent server (new mechanic)**: the world never pauses; your ship sits in space for a while after you leave.
- **UI (cursor picking)**: windows for market, inventory, fitting, skills, map, chat; all cursor-driven.
- **Galaxy map (overworld map)**: gate-linked graph of systems coloured by security; route planner. 7,805 systems stated in the lead of the Wikipedia article (the same article's universe section says more than 5,000 plus 2,500 wormhole systems: the two conflict).

## 3. Themes and features

- Hard science-fiction setting with four rival great powers and a fifth hidden power; no names kept (see section 7).
- Tone: cold, grown-up, economic; players are the story.
- Safe core, low-law fringe, lawless frontier, hidden wormhole pockets that open and close.
- Pirate and rogue-AI factions in belts, a raiding faction that invades whole regions ("incursions"), ancient hidden-site guards.
- Four play styles: miner/builder, fighter, trader, explorer; piracy, scams and spying are allowed by the rules.
- Subscription plus a free limited tier; a token that turns real money into game money (not the reverse).
- Tech levels: basic, specialised (harder to make), and modular strategic ships.

## 4. Level layout and count

- **No levels**: one persistent galaxy of stars joined by gates. 7,805 systems (Wikipedia lead; see conflict above).
- **Layout style**: systems are small instances with 1-3 gates, belts, planets, stations; regions are clusters of systems with one market each; security falls with distance from the home regions.
- **Progression**: no fixed order. Gates are the only gating: dangerous space is open to anyone willing to lose a ship; skills gate which ships and modules you can fly; the paid tier gates level 4-5 agents.
- **Run length**: unbounded; a first session of mining and a mission is 1-2 h; a ship fit and a first fight in 10-20 h. (memory)
- **For our version**: one small "cluster" of 5-8 systems, each a fixed area, three security bands.

**Units in play order** (the original's own units; sources in section 10). The game has no levels; its units are the bands of space a new pilot moves through:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Tutorial and starter system: outer space round a space station in the safest band | one system with a station, belts and a gate | about 30-60 minutes (memory) | camera, the overview list, flight orders, lock and shoot, warp, docking; then a flight to the station of the career agents |
| 2 | Career-agent station system: five agents in one station (EVE University wiki) | one system and its neighbours | 3-5 hours for all five careers (memory) | short mining, combat, hauling, exploring and industry tasks; first ship gifts |
| 3 | Safe space (security 1.0-0.5) | most of the home regions | tens of hours (memory) | level 1-3 missions, simple ores, market trading, police response |
| 4 | Low-law space (0.4-0.1) | the fringe regions | many hours (memory) | gate camps, coherent ores, no police, sentry guns only |
| 5 | Lawless space (0.0 to -1.0) | the outer regions | open-ended | complex ores, structures, corporation wars and fleets |
| 6 | Hidden pockets (wormhole space) | about 2,500 systems (Wikipedia) | 1-3 hours a trip (memory) | scanning, ancient site guards, closing connections |

**Unit 1 for our build**: unit 1, the starter system: a space station in outer space in the safe band, one asteroid belt and one gate, one system of our 5-8 cluster, about 30-45 minutes.

## 5. Everything with AI

Roster is huge, so grouped by behaviour pattern (22). Health class: light = few hits, medium, heavy; in our game the layer system stays (outer ring then inner ring then core).

### Other players and corporations (AI standing in)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Solo miner players | Park at a belt, lock rocks, mine until the hold fills, haul to a station; flee when an unknown or hostile appears within about 30 km (memory); skill and ship grow slowly. | **Rockpecker** pilot in a `tiny_ufo` hull; AI loop: mine, dock, sell, repeat; runs to the nearest dock when a wanted pilot appears. |
| A2 | Hauler and trader players | Buy low in one region, fly gate to gate along a route, sell high; avoid low-security gates unless escorted; their prices move the market. | **Carrier clerk** pilot in a `van_delivery`-shaped freighter hull (new model: boxy cargo barge); AI trades on a price table, takes the safest route. |
| A3 | Mission-runner players | Accept an agent task, fly there, kill NPC rats, loot, return, repeat; pause to repair at a station. | **Contract hand**; AI picks tasks by level, fights with a typical fit, retreats at 30% inner ring. |
| A4 | Gate-camping pirates | Sit at a gate in low or null space in groups of 2-5, tackle anything arriving, kill it, pod it; leave if outnumbered. | **Gatekeeper gang** (3-5 AI pilots in `hover_mine`-style hulls); AI scrambles first, focuses fire on one target, leaves when losses pass 40%. |
| A5 | Ganker players | Attack a rich target in safe space, accept being destroyed by police afterwards, loot first; target chosen by hold value and weak defences. | **Smash crew**; AI picks the richest weak hauler in a safe system, strikes with enough damage to kill before police arrive (fixed timer), takes loot. |
| A6 | Small-gang roamers | 4-8 fast ships hunt in low and null space, avoid bigger groups, kill stragglers; call for help. | **Prowl squad**; AI roams along gates, picks fights it can win by comparing summed damage, retreats otherwise. |
| A7 | Large fleet fighters | 20-200 pilots in roles (damage, repair, tackle, scouts, a leader giving orders); focus fire on a called target; fight at structures. | **Fleet block** (10-20 AI): scout first, one leader AI calls the target, damage ships shoot it, repair ships heal the ones being shot. Cap at 20 for the frame rate. |
| A8 | Scouts and spies | Fast cloaked or small ship that watches gates and reports enemy positions; one pilot's report drives group moves. | **Peeper** pilot; AI sits at a gate, writes sightings into a shared map for its group. |
| A9 | Corporation as a group | CEO, members with roles, shared money and tax, takes and holds structures, declares wars for 500 million a week. | **Guild house**: AI "house" with a purse, tax, a list of members and rivals; declares war when richer than the target by a ratio; pays weekly or war ends. |
| A10 | Alliances and diplomacy | Several corporations share standings (friend, foe); allies do not shoot each other. | AI houses keep a friend/foe table; blue/red ships on the overview. |
| A11 | Market traders and station trading | Place buy and sell orders just above and below the best, re-list when undercut; set the prices. | **Stall keeper** AI: reads best buy/sell, undercuts by 1%, pays fees as in section 2. |
| A12 | Builders (manufacturers) | Buy ore/minerals, build ships, sell on the market; restock when stock is low. | **Wright** AI: crafts from a recipe table, restocks by price signal. |

### NPCs

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | Belt pirates ("rats", small) | Spawn in groups of 3-6 at a belt; lock the nearest player within about 50 km (memory); approach, orbit, light damage; weak health; bounty paid by police on kill. | **Hull crab** [`crab`]: small armoured crabs on sleds; groups of 3-6, orbit and nip. |
| N2 | Pirate cruiser-class named rats | Heavier, 1-2 per spawn, use tackle and webs, medium health, better bounty and loot. | **Ridge scuttler** [`scorpion`]: mid-size armoured scorpion with a sting that slows. |
| N3 | Pirate battleship rats (mission bosses) | Heavy damage, big health, slow, spawn in mission pockets in waves of 6-12. | **Cinder hulk** [`armoured_ogre`]: huge round hull-brute. |
| N4 | Officer rats (rare named) | Very rare spawn, huge health, best loot. | **Gilded warden** [`stone_golem`] retinted gold; one per 200 spawns. |
| N5 | Mission NPC waves | Fixed spawn lists triggered by crossing a point or killing a group; later waves arrive after the first dies. | Same trigger rules, data list per mission. |
| N6 | Rogue drones | Mindless drones in swarms; drift toward the nearest ship; low health; swarm sizes grow with level. | **Drift mines** [`hover_mine`], swarms of 8-20. |
| N7 | Ancient site guards ("sleepers") | Stand still until you enter a site, then focus the first ship that fired; fire drains the capacitor; very high damage; guards a loot room. | **Hollow sentinels** [`turret`] and [`robot_guard`]; one fire pulse drains your energy meter. |
| N8 | Incursion raiders | A big timed fleet that parks in a whole constellation, locks area to everyone; players team up to beat it for a large reward. | **Tide marchers**: waves of [`mech_walker`] with a spawn timer; one event per cluster per 2 hours. |
| N9 | Police (faction navy and the neutral police) | In safe space: spawn on a crime within seconds, kill the criminal; gate and station sentry guns fire at wanted ships. | **Warders** [`robot_guard`] and **warden turret** [`turret`]; spawn timer by security band (high: 6 s, low: none). |
| N10 | Agents and station staff | Fixed NPCs in stations; offer missions by level, reputation; stand still. | **Contract clerk** [`h_civilian`] in a station room. |
| N11 | Insurers, brokers, NPC buy orders | Always-available NPC traders at fixed price. | **Pawn broker** [`h_farmer`]; fixed price table. |
| N12 | Exploration sites guards and data hazards | Hidden sites revealed by scanning; some guarded by waves, some trapped. | **Hidden pocket** scan event; guard waves as N5. |
| N13 | Planet and moon structures AI | Defences at structures: shoot attackers while shield stays up; reinforce timer when down. | **Beacon bastion** [`watchtower`] AI; two-stage timer. |
| N14 | Capsule pilots (the player's pod) | An ejected pilot flies slow, cannot attack, must warp to a station. | The pilot is a small ball [`soda_can`-sized capsule, new model: egg pod]; slow flight, flees. |

## 6. Goals and achievements

- **Goal**: none fixed; make your own: wealth, ownership, power, fleet victory. There is no end; you can lose a ship at any time.
- **Win**: no win in the original; our build counts unit 1 done when its must-complete list is done.
- **Lose**: a ship is lost; a corporation loses a structure; a character may be removed from play by being in debt to nobody; no game over.

**Unit 1 must-complete** (each one a check can tell is done):
- Undock, lock one asteroid and mine until the hold is full.
- Dock and sell the ore on the market.
- Beat one group of belt raiders (N1) and collect the reward.
- Finish one level-1 task from the station clerk.
- Warp to the gate and jump to the next system.
- **Achievement kinds** (our own words): 1) first ore mined; 2) hold filled; 3) first sale on the market; 4) first ship built; 5) first police crime survived; 6) first rat killed; 7) kill 100 rats; 8) level-1 task finished; 9) level-3 task finished; 10) first gate jump through a dangerous band; 11) lose a ship and recover; 12) first skill finished; 13) skill level V reached; 14) join or found a house; 15) win a house war; 16) beat a raid; 17) hold a beacon for a week; 18) 1,000,000 coin earned in a day; 19) explore a hidden pocket; 20) visit every system in the cluster.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The name "EVE", "Capsuleer", "Tritanium" etc. and every ore, ship, module and skill name | Our names: new ore names and ship hull names in a data file (new model per hull kind) |
| The four great powers, their ships and designs, and the hidden fifth power | Four invented houses with their own colours and hull shapes |
| The currency "ISK" and "PLEX" | **Coins**; a token item that can only be earned in play |
| "CONCORD" and "Sansha" and drone factions | **Warders** and **Tide marchers** (see N8, N9) |
| Actual regions, system names and star map | Our own cluster of 5-8 invented systems |
| Ship design shapes (each empire's look) | Our hull models from WHAT_WE_HAVE (`tiny_ufo`, `hover_mine`, `mech_walker`, `satellite`, `station_ring`) |
| Music, soundtrack, loading art | Our own music loops |
| Story and lore of the universe | Not used |

Not-allowed list for a building agent: real ship names, real ore names, empire names, faction names, system and region names, music, art, the exact skill list, the exact module list.

## 8. Match against what we already have

**Base it would run on**: the walking sim with the flight mover's `spacecraft`, the orbit camera, walking sim combat with guns, `energy-shield`, `docking` and `hyperspace-jump` (extras_f), the pack wallet with shops, market prices and trade routes, the quests base, conversations and factions. There is no order-driven flight, no enemy pilots in space and no player-run economy. (Rescored 30 Nov 2026: the old note said there was no vehicle, flight or orbit camera.)

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Orbit camera | orbit camera (walking sim, mouse turns, pushed in by walls); cursor camera zoom | 60 | Orbit round the ship; add zoom |
| M2 Click-command flight (approach, orbit, keep range) | flight mover `spacecraft`; cursor click-to-move with A* (ground) | 30 | Orders (approach, orbit, keep range) steering the spacecraft |
| M3 Warp to a place | `hyperspace-jump`: hold 2 s, jump to the next target | 60 | Align time, then jump to a picked place in the system |
| M4 Gates and docking | `docking`; level chain; `fast-travel` points | 50 | Gate = jump to the next system's level; docking radius at stations |
| M5 Shield/armour/hull layers | `energy-shield` before health; combat health; armour points (sandbox) | 55 | Shield, armour and hull as three pools |
| M6 Four damage kinds and resists | `damage-types-resist` (extras_a, logic only) | 25 | Wire four kinds and per-layer resists |
| M7 Turrets with range falloff and tracking | guns base (hitscan kinds, spread, range) | 40 | Hit chance by range and crossing speed |
| M8 Missiles and drones | guns projectiles; `summons` into the squad | 35 | Seeking missiles; drones as summoned allies |
| M9 Capacitor | stamina meter with `Stance::spend`; `magic-spells` mana bar | 45 | One energy meter every module spends |
| M10 Target lock and overview | lock-on camera; cursor picking of creatures | 40 | Lock list and an overview table widget |
| M11 Electronic warfare / tackle | `jamming` (extras_d); slow and stun status effects | 45 | Scramble = stun the warp; web = slow |
| M12 Fitting slots and CPU/power | `equipment` slots (gear through character build); `vehicle-building` | 25 | Slots with grid and CPU costs |
| M13 Security bands and police response | wanted stars and police (roads base) | 35 | Security number sets the police delay |
| M14 Wanted timers and personal standing | `karma` score; `factions` standing | 45 | Standing -10..+10 and timers as flags |
| M15 Sentry guns | ranged creature in walking sim combat, `turret` model | 50 | Static ranged kind that targets the wanted |
| M16 Capsule and clone | `death and the bundle` | 35 | Drop cargo, respawn at station |
| M17 Real-time skill training | character build levels and skills; `offline-progress` | 25 | A real-time skill queue on the clock |
| M18 Mining with cycle times | `mining`, hold fills (inventory 36 slots) | 40 | Cycle timer on asteroid; ore hold by volume |
| M19 Ore by security, belts that deplete | `blocks.json` ores in depth bands | 40 | Ore table by system security band |
| M20 Refining and building ships | factory machines with recipes (`factory-belts`) | 45 | Refinery and shipyard as machines |
| M21 Market buy/sell, fees, tax | `market-prices`; pack shops; `trade-routes` | 60 | Buy and sell orders with fees |
| M22 Missions and agents | quests and missions base; conversations | 65 | Agent gives quests by level |
| M23 Loyalty points and standings | `factions` standing | 45 | Loyalty points as a second wallet resource |
| M24 Corporation, tax, war | none | 5 | AI houses |
| M25 Persistent world | `sandbox save` | 40 | Save ships, wealth, houses |
| M26 Cursor UI windows | HUD widgets; screen mode panels; economy panel | 50 | Market and fitting windows as panels |
| M27 Galaxy map | `overworld-map` node graph; map screen | 45 | Gate graph of the cluster |
| M28 Walk/jump | `walking` | 80 | Only inside stations |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Miner AI | sandbox bot mine loop | 35 | A goal loop for mining; needs ships |
| A2 Trader AI | `trade-routes` (the auto-player hauls) | 40 | Trader bot on the route table |
| A3 Mission-runner AI | quests base (the auto-player follows objectives) | 35 | Mission-runner goal loop |
| A4 Gate-camping gang | shooter bot brain teams | 35 | Gate-camp team with a scramble first |
| A5 Ganker AI | none | 5 | Targeting by cargo value |
| A6 Roamer squad | none | 5 | Group roaming |
| A7 Fleet roles and leader | squad allies with orders | 15 | Leader calls a target |
| A8 Scout and shared map | none | 0 | Shared sighting list |
| A9 House AI with war | none | 0 | Economic AI; new |
| A10 Friend and foe table | `factions` friends and foes | 50 | House relation table |
| A11 Stall keeper AI | `market-prices` | 20 | Order book |
| A12 Wright AI | factory machines | 25 | Production AI |
| N1 Belt rats | `hostile` crab-like creature | 60 | Groups of 3-6; add orbit move in space; data change plus flight |
| N2 Cruiser rats with slow | `data attacks` | 40 | Add slow effect |
| N3 Battleship rats | `boss` code | 40 | Boss walk plus volleys; heavy health |
| N4 Officer rats | `spawning` | 50 | Rare spawn table |
| N5 Mission waves | enemy waves and director; triggers | 60 | Mission pocket waves as data |
| N6 Drone swarms | `wasp_swarm` flyer | 40 | Flyer group; flight in space |
| N7 Ancient guards | `turret`, `ranged` | 35 | Wake on entry, drain meter |
| N8 Incursion waves | wave director with timers | 40 | Timed raid event |
| N9 Police AI | wanted level police | 45 | Spawn at crime, kill the wanted |
| N10 Agent clerks | conversations base, `h_civilian` | 60 | Clerk with a mission list |
| N11 Pawn broker | pack shops with prices | 75 | Fixed price list |
| N12 Hidden sites | `scanner-pulse` (logic only); realms gateways | 30 | Scan reveals a pocket |
| N13 Structure defence with timer | boss phases with parts | 20 | Two-stage health with a timer |
| N14 Capsule | none | 5 | New small flier |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Persistent galaxy graph | `overworld-map` node graph | 30 | Fixed cluster as nodes |
| F2 Security bands | `biomes` temperature/moisture | 25 | Danger tied to distance |
| F3 System instance with belts, planets, station | `fixed level` | 40 | Level record; add instance of rocks |
| F4 Ship classes (small to capital) | `creatures.json` sizes | 5 | Hull classes; new models |
| F5 Free-to-play limit tier | none | 0 | Not needed |
| F6 Skill-gated hulls | `tools` tiers | 30 | Gate item by skill number |
| F7 Insurance | pack wallet | 10 | Refund on loss |
| F8 Wormhole pockets | `realms` | 30 | Gateway that closes |
| F9 Sound and music | `sound` (54 ids) | 60 | Some ids reusable; space ambience missing |
| F10 Achievements | `achievements.cpp`, a record's own list | 80 | Data |
| F11 Stream events | `events the stream hears` | 80 | died, win, boss_down mapping |
| F12 Station interior | fixed level, props, conversations | 60 | Walkable station room |

| F13 Unit 1: starter system (station, belt, gate) | fixed level, flight mover, `docking`, `asteroid_chunk` and `station_ring` models | 40 | One fixed space level with a station and a belt |

Counts: mechanics 28 + AI things 26 + features 13 = 67 rows. At 80 or more: 3 (M28, F10, F11) of 67 (4%).

## 9. To build (everything under 80)

**Code**
1. Space flight vehicle with click-command orders and orbit camera (lifts M1, M2, M3, N1, N6, A1-A8; essential for the game).
2. Layered health, capacitor, lock and weapon hit chance (M5-M12, N1-N3).
3. Market with price orders, wallet, fees (M21, A2, A11, A12, N11).
4. Per-system security number driving police, wanted timers and standing (M13-M15, N9).
5. Agent missions, triggers and waves (M22, N5, N8, N12).
6. House AI and war logic (M24, A9, A10); roaming group AI (A4-A7).
7. Real-time skill queue and ship fitting (M12, M17, F6).
8. Galaxy cluster and map (F1, F2, M27).

**Model / art**
- Hull kinds: miner barge, hauler barge, frigate-class, cruiser-class, battleship-class, pod, gate, station: all new except `tiny_ufo`, `hover_mine`, `mech_walker`, `satellite`, `station_ring`.
- picture wanted: a star system with belt, planets and a gate in PS1 style.
- picture wanted: the overview list and a market window at 276 x 191.

## 10. Not verified

- Looked up: Wikipedia (release 2003, security bands, queue size, war rules summary, 7,805 vs 5,000+2,500 systems conflict); EVE University wiki pages for skills, security status, mining, missions, market and war declarations.
- From memory: all ship, module, warp, align, lock-range and tackle-range numbers, the capacitor and resist rules, damage-kind count, capsule rules, insurance, build times, session lengths, rat spawn numbers (several marked "(memory)").
- Read in our project: only WHAT_WE_HAVE.md.
- Edition: the live game, current rules; free-tier details change.
- Doubts: rat names and the incursion faction are the game's trademark behaviours; the mechanic (raid waves) is kept, names changed; owner to decide.
- Page text that spoke to automated readers: none seen.
- Deepen pass 30 Nov 2026: one web search (EVE University wiki pages in the summary: the current tutorial, five career agents in one station). New "(memory)" facts: tutorial 30-60 minutes, 3-5 hours for the careers, hours per band, 1-3 hours a pocket trip. Added the units table, unit 1 line, Win line and must-complete list, bracket words on section 2 names (10 marked new mechanic), row F13. Rescored 40 stale section 8 rows (orbit camera, flight mover, hyperspace jump, docking, energy shield, guns, jamming, karma, factions, quests, market prices, trade routes, waves, conversations, factory, achievements): 3% -> 4% at 80+ (most rows rose but stay under 80).
