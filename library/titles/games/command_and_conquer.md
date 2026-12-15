# Breakdown: Command & Conquer (1995, single-player campaigns and skirmish against AI; the first game, "Tiberian Dawn")

Facts come from the game's published source code on GitHub (unit, structure and infantry tables: cost, hit points, sight, power), an encyclopedia page and search listings; Fandom, StrategyWiki and similar wikis refused or were not tried, so wiki-only facts are marked "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`. The source tables give speed and weapon only as named constants, so speeds are described as ratios, and weapon damage figures are from memory. Opponents are AI in every mode that matters to us; the original's network play is out of scope.

## 1. Core idea

A real-time strategy game seen from above. You start with one deployable builder vehicle, set up a base (power, resource drop-off, unit factories), send harvesters to collect the one resource (a spreading crystal), spend the credits on soldiers, vehicles and defences, then pick a group with the mouse and send it to destroy the enemy's units and buildings. The computer opponent does the same and attacks in waves. Each mission is a scenario with its own start, goal and fixed forces. What cannot be removed: mouse selection and orders, base building on a build grid, a single harvested resource that funds everything, power that gates production, a tech tree opened by buildings, two sides that play differently, fog of war (shroud), and an enemy AI that builds, harvests and attacks.

## 2. Mechanics

**Camera and view**
1. **Top-down tilted map view**: a scrolling battlefield (screen edge scrolling, map bounds, no rotation, no zoom); a fixed side panel with a radar map, the build menus and the credit counter (memory for layout).
2. **Fog of war (shroud)**: unseen ground is black; each unit and building has a sight radius in cells (verified from source: infantry 1-2, vehicles 2-5, a radar building 10); explored ground stays visible but enemies on it show only while in sight (memory).
3. **Radar map**: a small live overview that works only while a radar building stands and the base has power (memory).

**Movement and control**
4. **Point-and-click selection (unit selection)**: click or drag a box to select units, right or left click on ground to move, on an enemy to attack, hold a key to force-fire or guard (memory for the key set); groups can be saved to number keys (memory).
5. **Path finding on a cell grid**: each unit finds its own way round walls, water and buildings; infantry may share a cell, vehicles may not; speed classes differ (slow infantry, medium tanks, fast bikes, slow mammoth; verified as classes only).
6. **Terrain (new mechanic)**: open ground, roads (faster, memory), trees and rocks (block vehicles), cliffs and water (block land units except boats and hovercraft), crystal fields that grow and spread (memory).
7. **Transport (new mechanic)**: a carrier vehicle holds up to five infantry (memory); a landing craft carries units over water (verified as a vehicle: cost 300, 400 health).

**Combat**
8. **Weapon kinds and armour classes**: each weapon has a damage and a range; each target has an armour class (none, wood, aluminium, steel, concrete verified as names), and damage is scaled by class (memory for the table).
9. **Infantry versus vehicles (new mechanic)**: infantry can be crushed by tanks driven over them (memory); flamers and chemical sprayers beat infantry, rockets beat vehicles, tanks beat most (memory).
10. **Projectiles and splash**: shells and rockets travel and explode with area damage; bullets are near-instant (memory).
11. **Veterancy (new mechanic)**: none in this game (memory).
12. **Auto-targeting and guard (new mechanic)**: an idle unit attacks any enemy that comes into range, a hold-fire option stops it (memory).
13. **Engineers capture (new mechanic)**: an engineer (cost 500, 25 health, verified) walks into an enemy building and takes it over, or into a damaged friendly one to repair it fully (memory for the repair rule).
14. **Sell and repair (new mechanic)**: a building can be sold for part of its price; a repair wrench restores health for credits over time (memory for the rates); vehicles are repaired at a repair pad.
15. **Air units and naval (new mechanic)**: a gunship / transport helicopter class from a helipad (memory); a gunboat (cost 300, 700 health, verified) in naval missions.
16. **Superweapons (new mechanic)**: one per side, charged over several minutes after its building is made: an orbital beam for one side, a nuclear missile for the other (memory for times).

