# Breakdown: Battlefield 1942 (2002, multiplayer team shooter; here the other players are AI)

Facts come from Wikipedia (the game, and its two expansions to tell what is not base game), a developer-written AI introduction from 2003 (PDF, text pulled out roughly), and search summaries of a modding wiki, a DICE AI Q and A and a strategy guide; Fandom, StrategyWiki and GameFAQs pages were refused. Items marked (memory) were not found.
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only. Edition: the base game. The Road to Rome (more maps, two more factions, a bayonet, more vehicles) and Secret Weapons of WWII (jetpacks, rockets) are left out.

## 1. Core idea

Two teams fight over a few flag points on a big open map, on foot and in tanks, jeeps, planes, boats and ships. Holding more flags drains the other team's ticket pool; each respawn costs a ticket; a team with no tickets and no spawn flag loses. You choose one of five kits at each spawn and may hop into any free vehicle seat. What cannot be removed: flag capture that doubles as a spawn point, a ticket count, kits with different jobs, and vehicles anyone can use.

## 2. Mechanics

**View and control**
- **Camera**: first person on foot, switchable to a chase view in vehicles; in a plane the view can be changed (memory for exact options); a map screen shows flags and your team (memory).
- **Infantry movement**: walk, run, crouch, prone (memory: sprint and prone could not be confirmed for this edition; speed numbers also memory).
- **Seats**: a vehicle has a driver and gunner and passenger seats; swapping seats and jumping in or out is free and instant (memory).
- **Parachute**: a pilot can bail out (memory).

**Combat**
- **Kit weapons**: five kits, each with a main weapon and extras (looked up that there are five: Scout, Assault, Anti-Tank, Medic, Engineer; the weapon lists are memory: a sniper rifle for Scout, an automatic rifle for Assault, a rocket launcher for Anti-Tank, medical packs and a rifle for Medic, a wrench and mines for Engineer).
- **Hit model**: bullets are fast projectiles (memory); hit boxes for head and body (memory); no wall-through shots.
- **Health**: infantry have a health bar; the medic drops packs that heal; vehicles have a health bar and an engineer's wrench heals them (memory for numbers).
- **Explosives**: tank shells, bombs and grenades have splash damage; an anti-tank rocket hits vehicles hard (memory for numbers).
- **Vehicle damage**: engines smoke when damaged and the vehicle explodes at zero; crew die with it (memory).
- **Friendly fire**: off by default in standard play (memory).
- **Voice commands**: a player can order bots with a quick chat menu (looked up in a search summary: bots respond to some voice commands, for example to attack a certain control point).

**Objective and ticket rules** (looked up in outline)
- **Conquest**: the default mode; control points are flags that can be captured by standing in the area; a captured flag is a spawn point for the team that holds it.
- **Tickets**: each team starts with a set number; a respawn costs one; the team holding fewer flags loses tickets at a steady rate that grows with the gap; zero tickets means the team can no longer respawn (looked up). One map is cited in a search summary at 200 tickets for one side and 160 for the other (memory: map and edition unsure).
- **Last-flag rule**: a team with no flag and surviving members can still capture one to respawn (looked up).
- **Round end**: when a team is out of tickets and flags, the round ends and the next map loads (memory).
- **Other modes**: capture the flag and a co-op mode against bots exist in the series; whether the base game had them could not be confirmed (memory).

**Vehicles** (looked up in the article as classes)
- Aircraft: fighters and bombers; capital ships, submarines and aircraft carriers; coastal artillery; tanks, armoured personnel carriers, jeeps; anti-aircraft guns and mounted machine guns.
- Vehicle spawns: parked at flags and bases, respawn after a timer when destroyed or abandoned (memory for the timer, about 30 to 60 s).
- Carrier planes take off from a carrier deck and land again (memory).

**World and rules**
- **Terrain**: large open maps, 16 in the base game (a search summary of an archive wiki listed 16; kept as unconfirmed), grouped by theatre: a Pacific set of islands and a European or North African set (looked up in outline).
- **Map size and players**: servers run up to 64 players (memory; one summary says the engine supports 64 bots).
- **Destruction**: some objects can be destroyed (trees, small buildings) (memory).
- **Weather and time**: fixed per map; no cycle (memory).