**Resources and base building**
17. **One resource, harvested (resources)**: a harvester (cost 1400, 600 health, verified) drives to crystal, loads, returns to a refinery and is paid in credits; one refinery comes with the first harvester (memory); crystal regrows slowly (memory).
18. **Credits and storage (economy)**: a counter ticks up or down as you spend (spending is gradual while building, memory); silos (cost 150, 150 health, verified) raise the storage cap, since a refinery has only a small store (verified by the encyclopedia page).
19. **Mobile builder deploys into a construction yard (base building)** (the builder vehicle costs 5000, 600 health; the yard 5000, 400 health, verified) on open flat ground.
20. **Build menus and production queues**: one item at a time per category; progress bar; "ready" structures are placed by hand on a ghost outline; units pop out of their factory (memory for the one-at-a-time rule).
21. **Build adjacency (grid building)**: new structures must touch existing ones (verified by the encyclopedia page: "close together").
22. **Power (new mechanic)**: structures produce or drain power (verified: power plant +100, advanced plant +200, refinery drain 40, barracks 20, weapons factory 30, turret 20, obelisk-class defence 150, radar 40). Low power slows production, shuts defences and radar (verified for production, defences and damage by the encyclopedia page; the rates are from memory).
23. **Tech tree**: buildings unlock units and buildings (a radar unlocks bigger vehicles, memory); about fifty units and structures in all (verified by the encyclopedia page).
24. **Side differences (factions)**: one side heavy and slow, the other fast, cheap and sneaky (verified by the encyclopedia page).
25. **Defences and walls (base defence)**: turret, guard tower, advanced tower, anti-air site, laser-style tower and walls (costs verified: turret 250 to 600 by version, guard tower 500, advanced tower 1000, SAM site 750, obelisk-class 1500).
26. **Scenario rules (scripted triggers, missions)**: each mission has a map, a start force, an objective (destroy all, destroy a structure, reach a place, rescue, protect), pre-placed enemy buildings and units, a time or none; the briefing is a video or text screen (memory).

**World rules and saving**
27. **Crates and civilians (new mechanic)**: map crates give credits, a unit, a reveal (memory); civilians wander and are harmed by splash (verified: civilian health 5-50).
28. **Wild animals (new mechanic)**: dinosaurs appear in a few missions as hostile neutral monsters (verified in the source tables: velociraptor 180 health, Triceratops and Stegosaurus 600-700, rex 750).
29. **Save and load**: save anywhere to a slot; a mission is replayable (memory).
30. **Win and lose (new mechanic)**: lose when every unit and the base are gone, win when the objective is met (memory); an end-of-mission score screen with kills and losses, time and credits (memory).
31. **Difficulty**: handicaps on the enemy's income, build speed and aggression, and a few starting units (memory).
32. **Sound (new mechanic)**: a loud, voiced "unit acknowledged" reply on every order, an announcer for events ("base under attack", "construction complete", "low power") (memory).

Out of scope: four-player network play, the sequel's extra units, the expansion's mission packs.

## 3. Themes and features

- **Tone**: near-future military war over a crystal that poisons land; a news-style briefing between missions (original uses live-action video; we use drawn text screens).
- **Two sides**: an orderly alliance with heavy kit and a cult-like insurgency with fast, cheap kit. We would use two invented sides with the same heavy-versus-fast split.
- **Modes**: two single-player campaigns, one per side, and a skirmish against the computer on any map (the game itself has up to four human players on a link; AI replaces them).
- **Look**: low-resolution sprite units on a flat terrain map; ours are PS1 models on a tilted camera.
- **Console ports** add an extra mission set each (verified by the encyclopedia page: fifteen "covert" missions and six special ones on the PlayStation version).

## 4. Level layout and count

**Count**: sources disagree (see section 10). The encyclopedia and a walkthrough listing give a campaign of up to 15 missions for one side and 13 for the other, with some missions offering a choice of next map (verified by the walkthrough listing; the encyclopedia says some missions let you choose); another listing says 25 missions in the base game, and 15 more in the expansion (7 + 8). Plus a few secret and bonus missions on console.

**Layout style and rules (style only, no copy of any map):**
- **Scenario maps**: a square map of 64 x 64 cells in the original (memory), larger in later ones; the player's start in one corner or edge, the enemy's base in the far part, with crystal fields near the start and a second field deeper.
- **Mission types**: build up and destroy; a small commando raid with a fixed squad and no building; rescue or escort; capture a building with an engineer; defend against waves; reach a point; a final base assault (memory).
- **Pacing**: first missions have no enemy base, only a few units; by mid-campaign the enemy has a full base and defences; the end missions have heavy defences and a superweapon (memory).
- **Progression gates**: finish a mission to open the next; some offer two next maps; the tech available grows by mission (verified by the encyclopedia page: advanced units come from tech buildings; the per-mission unlock list is memory).
- **Run length**: 15-40 minutes per mission (memory); one campaign 6-10 hours (memory).

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Heavy side, mission 1: a beach landing on a sea shore with a fixed squad and no base | small map, a strip of coast (memory) | about 5-10 minutes (memory) | Select and order, rifle and grenade infantry, clear the area of a few enemy soldiers; no building |
| 2 | Missions 2-4 of either side: coast, village and farmland maps | 64 x 64 cells or less (memory) | about 10-20 minutes each (memory) | The builder vehicle and base, harvesting, power, first tanks; the fast side's first mission is a raid on a village target (search summary) |
| 3 | Mid-campaign missions (about 5-9): forest, river and hill maps with a full enemy base | about 64 x 64 cells (memory) | about 20-30 minutes each (memory) | Enemy bases and defences, engineers, the one-soldier raid, map choice between two next missions |
| 4 | Late missions (about 10-15 / 10-13): large fortified maps | up to the largest maps (memory) | about 30-40 minutes each (memory) | Heavy units, advanced defences, superweapons, final base assault |
| 5 | Skirmish (any time, after the campaign menus) | any map | about 20-40 minutes (memory) | One or more AI commanders with full bases |

**Unit 1 for our build**: unit 1, a shore and beach map about 40 x 40 m with a squad of about 8 foot soldiers and a few defenders to clear; about 5-10 minutes (memory).

**Scaled for our TV game (suggestion)**: 2 sides x 6 missions, plus one skirmish map; each mission 5-12 minutes (the stream is watched, so shorter) with 1-2 enemies.

picture wanted: a mission-map sketch (start corner, crystal fields, enemy base, choke points) in our own style, for the map-building agent.

## 5. Everything with AI