**Saving and UI**
- **UI**: a corner minimap with flags, a ticket count per team, a health bar and a kit ammo counter, a scoreboard with kills and flags captured (memory).
- **Persistence**: none; a round is the unit (memory).
- **Sound**: engine and gunfire loops, 3D positional, a looping bed of battle noise, no licensed songs in play (memory).

## 3. Themes and features

- A large-scale war shooter with a light arcade feel: you can hop vehicles at will and respawn at once.
- Tone: serious setting, forgiving action; no gore beyond a small blood splash (memory).
- Two sides (Allied and Axis) over several theatres; one match is a single map and a single round.
- Features: kits, vehicles, flags, tickets, a commander-less structure, bots that fill empty places.

## 4. Level layout and count

- Layout style: a big mostly open map with 5-9 flags (memory), a base per side with a main spawn that cannot be captured, vehicle spawns at the bases and some flags, high ground and cover near the flags; air and sea maps differ from ground maps.
- Counts: 16 maps in the base game (search summary; unconfirmed); players up to 64 (memory); flags per map (memory: 3 to 9); expansions add 6 more maps each (Road to Rome: six, looked up).
- Order and gates: no campaign; maps are picked by the server list or rotated; a single-player game cycles them against bots (looked up that single-player is against AI).
- Never copied: any real map layout or any historic battle layout.
- Our version: 6 maps on a smooth ground world (island, desert, plain, river), with 4-7 flags each; invented sides (not real armies).
- Run length: a round is 10-30 minutes (memory).

## 5. Everything with AI