Health and cost are from the game source (verified); behaviour and damage are from memory. Our health scale: 20 for the sandbox player; unit health can use the original numbers divided by 10 for display, ratios kept. All opponents and allies are AI-driven; the player is the only human.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Rifle infantry | Cost 100, 50 health, slow, sight 1; short-range rifle; cheap mass unit; auto-fires at what comes near | **Pebble goblin** [`goblin`]: a small goblin with a sling; same stats |
| E2 | Grenade infantry | Cost 160, 50 health, slightly faster than rifle, sight 1; lobbed shell with splash; weak up close (memory) | **Gourd tosser** [`imp`, retinted]: a small imp that lobs a splashing gourd |
| E3 | Rocket infantry | Cost 300, 25 health, sight 2; long-range rocket, strong against vehicles, weak against infantry (memory) | **Dart gnome** [`goblin`, tall hat, new tint]: a goblin with a long dart tube |
| E4 | Flame infantry | Cost 200, 70 health; short-range burning cone; kills clustered infantry and buildings (memory) | **Ember imp** [`fire_sprite`]: a small floating flame that burns what is close |
| E5 | Chemical infantry | Cost 300, 70 health; spray that hurts infantry heavily and leaves a short poison cloud (memory) | **Spore sprayer** [`spore_puff`]: a puffball that spits a choking cloud |
| E6 | Engineer | Cost 500, 25 health, sight 2; no weapon; captures an enemy building or repairs a friendly one; vanishes on use | **Rope crew** [`h_builder`]: a builder in a hard hat that takes over a building by walking in |
| E7 | Elite single soldier (commando) | Cost 1000, 80 health, sight 5; very long rifle range, instantly kills infantry, plants a timed charge on a building (memory) | **Moss ranger** [`h_hunter`]: a one-man raider with a long shot |
| E8 | Civilians and animals-scale neutrals | 5 to 50 health, some armed with a pistol (memory); flee from fights | **Villagers** [`h_civilian`, `h_farmer`] wandering and fleeing |
| E9 | Light tank | Cost 600, 300 health, medium speed, sight 3; fast-firing small shell | **Brass crawler** [`mech_walker`, small, brass]: a mid-sized walker with a short cannon |
| E10 | Medium tank | Cost 800, 400 health, medium speed; bigger shell, steel armour | **Slate crawler** [`mech_walker`, slate]: heavier version |
| E11 | Heavy twin-gun tank | Cost 1500, 600 health, slow, sight 4; two barrels plus a splash rocket (memory); biggest ground unit | **Rampart engine** [`stone_golem`, scaled up]: a huge walker with two guns |
| E12 | Flame vehicle | Cost 800, 300 health, sight 4; flame cone on a hull | **Kiln crawler** [`shadow_hound`, orange glow]: a burning cart |
| E13 | Stealth vehicle | Cost 900, 110 health, sight 4; invisible until it fires, weak armour; medium-fast | **Glass crawler** [`wheel_sentry`, see-through tint]: shimmering sentry; needs the see-through look |
| E14 | Rocket artillery and long guns | Artillery cost 450, 75 health, slow, sight 4 (verified); very long range, ground-only, must be guarded | **Rock hurler** [`cannon` prop on wheels, `cart`]: a siege cart |
| E15 | Scout wheeled vehicles | Jeep 400 / 150 health, buggy 300 / 140 (verified), sight 2, fast, machine gun; bike 500 / 160, fastest with rockets | **Racer carts** [`go_kart`, `motorbike`]: quick scouts |
| E16 | Troop carrier | Cost 700, 200 health, sight 4; machine gun; carries five infantry | **Hauler wagon** [`hay_wagon`, armoured]: carries five foot soldiers |
| E17 | Harvester | Cost 1400, 600 health, slow, sight 2; no gun; auto-loops field to refinery; the enemy AI targets it first (memory); one is free with the refinery (memory) | **Ore wagon** [`cart` with a scoop, `truck_pickup` fallback]: a self-driving wagon that gathers crystals |
| E18 | Builder vehicle | Cost 5000, 600 health, sight 2; no gun; deploys into the base centre; losing it with no yard means defeat | **Camp wagon** [`van_delivery`]: unfolds into the base hall |
| E19 | Aircraft | Helicopters (memory): a gunship and a transport; need a helipad; gunship strong against ground, weak against air defence | **Kite drone** [`security_drone`, `tiny_ufo`]: a hovering gunship and a hovering transport |
| E20 | Boat and hovercraft | Gunboat cost 300, 700 health, sight 5, slow; landing craft 300, 400 health, carries a squad (verified) | **Barge** [`boat_small`]; **Skimmer** [`tiny_ufo`, flat] |
| E21 | Hostile dinosaurs (map neutrals) | Raptor 180 health fast, stegosaurus 600, triceratops 700, rex 750 (verified), sight 5; attack anything in range; no owner | **Wilds beasts**: raptor to [`sewer_gator`] (fast small), 600/700 to [`armoured_ogre`]-sized [`boar`], rex to [`wyrm`] |
| E22 | Base defences | Turret 250-600 cost, 200 health, sight 5; guard tower 500, 200 health; advanced tower 1000, 300 health; laser pillar 1500, 200 health, drains 150 power and stops when power is low (verified); anti-air site 750, 200 health | **Spike pot** [`turret`]; **Watch post** [`watchtower`]; **Lamp spire** [`street_lamp` with a beam]; **Kite catcher** [`hanging_cage`]: static guns with the same health and cost |
| E23 | Structures as targets | Yard 400, power plant 200-300, refinery 450, barracks 400, factory 200-500, radar 500, silo 150 health (verified); each has health to destroy, a sight radius, and a power rate; sold for part cost | **Camp buildings** [`house_small`, `barn`, `silo`, `blacksmith_forge`, `gate_tower`]: recolour per side; a building catalogue per kind |
| E24 | Enemy AI commander (the skirmish and mission opponent) | Builds in a fixed order (power, refinery, barracks, factory, defences), keeps harvesters going, builds a queue of units, gathers a group and attacks the nearest or weakest target in waves, rebuilds lost buildings and re-targets harvesters; difficulty changes income, speed and wave size (memory) | New **behaviour script** (no model): an economy and build planner plus an attack-wave sender |
| E25 | Scripted mission AI | Triggers on timers, on a unit entering a region, on a building being destroyed; reinforcements arrive from an edge by transport (memory) | **Event table per mission**: timers, regions, spawn teams |
| E26 | Allies (a few missions give you friendly units, or an ally base) | AI units that follow a simple attack or guard script (memory) | Same as E24 with a friendly flag |

Each replacement keeps cost, health, sight and speed class from section 5; the original's unit silhouettes (box tanks, the twin-barrel heavy, the cloaked tank) are the trademark look, so each one is redone as a creature-like walker or cart, not a tank.

**Players in multiplayer**: the other players are AI. A skirmish bot must play a round: open with the build order of E24, send one harvester per refinery, scout with a fast unit, keep 8-12 units at home, attack at a timer with a group that grows each wave, retreat when a group's health falls under 40%, rebuild defences when hit, and use its superweapon as soon as it is charged.

## 6. Goals and achievements

- **Goal**: win each mission by meeting its objective, usually destroying the enemy forces or base.
- **Win**: the objective is met. **Lose**: every unit and building you own is gone, or a protected thing dies.

**Unit 1 must-complete** (each one a check can tell is done):
- Select a group of soldiers with a box drag and order them to a point.
- Kill every enemy unit on the beach map (count of enemy units reaches 0).
- Lose fewer than all of the squad (at least one of your units still stands).
- See the mission-won screen and the next mission open.

Achievement kinds (our words):
1. Win the first mission.
2. Win a whole campaign.
3. Win a mission with no loss of units.
4. Win a mission under a short time.
5. Build a base of every structure kind.
6. Harvest a large amount of crystal in one mission.
7. Destroy a whole enemy base without losing a building.
8. Capture an enemy building with an engineer.
9. Use a superweapon to destroy a base.
10. Win a mission with only infantry.
11. Win with one soldier (a raid mission).
12. Sell a building at the last second to deny the enemy.
13. Hold a base through three attack waves.
14. Kill a hostile beast.
15. Keep power positive for a whole mission.
16. Beat a skirmish on the hardest handicap.
17. Win a skirmish with a base of only defences.
18. Lose no harvester in a mission.
19. Repair a building from near zero.
20. Finish both sides' campaigns.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Command & Conquer" and its logo | Our own game name per record (`title`) |
| The two sides, their names, logos, colours (global alliance vs brotherhood cult), leader characters, actors and video briefings | Two invented sides with their own names and short text briefings |
| The crystal resource and its name, its look (green crystal fields) | A different resource: "glowshard fields" re-tinted; item `gem`/`crystal` |
| Every unit and structure name, look and voice (all section 5 rows) | Section 5 replacements |
| The specific campaign missions, maps, briefings, mission order and the story | Our own scenarios from section 4 style only |
| The announcer lines and unit voice replies ("Construction complete") | Our own words, recorded as project sounds |
| The radar panel look, side bar layout and cursor shapes | Our own side bar layout and cursors (HUD) |
| The soundtrack and every music track | `music_walk`/`music_title` or new original loops |
| The superweapon names and looks (orbital beam, nuclear missile) | Our own: "sky lance" and "ember rocket", effects drawn new |
| Console-exclusive missions and the secret mission | Not copied |
| The tiny details that make a single unit recognisable (cloaking tank, engineer capture, commando) | Behaviour kept; look and name changed (flagged section 10) |