Multiplayer game: bots replace every other player on both teams. A bot is a reactive agent: it senses locally, has no long-term plan, and chooses which of several competing behaviours acts now (looked up in the developer's AI paper). Which behaviours it has depends on what it is operating, so one bot can drive anything (looked up). A strategic layer over the bots gives each area a "temperature" for importance and need of troops and spreads bots between the areas (looked up). Difficulty settings: (memory; possible a skill setting changes aim and reaction).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Assault bot (infantry) | Spawns at a flag; walks to the area the strategic layer gave it; shoots the nearest seen enemy; reloads; takes cover when shot; captures a flag by standing in it; uses a nearby free vehicle if one is within a few metres (memory: 20 m); respawns at once on death. | [`h_soldier`] with a team tint |
| B2 | Scout bot (sniper) | Prefers a high spot near a flag; holds still and fires at a long range (memory: 80 m and up); moves when the area is lost. | [`h_hunter`] |
| B3 | Anti-tank bot | Looks for vehicles first; fires a rocket at tanks in range (memory: 40 m); otherwise like assault. | [`h_marine`] |
| B4 | Medic bot | Follows teammates; drops a health pack at someone below half health (memory); otherwise like assault. | [`h_rookie`] |
| B5 | Engineer bot | Repairs damaged vehicles nearby; lays mines at flags (memory); otherwise like assault. | [`s_worker`] |
| B6 | Ground vehicle driver bot | Drives to the area the strategic layer chose; follows a path map (a bot without a path map cannot move); shoots with the gun when a target is seen; stops at a flag to capture it; abandons a burning vehicle (looked up in outline that bots drive; memory for the rest). | the same bodies as drivers; vehicles: [`truck_pickup`] (jeep), [`car_sports`] (light armour), [`mech_walker`] (heavy tank), [`go_kart`] |
| B7 | Gunner or passenger bot | Takes a free seat in a manned vehicle near it; aims the mounted weapon at the nearest enemy; leaves when the vehicle is lost. | any infantry body in the seat |
| B8 | Fighter pilot bot | Takes off, flies to enemy aircraft or ground targets rather than flags (looked up in a search summary that aircraft bots care less about flags); attacks infantry and vehicles with guns; keeps flying a circuit; crashes sometimes (looked up that bots handle helicopters badly; memory for planes). | [`tiny_ufo`] as a flying craft, with [`h_driver`] as pilot |
| B9 | Bomber pilot bot | Flies to a ground area, drops bombs on a target on one pass, circles back (memory). | [`satellite`] flyer shape (new model preferred: a slow wide-winged craft) |
| B10 | Naval crew bot | Drives a ship along a path to a coastal area; manned guns fire at seen ships and shore targets (memory). | [`boat_small`] with gun crew |
| B11 | Anti-aircraft gun bot | Mans a fixed gun; fires on aircraft in range (memory). | [`turret`] |
| B12 | The strategic layer | Gives each map area a temperature (importance and need) and shares bots between areas; reacts to flag changes; no long-term planning; under heavy load fewer bots are updated each frame (looked up). | New AI controller |
| B13 | Voice-command obedience | A bot can take an order from a human but may ignore it if its own needs weigh more (looked up). | New |
| B14 | Vehicle spawn | A parked vehicle respawns after a time; disappears when abandoned (memory). | New spawner |
| B15 | Flags (control points) | A flag has an owner and a capture state; capturing needs standing inside with no stronger enemy presence (memory); flips the spawn right. | [`checkpoint_flag`] |
| B16 | The human player (teammate or opponent in the original) | Replaced by a bot. | covered by B1-B11 |

## 6. Goals and achievements

- Goal: win the round by draining the other side's tickets. Lose: your side runs out of tickets and flags.
- Achievements (our own words): capture a first flag; capture ten flags; win a first round; win ten rounds; kill ten enemies in a life; ride a vehicle to a flag; destroy a tank with a rocket; shoot down a plane; land a plane safely; capture all flags on a map; win a round without dying; heal five teammates as a medic; repair a vehicle with a wrench; hold a last flag until the end; get a 50-kill round; use all five kits in a game; drive every vehicle type; win on every map; defend a flag against a capture attempt; finish a round in under 10 minutes.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, "Allied" and "Axis" sides, real armies, uniforms and insignia | Two invented sides with their own tints |
| Every real map, battle name and its layout | Our six maps (section 4) |
| Real weapon, tank, plane and ship models and names | Our vehicle models (section 5) and invented weapon names |
| Kit names (Scout, Assault, Anti-Tank, Medic, Engineer) as a set | Generic words may stay but ours: Sniper, Rifleman, Rocketeer, Medic, Repairer |
| Voice lines, quick-chat text, music | Our own |
| The look of the minimap and ticket display | Our HUD |

Not-allowed list for a building agent: no real historic maps; no real vehicle or weapon names or shapes; no original music; no same kit icon art.

## 8. Match against what we already have

Base: the block sandbox for first person, health bars, ranged bolts, area attacks, a bow, creatures with a shared AI and an auto-player; the walking sim for a smooth open ground. Neither supports vehicles, aircraft, teams, kits, flag capture or ticket rules. Creature AI targets only the player and cannot be pointed at another team.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person view | first person | 90 | Already there |
| M2 Infantry walk, run | sandbox walk | 70 | Retune; no prone, crouch |
| M3 Crouch and prone | none | 0 | New |
| M4 Vehicle chase view | third person | 35 | New attach |
| M5 Gun with ammo and reload | bow with arrows | 25 | New firearm |
| M6 Five kits | none | 5 | New |
| M7 Hit points and health pack | hearts, food | 40 | Heal pack new |
| M8 Splash damage | boomer area attack | 40 | New weapon |
| M9 Armour | armour slot | 35 | None in original |
| M10 Control points that spawn | gates, goal | 15 | New capture rule |
| M11 Tickets and round end | none | 5 | New |
| M12 Respawn at flag with kit choice | wake at bed | 30 | Choose spawn |
| M13 Land vehicle driving | none (`rideable` flag only) | 5 | New |
| M14 Aircraft flight | none (dragon flies by AI) | 5 | New |
| M15 Ships | none | 0 | New |
| M16 Mounted guns and seats | none | 5 | New |
| M17 Vehicle damage and repair | none | 5 | New |
| M18 Bots take orders | none | 5 | New |
| M19 Minimap and flags HUD | compass | 10 | New |
| M20 Scoreboard | none | 10 | New |
| M21 Vehicle spawns | none | 10 | New |
| M22 Map rotation | `next` chain | 40 | Loop |
| M23 Destruction | block edits | 30 | Voxel only |
| M24 Sound (guns, engines) | 54 ids, no positional audio | 35 | Add |
| M25 Pause | pause menu | 80 | Reused |
| M26 Parachute and falls | fall damage | 15 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| B1 Assault bot | skeleton archer, zombie; `h_soldier` 91 | 20 | Targets only the player today |
| B2 Sniper bot | ranged creature | 20 | Range tweak |
| B3 Rocket bot | none | 10 | New |
| B4 Medic bot | none | 5 | New |
| B5 Repair bot | none | 5 | New |
| B6 Vehicle driver bot | none | 3 | New |
| B7 Gunner and passenger | none | 3 | New |
| B8 Fighter pilot | dragon (circles, dives) | 15 | Dragon AI is unique |
| B9 Bomber pilot | none | 5 | New |
| B10 Naval crew | none | 2 | New |
| B11 Anti-air gun | `turret` 92 | 30 | Aims and fires bolts |
| B12 Strategic layer | none | 5 | New |
| B13 Voice-command obedience | none | 3 | New |
| B14 Vehicle respawn | spawning every 2 s | 15 | New spawner |
| B15 Flag with owner | `checkpoint_flag` 92 | 30 | Ownership rule new |
| B16 Bot opponents of a team | none | 5 | Team field new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Large open maps | endless smooth world | 45 | Fixed, with flags |
| F2 Six maps in three themes | records | 35 | Hand-built |
| F3 Soldier models | `h_soldier`, `h_marine` | 90 | Reuse |
| F4 Vehicle models | `truck_pickup`, `car_sports`, `mech_walker`, `boat_small` | 55 | Animated and drivable |
| F5 PS1 look | renderer | 100 | Already there |
| F6 Auto-player | sandbox bot | 10 | Team play needed |

Counts: mechanics 26 + AI 16 + features 6 = 48 rows; at 80 or more: 4 of 48 (8%) (M1, M25, F3, F5).

## 9. To build (everything under 80)

**Code**
1. Team and flag system: two teams, flag capture and ownership, spawn choice, tickets and round end, map rotation (M10-M12, M22, B15).
2. Firearm and kit system: ammo, reload, five kits, health pack, splash, rocket, mine (M5-M8, B3-B5).
3. Vehicles: drive, seats, damage, repair, spawns, aircraft and ships (M4, M13-M17, M21, B6-B10, B14).
4. Bot framework: reactive behaviours per vehicle, strategic layer with area importance and spreading, orders (B1-B2, B12-B13, B16).
5. HUD: minimap with flags, ticket bars, scoreboard (M19, M20).
6. Auto-player that plays a team (F6) and a crouch or prone rule (M3).

**Model / art**
- Animated vehicles: light car, heavy tank, boat, two aircraft; mounted gun (F4).
- Weapon models for the five kits; flag with owner colour.
- picture wanted: a 276 x 191 view of an open map with a flag, two bots and a tank in the distance.

## 10. Not verified

- Looked up: Wikipedia (2002 release, Conquest as default, five kits, ticket and flag rules, vehicle classes, expansions' contents, single player is against AI); the 2003 AI paper (reactive agents, per-vehicle behaviours, the strategic layer with area importance, the load limit, the need for path maps); search summaries (64 bots in the engine, bots weaker on foot and better drivers, orders, aircraft bots not caring about flags, one 200 and 160 ticket example, a 16-map list from an archive wiki).
- Still from memory: weapons per kit and their numbers, health values, ticket totals per map, flags per map, player cap in servers, sprint and prone in this edition, friendly fire, vehicle respawn time, map size, bot difficulty settings, sounds, UI, round length, co-op and capture-the-flag modes in the base game.
- Our project: only `WHAT_WE_HAVE.md` read.
- Owner call: none needed; the factions and maps are real history, replaced by invented ones, as listed in section 7.
- A page contained no instructions aimed at us.