**Not-allowed list for a building agent**: no green crystal fields that match the original, no box-hull tanks that match a named model, no cult or alliance names or logos, no live-action briefing, no original voice lines or music, no named hero or villain, no copy of any named map. Report each one to the owner with the replacement and where it lives.

## 8. Match against what we already have

**Base it would run on**: neither base fits well. The block sandbox (`engine/game/sandbox*.cpp`, `creatures.cpp`) has creatures, a HUD, a bot, saving and cursor-driven screens, but is first person with no top view, no unit selection and no orders. The walking sim has fixed levels and a goal but no combat. A real-time strategy game is a third kind of base; WHAT_WE_HAVE says card, board, strategy and point-and-click games "score low everywhere". Scores below are for building it on the sandbox's creature AI and the engine, capped at 50 where only related code exists.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Top-down map view | Cursor camera: pitch, pan with keys or the screen edge, zoom, bounds | 80 | Pitch and bounds per map (rescored from 25) |
| 2 Fog of war | Map base fog (explore, sight, `hide_world`); the RTS base uses side 0's units as eyes | 80 | Sight radius per unit kind (rescored from 5) |
| 3 Radar map | Minimap with creature blips, `Map::dark` (NO SIGNAL) | 70 | Dark unless a radar structure stands and power is positive (rescored from 5) |
| 4 Select and order | Cursor picking: click, shift, box drag; right-click orders the RTS base acts on (attack, gather, move) | 80 | No saved groups yet (rescored from 10) |
| 5 Group path finding | Creature navigation A* on a 0.5 m grid, packs pushed apart | 60 | Formations and vehicle-only cells (rescored from 20) |
| 6 Terrain kinds | smooth world, water, trails | 35 | Add a speed-by-ground and blocked table |
| 7 Transport | none | 5 | Load and unload |
| 8 Weapon kinds and armour classes | one damage number, armour per point | 30 | Damage-by-class table |
| 9 Infantry versus vehicles (crush) | none | 5 | A crush rule |
| 10 Projectiles and splash | creature bolts, `area` attack, boomer blast | 55 | Splash by class; artillery arc |
| 11 Veterancy | none needed | 100 | Not in this game |
| 12 Auto-target and guard | RTS fighters take on foes in sight | 70 | Add a hold-fire and guard order (rescored from 35) |
| 13 Engineer capture | none | 5 | Take-over of a building |
| 14 Sell and repair | Grid build remove with `refund` 0.5 | 40 | Sell a structure for its refund; repair over time is new (rescored from 5) |
| 15 Air and naval | dragon flies; no boats | 10 | Flying units, water movement |
| 16 Superweapons | boss `slam`/`volley` attacks | 15 | A timed area strike |
| 17 Harvest resource | RTS workers gather from `nodes` and carry to the nearest `drop` | 80 | A harvester unit kind with a big carry (rescored from 15) |
| 18 Credits and storage | Economy resources with `cap`; a producer's `cap` adds storage; `Rts::bank` | 80 | Silos as cap producers (rescored from 10) |
| 19 Deploy builder | RTS `start` structures; grid builder places structures | 30 | A unit that turns into the base hall (rescored from 15) |
| 20 Build menus and queues | RTS training queue (Insert), grid build tools with a ghost | 60 | Category menus and build time (rescored from 20) |
| 21 Build adjacency | Grid build fit rules (area, solids, cost) | 50 | Add a touch-owned rule (rescored from 40) |
| 22 Power | Economy producers that make and use a resource (a short input slows it) | 50 | Low-power shutdown of defences and radar (rescored from 0) |
| 23 Tech tree | RTS `research` with cost, time, `needs`, stat adds | 80 | Structure prerequisites as data (rescored from 20) |
| 24 Side differences | per-creature data | 60 | Per-side unit data |
| 25 Defences and walls | Grid build walls and towers; RTS structures are still creatures | 50 | A structure that shoots (rescored from 30) |
| 26 Scenario rules | Triggers (enter zone, timer, spawn, win) and missions (defeat n, protect via `fail`) | 70 | Reinforcements by transport (rescored from 30) |
| 27 Crates and civilians | pickups; villagers | 40 | Random crate effects |
| 28 Wild animals | creatures.json hostile/neutral | 70 | Data only plus spawn near fields |
| 29 Save and load | RTS save/load hooks, save slots with `anywhere` | 60 | Check every unit and structure is kept (rescored from 40) |
| 30 Win and lose, score screen | RTS: a side with no structures is out (loss or win) | 70 | Results screen with kills and time (rescored from 35) |
| 31 Difficulty | `difficulty` damage scale; RTS `ai` numbers | 50 | Income and build-speed handicaps (rescored from 15) |
| 32 Sound and announcer | 54 sound ids, alert sound | 40 | Replies and announcer lines |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Pebble goblin | RTS unit kind (cost, time, damage, range, sight, hp) + `goblin` | 70 | Data; crush rule missing (rescored from 40) |
| E2 Gourd tosser | RTS unit kind + `area` attack + `imp` | 60 | Area shell on unit targets (rescored from 40) |
| E3 Dart gnome | RTS unit kind + `goblin` | 60 | Bonus against vehicles (rescored from 40) |
| E4 Ember imp | `attacks`, `fire_sprite` flyer | 35 | A short cone hit |
| E5 Spore sprayer | `attacks` + `spore_puff` | 35 | Lingering cloud |
| E6 Rope crew (engineer) | villager model | 5 | A capture command |
| E7 Moss ranger | `ranged` hunter | 35 | Plant a charge |
| E8 Villagers | `h_farmer`, villager AI | 55 | Flee on fight |
| E9 Brass crawler | RTS unit kind + `mech_walker` | 70 | Data (rescored from 45) |
| E10 Slate crawler | same | 70 | Data (rescored from 45) |
| E11 Rampart engine | `boss` volley + `stone_golem` | 45 | Two weapons |
| E12 Kiln crawler | `attacks` + `shadow_hound` | 40 | Flame cone |
| E13 Glass crawler | model tint only | 25 | See-through shader |
| E14 Rock hurler | `ranged` | 35 | Artillery arc, ground-only |
| E15 Racer carts | `go_kart`, `motorbike` props only | 15 | Moving vehicle with hitpoints |
| E16 Hauler wagon | none | 10 | Carry five units |
| E17 Ore wagon | RTS worker gather/carry loop | 80 | A worker kind with the wagon model (rescored from 10) |
| E18 Camp wagon | none | 10 | Deploy |
| E19 Kite drone | flyer motion set | 25 | Free-flight movement |
| E20 Barge and skimmer | none | 5 | Water movement |
| E21 Wilds beasts | `hostile` + models | 70 | Data |
| E22 Static defences | `turret` prop | 25 | A shooting building |
| E23 Camp buildings | RTS structures (hp, `trains`, `drop`, cost) | 80 | Models per kind (rescored from 40) |
| E24 AI commander | RTS `ai`: workers, army structure, soldiers, research, attack when `army` ready | 70 | Fixed build order and rebuilding; it does not scout (rescored from 15) |
| E25 Mission events | Triggers: timer, enter, event heard, spawn | 70 | Edge reinforcements (rescored from 5) |
| E26 Allies | RTS `sides` (each AI side thinks) | 50 | An allied side flag (rescored from 30) |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Scenario map editing | level editor, block mode and level mode | 40 | Placement of starts, fields, units |
| F2 Mission chain with choices | `next` chain (walking sim) | 35 | Branch by choice |
| F3 Mission types | Missions (defeat, survive, enter, protect) | 55 | Commando-only and capture missions (rescored from 25) |
| F4 Skirmish mode | RTS sides on a fixed level, AI side | 70 | A skirmish map record (rescored from 10) |
| F5 Two campaigns | prompts | 30 | Two record lists |
| F6 Look and feel | PS1 renderer | 75 | Top view needs a tuned light |
| F7 Side bar and panels | RTS HUD (stock, queue, research), minimap | 50 | A side bar layout (rescored from 35) |
| F8 Music and sound | two loops | 40 | More loops |
| F9 Auto-player | The RTS AI plays side 0 while the auto-player plays | 70 | It must also place structures (rescored from 5) |
| F10 Frame rate with many units | creature cap 12 | 15 | Scale to dozens of units |
| F11 Unit 1 beach landing map | Fixed level with shore and sea, RTS sides, triggers | 60 | A shore map, a fixed squad, a clear-the-area win (needs a no-base mission rule) |

**Counts**: mechanics 32 + AI 26 + features 11 = 69 rows. At 80 or more: 9 (rows 1, 2, 4, 11, 17, 18, 23; E17, E23) of 69 (13%). Row 11 is "not in this game".

## 9. To build (everything under 80)

**Code**
1. **Strategy base extras**: formations, hold and guard orders, crush, unit counts in the dozens (rows 5, 12, 9; E1-E5, E9-E12, E14; F10). The strategy base, cursor and fog now exist; these are what is left.
2. **Base building extras**: deploy the builder, adjacency, power shutdown, build menus with build time, sell and repair, capture (rows 19-22, 14, 13; E6, E18).
3. **Enemy AI commander**: fixed build order, rebuilding and scouting on the RTS base's `ai` (E24, F4, F9).
4. **Radar gated by a structure and power** (row 3).
5. **Scenario system**: reinforcements, branching chain, results screen, no-base missions on triggers and missions (rows 26, 30; E25; F2, F3, F11).
6. **Combat extras**: armour classes, splash, artillery, crush, superweapon, flame cone, cloud, flying and boat movement (rows 8-10, 15, 16; E2, E4, E5, E14, E19, E20).
7. **Transport and carriers** (row 7; E16).
8. **Save, difficulty, announcer** (rows 29, 31, 32).

**Model / art**
1. Retinted existing models listed in section 5.
2. New: ore wagon (a self-driving scoop cart), camp wagon, racer carts, siege cart, hauler wagon, barge, skimmer.
3. See-through tint (E13); a field of glowshards (resource).
4. Side-bar panel art and cursors.
picture wanted: a screen sketch of the side bar with radar, build icons and credit counter, in our style.

## 10. Not verified

- **Looked up**: the game's published source code on GitHub (cost, strength, sight, power and drain for units, infantry and structures; the fetch tool's labels for two vehicle rows looked swapped, so we left those rows out and used behaviour from memory); an encyclopedia page (factions, resource, power rule, base-building rules, console ports, number of players, campaign shape); search listings for mission counts and settings.
- **Conflict**: mission counts disagree between listings (15 and 13 per side, or 21 and 16 in a listing that includes the expansion, or 25 in the base game); we use "up to 15 / 13" with a note. Our own scale does not depend on it.
- **Still from memory (not verified)**: weapon damage, ranges and armour table; unit speeds; harvester load and credit values; fog and radar details; build speeds; superweapon timers; map size 64 x 64; mission types and unlock order; engineer capture and repair rules; the commando's abilities; veterancy absent; voice and announcer lines; difficulty rules; run lengths; the AI's build order and wave behaviour.
- **Read in our project**: `library/titles/WHAT_WE_HAVE.md` and the template only; no code opened.
- **Trademark behaviour for the owner to decide**: cloaked tank, engineer capture, one-man raider, orbital beam and nuclear strike; keep the behaviour, change the look and name.
- **Scale**: Ours is real-time at 60 steps a second, so unit counts (dozens) are a frame-rate risk (F10).
- Deepen pass 30 Nov 2026: one web search (encyclopedia and fan wiki summaries) confirmed the heavy side's first mission is a beach landing to secure the shore and the fast side's first is a raid to kill a village leader. Unit sizes, minutes and the mission grouping are memory. Rescored 34 section 8 rows against WHAT_WE_HAVE's real-time strategy base, cursor picking, cursor camera, fog of war, minimap, economy, grid build, triggers and missions: 1% -> 13%; added F11. Section 9 code lines 1-5 trimmed to what is still missing.
