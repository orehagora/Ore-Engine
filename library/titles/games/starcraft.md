# Breakdown: StarCraft (1998, real-time strategy; opponents and allies are AI)

Facts looked up on Blizzard's legacy Classic Battle.net strategy pages (unit tables, damage-size rules, gather amount), Wikipedia (release, campaign, modes) and the Speed Demos Archive knowledge base; anything else is marked "(memory)". Liquipedia, the Fandom wiki and StrategyWiki refused automated reads. Numbers are the Brood War patch (the base game's numbers are the same unless noted; Brood War-only units are marked BW). Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

You command a base from above: workers dig minerals and gas, you spend them on buildings and an army, and you send it to destroy every enemy structure. Three sides play very differently (a cheap swarm that grows from larvae, a versatile human army with lifting buildings and healers, and a slow powerful alien force with shields and a power grid), but all share the same loop: gather, build, scout through fog, fight with counters, expand. It stops being this game without: real-time resource gathering, a supply cap that limits army size, fog of war, selecting and ordering groups of units, three asymmetric sides with counters, and AI opponents that macro and attack. In our version every opponent and ally is AI.

## 2. Mechanics

Camera and view
- **Top-down map view**: a fixed angled view that scrolls with the screen edge, keys or a click on the minimap; no rotation or zoom.
- **Minimap**: a small whole-map view that shows your units and what you have seen, and alerts when something is hit.
- **Fog of war and black mask**: unexplored ground is black; explored ground is dim and shows no units; only the sight radius of your units and buildings shows live enemies. Units on high ground are not seen from below (memory).

Command and control
- **Box select and click select**: drag a box to select a group (limit 12 units at a time, Liquipedia and Team Liquid via search), click one, double-click for all of a kind on screen.
- **Control groups**: ten numbered hotkey groups (memory).
- **Orders**: move, attack-move, patrol, hold position, stop, follow, repair, rally point set at a building; a queue of up to five units per building (memory).
- **Right-click context**: right-click ground moves, enemy attacks, mineral gathers.
- **Pathfinding**: units walk around buildings and terrain with simple routes; units block each other (known to bunch up; an old patch only partly fixed idle response, up to a second to react depending on facing).

Resources and economy
- **Two resources**: minerals (from patches, workers carry 8 a trip) and gas (from a refinery on a geyser).
- **Patch and geyser amounts**: 1500 minerals per patch and 5000 gas per geyser (Liquipedia via search); a geyser collapses to a trickle at the end.
- **Worker saturation**: about 2 workers per patch pays off and a third adds little; only one worker mines a patch at once; three on a refinery is full (forum read; memory for exact curve).
- **Supply**: each unit costs supply (marine 1, siege tank 2, battlecruiser 6, carrier 6, ultralisk 4, zergling 0.5 each); supply comes from depots, pylons and overlords and from main buildings; a hard cap of 200 (Liquipedia via search).
- **Costs**: every unit and building has a mineral and gas price and a build time (examples in section 5).
- **Tech tree**: buildings unlock units and upgrades; a lair, hive, adept tech buildings gate later units.

Races and building rules
- **Human-type building rules**: buildings are built by a worker that stays busy until done; buildings can lift off and fly; add-on buildings.
- **Alien-shield rules**: buildings need a power field from a pylon; units have shields that regenerate and take full damage from all attack types.
- **Swarm rules**: most buildings need creep (spreading ground from hatcheries); workers turn into the building; one larva per hatchery spawns on a timer and morphs into any ground or air unit through an egg (egg: armour 10, 200 health).
- **Morphs and merges**: hydralisks to lurkers (BW), mutalisks to guardians and devourers, two high templar to an archon, two dark templar to a dark archon.

Combat
- **Damage types and sizes**: normal does full damage to every size; concussive does 50% to medium and 25% to large; explosive does 50% to small and 75% to medium; buildings count as large; shields take full damage from everything.
- **Armour**: each point of armour subtracts from each hit; upgrades add a point at a time (minimum one damage per hit, memory).
- **Range and cooldown**: each weapon has a range (marine 4, tank 7 tanked and 12 sieged, reaver 8, carrier 8) and an attack cooldown.
- **Splash and friendly fire**: siege tank shells, reaver scarabs, firebat flame, lurker spines and archon splash hurt friends in the area (memory for which exactly).
- **Air and ground**: some weapons hit only ground, some only air, some both (marine, goliath missile vs ground, wraith strong vs air, scout missile vs air only).
- **Cloak and detection**: cloaked units cannot be shot unless a detector (turret, scanner vessel, observer, overlord with upgrade) sees them.
- **Burrow**: zerg units dig in, hide and stay put; lurkers attack only burrowed.
- **Spells and energy**: casters have an energy bar that regenerates; spells include healing, cloak field, nuke, plague, swarm, storm, recall, stasis, mind control, hallucination, irradiate, lockdown, EMP, parasite, spawn broodling, maelstrom, disruption web (memory for the list).
- **Upgrades**: armour and weapon upgrades in three levels per category at upgrade buildings; unit range and speed upgrades (marine range 4 to 5, dragoon 4 to 6, hydralisk 4 to 5, goliath air 5 to 8).
- **Veterans and experience**: none.
- **Heroes**: campaign-only hero units with fixed strong stats (memory).

World rules
- **Terrain**: open ground, cliffs, ramps (a ramp wall is a main tactic), water or lava that blocks ground, doodads; air units fly over everything.
- **Neutral things**: critters that wander and can be killed, neutral buildings, mineral and geyser nodes, rare map-specific items (memory).
- **Start locations**: 2-8 player maps with a start at each; the main base is near a mineral line.
- **Speeds and game clock**: seven game speeds (a forum frame-time table, via search); which one is usual (memory).
- **Sight**: each unit has a sight radius, buildings too; towers and scans extend it.

Saving and UI
- **Resource panel**: minerals, gas and supply (used / total) top right.
- **Command card**: nine buttons for the selected thing; unit portrait with health and shield bars.
- **Briefings and transmissions**: mission briefing screens and in-mission radio chat (memory).
- **Campaign save and load**: save anywhere in a mission.
- **Chat and replays**: multiplayer chat, replay files.

## 3. Themes and features

- **Space-opera war of three sides**: a future frontier with a human colonial army, a hungry insectoid swarm and an ancient psychic warrior race; gritty, with spoken mission briefings.
- **Campaign**: 30 base missions, 10 per side, in a connected story (Wikipedia read); the expansion adds three more episodes and 7 new units (MobyGames via search: 8 Protoss, 8 Terran, 10 Zerg; Wikipedia: 7 new units).
- **Free-for-all and team melee**: up to eight players; modes: melee, ranked ladder, king of the hill, capture the flag; custom scenarios such as a football game, a hoverbike race and a hunting game.
- **Map editor and AI difficulty**: players set computer AI to easy, medium, hard or insane (read).
- **Mission types**: build-and-destroy, defend a point, escort, rescue, small-squad hero missions, boss-style hero kill, timed survival, capture and hold.
- **Fast-play scenario maps**: tower defence-style and arena maps made by the community (memory).

## 4. Level layout and count

- **Count**: 30 base missions (10 per side); with the expansion 26 more (8 + 8 + 10, MobyGames via search); unlimited melee maps (about 70 shipped, memory).
- **Melee layout style**: a symmetric map for 2-8 players; each start is a main base on high ground with a single ramp, a natural expansion below it, 3-5 further expansion spots; resource nodes: 8 mineral patches and 1-2 geysers per base; lanes between bases are narrow ramps and open centres; islands and air-only paths on some maps.
- **Map sizes**: small 64 x 64 cells to large 256 x 256 cells (memory).
- **Mission layout style**: a pre-built starting base or a small squad; scripted objective chain with triggers (reach, kill, hold, build); a hostile AI base somewhere with defences; hero rescue; map revealed by scripts at points.
- **Pacing**: a melee match runs 10-30 minutes; a mission 15-45 minutes; scouting early, expansion mid, tech fight late.
- **Progression and gates**: each side's campaign is played in order; next mission opens when the last is won; tech buildings are unlocked per mission; the three sides are played in a set order (memory) and a bonus secret mission exists.
- **Win and lose**: destroy every structure of the enemy; lose when all yours fall (memory); campaign objective-based.

## 5. Everything with AI

How the built-in AI plays (read and memory): a script gives it a build order and attack waves; it keeps its economy, builds defences, sends groups when strength is enough, and can fail by sending weak units in long gaps; campaign AIs attack more often and in larger numbers; it does not learn; after patch 1.03/1.04 enemy units notice and chase from farther away. Melee levels easy / medium / hard / insane differ mostly by resource handicap, speed and attack frequency (memory). Allies are AI too: they follow the player's attacks, build their own base and send waves.

Replacements are new units from the three sides below; each side is replaced by a new faction with the same roles and numbers.

Size legend: small / medium / large for the damage-type rule.

### Opponent and ally behaviours

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | AI opponent as a player (any race) | Builds workers up to 2 per patch, houses before supply caps, builds a tech path from a script, scouts rarely, attacks in waves when it has a set army size, rebuilds buildings, calls for help against a base attack; difficulty scales speed. | **Rival commander bot** running the same macro loop; no model (a banner colour). |
| P2 | AI ally | Builds its own base, follows your attack target, sends waves, shares vision, does not give orders. | **Allied commander bot** in team colour. |
| P3 | Neutral critters | Wander in place, ignore the player, give nothing. | **Dust critters** [`bird`, `rat`, `crab`]. |

### Human-type roles (the versatile army)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| T1 | SCV worker (builder, miner, repairer) | 60 HP, 50 minerals, 1 supply, attack 5 range 1; builds, repairs, mines 8 per trip. | **Delver** [`h_builder`, retinted rust and teal]. |
| T2 | Marine (basic ranged infantry) | 40 HP, 50 minerals, 1 supply, damage 6 ground and air, range 4 (5 upgraded); stim pack drains 10 HP for speed (memory). | **Slingshot rookie** [`h_rookie`, helmeted, retinted]. |
| T3 | Firebat (BW) (short-range flame infantry) | 50 HP, armour 1, 16 splash, range 2, cost 50 / 25. | **Cinder sprayer** [`s_chef` retinted, a flame can]. |
| T4 | Medic (BW) (healer) | 60 HP, armour 1, 0 attack, heals nearby bio units for energy, cost 50 / 25. | **Mender** [`h_healer`]. |
| T5 | Ghost (sniper, cloak, nuke caller) | 45 HP, cost 25 / 75, 10 concussive range 7; lockdown, cloak, calls a nuke over a spot that lands after a long delay (memory). | **Shade marksman** [`s_ninja`]. |
| T6 | Vulture (fast hover bike, mine layer) | 80 HP, 75 minerals, 20 concussive range 5, lays 3 spider mines that burrow and explode on contact (memory). | **Skiff scout** [`go_kart` as actor if rigged, else new model: small hover sled with a pod rack]. |
| T7 | Siege tank (two modes) | 150 HP, armour 1, tank mode 30 explosive range 7; sieged 70 splash range 12, cannot move, cost 150 / 100, 2 supply. | **Pot cannon** [`cannon` on `mech_walker` legs, new model: tracked mortar crawler]. |
| T8 | Goliath (walker with anti-air) | 125 HP, armour 1, 12 ground, 20 explosive air, range 5 (air 8 upgraded), 100 / 50. | **Strider** [`robot_guard`]. |
| T9 | Wraith (fast light air fighter, cloak) | 120 HP, 150 / 100, 8 ground and 20 explosive air, range 5, can cloak. | **Gull fighter** [`bat`, large retinted]. |
| T10 | Valkyrie (BW) (anti-air splash flyer) | 200 HP, armour 2, 6 splash explosive air only, range 6, 250 / 125, 3 supply. | **Locust cloud ship** [`wasp_swarm`]. |
| T11 | Battlecruiser (capital ship) | 500 HP, armour 3, 25 ground and air, range 6, 400 / 300, 6 supply; a big yamato-style cannon (memory). | **Brass leviathan** [`mech_walker` x3 on stilts, or new model: big hovering brass whale]. |
| T12 | Dropship (transport) | 150 HP, armour 1, carries 8 small slots, no weapon, 100 / 100, 2 supply. | **Pod lifter** [`hover_mine` enlarged]. |
| T13 | Science vessel (detector, caster) | 200 HP, armour 1, 100 / 225, 2 supply; detects cloak; spells (irradiate, EMP, defensive matrix, memory). | **Lantern eye** [`floating_eye`]. |
| T14 | Missile turret (static anti-air, detector) | 200 HP, 75 minerals, 20 explosive air only, range 7; detects cloak. | **Spike tower** [`turret`]. |
| T15 | Buildings (command base, depot, barracks and others) | Large; can lift off and fly (barracks and bases); add-ons; repaired by workers. | **Camp structures** [`house_small`, `barn`, `silo`, `cargo_container`]. |

### Swarm-type roles (the cheap swarm)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| Z1 | Drone (worker that becomes a building) | 40 HP, 50 minerals, attack 5; mines 8; morphs into a building and is consumed. | **Grub hauler** [`slime`]. |
| Z2 | Zergling (fast melee swarm) | 35 HP, 25 minerals for a pair (0.5 supply), damage 5 at range 1, fast; adrenal upgrade raises attack speed (memory). | **Gristle runner** [`alien_crawler`]. |
| Z3 | Hydralisk (ranged all-rounder) | 80 HP, 75 / 25, 10 explosive ground and air, range 4 (5 upgraded). | **Thorn spitter** [`cactus_creature` retinted]. |
| Z4 | Lurker (BW) (burrowed siege) | 125 HP, armour 1, 200 / 200, 20 splash in a line, range 6, attacks only burrowed. | **Pit sniper** [`sand_worm` front half]. |
| Z5 | Mutalisk (fast air skirmisher) | 120 HP, 100 / 100, 9 attack that bounces to others (memory), range 3, hits ground and air. | **Dart bat** [`bat` with wings, large]. |
| Z6 | Scourge (suicide air missile) | 25 HP, half supply, 110 air damage, range 1, dies on hit; 12 / 38 for a pair. | **Pin darters** [`wasp_swarm` single]. |
| Z7 | Guardian (BW-morph; slow ground siege flyer) | 150 HP, armour 2, 20 ground only, range 8, from mutalisk 150 / 200. | **Stone roc** [`gargoyle`]. |
| Z8 | Devourer (BW; air splash-acid) | 250 HP, armour 2, 25 explosive air only, range 6, 250 / 150. | **Spore leech** [`jellyfish` large]. |
| Z9 | Queen (caster and scout) | 120 HP, 100 / 100, 2 supply, no attack; parasite, spawn broodling, ensnare slow (memory). | **Hive mother** [`spider_queen`]. |
| Z10 | Defiler (caster) | 80 HP, armour 1, 50 / 150; dark swarm blocks ranged hits, plague hurts, consume. | **Murk weaver** [`ghost` hooded]. |
| Z11 | Ultralisk (heavy) | 400 HP, armour 1 (up 3 with upgrades), damage 20 splash melee, 200 / 200, 4 supply. | **Boulder rhino** [`armoured_ogre`]. |
| Z12 | Overlord (supply and transport flyer) | 200 HP, no attack, 100 minerals, 0 supply cost but gives 8 (Liquipedia via search); can carry and detect with upgrades. | **Gas balloon** [`jellyfish` pale]. |
| Z13 | Infested Terran (suicide bomber, campaign) | 60 HP, 500 explosive splash on suicide, range 1. | **Boom grub** [`spore_puff`]. |
| Z14 | Broodling, Larva, Egg | Broodling 30 HP, damage 4, range 1, no cost; larva 25 HP armour 10; egg 200 HP armour 10, hatches after a timer. | **Small spawn** [`rat`, `slime` mini]. |
| Z15 | Sunken and spore colonies (static) | Sunken 300 HP armour 2, 40 explosive ground range 7, 175 minerals; spore 400 HP, 15 air, range 7; made from a drone. | **Tooth pit** and **Stalk pod** [`carnivorous_plant`, `snapping_clam`]. |

### Alien-shield roles (the slow powerful side)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| R1 | Probe (worker) | 20 HP + 20 shield, 50 minerals, attack 5; builds, mines 8; warps in buildings. | **Wisp hauler** [`fire_sprite` retinted]. |
| R2 | Zealot (melee, double hit) | 100 HP + 60 shield, armour 1, 100 minerals, 2 supply, 16 (two blows of 8) at range 1. | **Plate bruiser** [`knight_enemy`]. |
| R3 | Dragoon (ranged walker) | 100 + 80, armour 1, 125 / 50, 20 explosive ground and air, range 4 (6 upgraded). | **Wheel archer** [`wheel_sentry`]. |
| R4 | High templar (caster) | 40 + 40, 50 / 150, storm area damage, hallucination, merges into an archon. | **Thunder priest** [`s_wizard`]. |
| R5 | Archon (merged heavy) | 10 + 350 shield, 100 / 300 (merge cost), 30 splash, range 2. | **Storm ball** [`ghost` bright] (new model: crackling spark orb). |
| R6 | Dark templar (cloaked melee assassin) | 80 + 40, 125 / 100, 40 melee, permanently cloaked. | **Shade stalker** [`s_ninja` retinted violet]. |
| R7 | Dark archon (BW caster) | 25 + 200, 250 / 200, feedback, mind control, maelstrom. | **Hollow idol** [`idol_head`, enlarged, new model if rigged]. |
| R8 | Reaver (slow siege walker) | 100 + 80, 200 / 100, 100 damage (125 upgraded), range 8, a slow scarab that can miss or blast units behind. | **Slug mortar** [`snapping_clam` on legs]. |
| R9 | Scout (air-superiority flyer) | 150 + 100, 275 / 125, 8 ground, 28 explosive air, range 4. | **Kite hunter** [`tiny_ufo`]. |
| R10 | Corsair (BW anti-air splash flyer) | 100 + 80, armour 1, 150 / 100, 5 splash explosive air, range 5. | **Spine fan** [`hover_mine`]. |
| R11 | Carrier (capital, interceptors) | 300 + 150, armour 4, 350 / 250, 6 supply, 8-interceptor swarm 6 damage each, range 8. | **Mothership drone barge** [`security_drone` swarm and `mech_walker`]. |
| R12 | Arbiter (BW support flyer) | 200 + 150, armour 1, 100 / 350, 10 explosive both, cloaks units near it, recalls, stasis. | **Veil keeper** [`wraith`]. |
| R13 | Observer (cloaked scout, detector) | 40 + 20, 25 / 75, 0 attack. | **Peeper** [`floating_eye` small]. |
| R14 | Shuttle (transport) | 80 + 60, armour 1, 200 minerals, 8 slots, 2 supply. | **Hauler pod** [`boat_small` flying]. |
| R15 | Photon cannon (static) | 100 + 100, 150 minerals, 20 both, range 7, needs pylon power. | **Beam pillar** [`turret`]. |

### Campaign heroes and bosses

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| H1 | Hero units (fixed named characters, tough versions of marine, ghost, zealot, templar, hydralisk and others) | High health and damage, usually must survive; some cast spells; appear in small-squad missions. | **Champions** (palette-swapped A units with boss bars). |
| H2 | Large boss structures and an overmind-like brain (final targets) | Large HP, have no weapon, must be killed; guarded. | **Heart totem** [`idol_head`]. |

## 6. Goals and achievements

Win: destroy all enemy structures (melee) or finish mission goals (campaign). Lose: all your structures destroyed, or a hero or mission target dies.

Achievement kinds:
1. Win a melee match against a hard bot.
2. Win against an insane bot.
3. Win with each of the three sides.
4. Win before ten minutes.
5. Win with no building lost.
6. Own 200 supply.
7. Mine ten thousand minerals in one match.
8. Kill a hundred units in one match.
9. Hold a ramp against a wave.
10. Expand to a third base.
11. Win using only one kind of unit.
12. Finish every campaign mission of one side.
13. Finish all 30 base missions.
14. Finish a mission without losing a hero.
15. Take out a cloaked group with a detector.
16. Use a suicide unit to kill a big one.
17. Win a free-for-all of four.
18. Win a team match with a bot ally.
19. Win on a map you have never seen.
20. Complete a mission under a time limit.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The three sides' names and look (humans, swarm, shielded aliens) | Own three factions: **Caravan Corps** (worker-built camp army), **Brood of Moss** (crawling swarm), **Lantern Order** (glowing constructs); new names in data |
| All unit and building names, icons and voices | Names in rows T, Z, R above; new icons and sounds |
| Story, heroes, the campaign's plot | A short own story; **Champions** named from our own list |
| Mission names and maps | Original missions and generated maps as style only |
| Music, voice, UI skin | Own loops, voices, panel |
| Spell names (plague, storm, stim, lockdown etc.) | Generic words allowed; own names for signature ones |
| The unique morph chains (egg, merge) | Keep the mechanics, own names |

Not-allowed list for a building agent: no unit, building, character or faction names from the original; no map or mission copied; no original sprites, sounds or music; no spoken lines.

## 8. Match against what we already have

**Read first:** no base fits an RTS. There is no top-down map, no unit selection, no command orders, no cursor play outside the sandbox crafting screens, no pathfinding for creatures (they walk straight at a target and get stuck on walls), no economy of workers, no fog of war, no minimap. The only reusable pieces are the PS1 renderer, the data-driven creature traits (health, damage, speed, ranged bolts, windup attacks, teleport, climbing), the spawning pool, boss code (unused), the walking-sim A* bot, models, sounds and the level editor. So almost all rows are low and the whole thing needs a new strategy base.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down view | `cam.offset` straight above (no record uses it) | 25 | Add scroll, edge pan |
| M2 Minimap | none | 0 | New HUD layer |
| M3 Fog of war | none | 0 | Per-cell seen grid |
| M4 Box and click select | cursor stack in the bag screen | 10 | World cursor and picking |
| M5 Control groups | none | 0 | Hotkey table |
| M6 Orders (move, attack-move, patrol, hold) | none | 0 | Order queue |
| M7 Right-click context | none | 0 | |
| M8 Pathfinding for units | `game.cpp _map` A* on 96 x 96 m grid (bot only) | 25 | Reuse for unit groups |
| M9 Two resources and gathering | pickups, mining in the sandbox | 10 | Worker loop to a depot |
| M10 Supply cap | none | 0 | Counter and rule |
| M11 Costs and build times | crafting recipes | 15 | Production queues |
| M12 Tech tree gates | crafting recipe unlocks | 10 | Building prerequisites |
| M13 Worker builds buildings | placing blocks | 15 | Placement with footprint |
| M14 Lift-off buildings | none | 0 | State |
| M15 Power field | none | 0 | Radius check |
| M16 Creep-bound building | none | 0 | Spreading ground |
| M17 Larva and eggs | none | 0 | Timer to unit |
| M18 Morphs and merges | none | 0 | Unit swap |
| M19 Damage types and sizes | armour percent only | 15 | Table of multipliers |
| M20 Armour per point | armour 5-16 points, 4% each | 25 | Switch to flat subtraction |
| M21 Range and cooldown | melee 0.45 s, ranged `reload` | 40 | Per-unit values |
| M22 Splash and friendly fire | `area` attack hits everyone | 45 | Tune |
| M23 Air versus ground | flyers exist (dragon, bats) | 15 | Targeting flags |
| M24 Cloak and detection | none | 0 | Visibility flag |
| M25 Burrow | none | 0 | State |
| M26 Spells and energy | teleport, area attack | 15 | Energy bar and list |
| M27 Upgrades | tool tiers | 10 | Research table |
| M28 Hero units | `boss` entries | 20 | Strong unit data |
| M29 Terrain, ramps, cliffs | smooth ground sheet, level boxes | 20 | Height and cliff tiles |
| M30 Neutral critters | wandering creatures | 55 | Place critters |
| M31 Sight radius per unit | creature notice 16 m | 25 | Per-unit sight |
| M32 Resource panel and command card | HUD bars | 20 | New panels |
| M33 Briefings and radio chat | message text | 15 | Panel |
| M34 Save and load mid-mission | sandbox save | 25 | Save unit lists |
| M35 Game speed settings | none | 0 | Time scale |
| M36 Sounds for hits, deaths, alerts | sound ids (hit, die, alert) | 70 | A few new |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 Opponent macro bot | sandbox bot goal loop | 10 | Build-order script |
| P2 Ally bot | tamed pet | 10 | Ally command bot |
| P3 Critters | `bird`, `rat`, `crab` | 60 | Passive wander |
| T1 Worker, builder | `h_builder` model | 15 | Mining job |
| T2 Ranged infantry | ranged creature `skeleton_warrior` | 35 | Data |
| T3 Short flamer | `attacks` area | 30 | Data |
| T4 Healer | tamed healing none; `h_healer` model | 15 | Heal order |
| T5 Sniper and nuke | data `lethal` area | 20 | Cloak and call-down |
| T6 Mine layer | none | 5 | Place mines |
| T7 Siege mode | ranged creature | 20 | Mode switch |
| T8 Anti-air walker | ranged creature | 35 | |
| T9 Air fighter | flyer motion set | 25 | |
| T10 Air splash | ranged creature | 20 | |
| T11 Capital ship | dragon code | 20 | |
| T12 Transport | none | 0 | Load and unload |
| T13 Detector vessel | none | 5 | |
| T14 Static anti-air | `turret` model | 25 | Tower behaviour |
| T15 Buildings | houses, models | 30 | Own as units |
| Z1 Drone | model only | 15 | |
| Z2 Zergling swarm | hostile melee, packs | 55 | |
| Z3 Hydralisk | ranged | 40 | |
| Z4 Lurker | none | 10 | Burrow line |
| Z5 Mutalisk | flyer | 25 | |
| Z6 Scourge | `self_destruct` | 55 | Air target |
| Z7 Guardian | ranged flyer | 25 | |
| Z8 Devourer | none | 15 | |
| Z9 Queen | none | 10 | |
| Z10 Defiler | none | 10 | |
| Z11 Ultralisk | hostile melee | 45 | |
| Z12 Overlord | none | 5 | |
| Z13 Infested Terran | `boomer` blast shape | 50 | |
| Z14 Broodling and eggs | none | 10 | |
| Z15 Static defence | none | 15 | |
| R1 Probe | none | 15 | |
| R2 Zealot | hostile melee | 55 | |
| R3 Dragoon | ranged | 40 | |
| R4 High templar | none | 10 | |
| R5 Archon | area attack | 35 | |
| R6 Dark templar | none | 5 | |
| R7 Dark archon | none | 5 | |
| R8 Reaver | none | 10 | |
| R9 Scout | flyer | 20 | |
| R10 Corsair | none | 10 | |
| R11 Carrier | none | 5 | |
| R12 Arbiter | none | 5 | |
| R13 Observer | none | 5 | |
| R14 Shuttle | none | 0 | |
| R15 Photon cannon | none | 25 | |
| H1 Heroes | `boss` code | 20 | |
| H2 Boss structure | none | 5 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Melee map for 2-8 | level editor, endless world | 15 | Generate symmetric maps |
| F2 Ramp wall main base | none | 10 | Height tiles |
| F3 8 patches and 1-2 geysers per base | none | 5 | Node placement |
| F4 Expansion spots | `notables` in worldgen | 20 | |
| F5 30 campaign missions | level chain `next` | 15 | |
| F6 Mission triggers | none | 0 | Trigger system |
| F7 Pre-built enemy base | none | 0 | |
| F8 Hero squad missions | none | 5 | |
| F9 Skirmish difficulty settings | `tune.json` | 25 | |
| F10 Map editor | level editor | 25 | Add trigger and unit tools |
| F11 Teams and free-for-all | none | 0 | |
| F12 Three factions | creature and prop models | 45 | New data tables |
| F13 Campaign story | none | 0 | |
| F14 Achievements | `achievements.cpp` | 55 | New counters |

Counts: mechanics 36, AI things 50, features 14 = 100 rows. At 80 or more: 0 of 100 (0%) (best score M36 at 70).

## 9. To build (everything under 80)

Code
1. **Strategy base** (a third game type): top-down scrolling camera, unit selection and orders, world cursor, fog of war and minimap, a unit table with HP, shields, armour, damage type and size, range and cooldown; lifts M1-M8, M19-M24, M31, M35 and all AI rows.
2. **Economy and production**: workers, gather loop, depots, supply, costs, build queues, placement, tech gates, larva and morphs; lifts M9-M18, T1, Z1, R1.
3. **Pathfinding and group movement** for hundreds of units; lifts M8 and every unit row.
4. **Opponent and ally bot** with build-order scripts and attack waves and difficulty levels; lifts P1, P2, F9.
5. **Caster and mode system**: energy, spells, cloak, burrow, siege, transport; lifts M24-M26, T4-T7, T12, T13, Z4, Z9, Z10, R4-R7, R12-R14.
6. **Mission triggers and campaign shell**: objectives, scripted events, briefings; lifts F5-F8, F13, M33.
7. **Map generator and editor tools**: symmetric maps, ramps, nodes, start spots; lifts F1-F4, F10.

Model / art
- About 45 unit and building models; most unit rows can be retinted from existing creature and people models (see replacement columns); new models: tank crawler, skiff scout, storm ball, hollow idol, brass leviathan, hauler pod.
- Terrain tiles for cliffs and ramps; picture wanted: a symmetric melee map top view with ramps and resource nodes.
- Unit portraits and command-card icons; picture wanted: the 3x3 command card.

## 10. Not verified

Looked up: Classic Battle.net strategy pages (Terran, Protoss and Zerg unit stats tables; damage-versus-size rules; 8 minerals per trip); Wikipedia pages for the game and the expansion (release, 30 base missions, modes, easy-medium-hard-insane AI, 7 new units); Speed Demos Archive knowledge base (patch notes on AI awareness, idle response); forum search results for worker saturation.
Confirmed in a second pass (web search summaries, two agreeing where noted): supply cap 200 and selection limit 12 (Liquipedia, Team Liquid and a fan wiki); mineral patch 1500 and geyser 5000 (Liquipedia); Overlord supply 8 (Liquipedia and a classic guide); expansion missions 8 / 8 / 10 and 26 in all (MobyGames, one source); seven new units (Wikipedia); seven game speeds (forum table). No value was found wrong.
Still from memory (marked): unit speeds, sight ranges, build times, ten control groups, queue size 5, spell list and costs, map sizes and count (256 x 256 is the large size, small 64 not found), which game speed is usual, AI difficulty details, hero stats, minimum damage rule.
Not read: Liquipedia (403), Fandom wiki (402), StrategyWiki (403), Blizzard resource and supply pages (not found). Zerg table is the Brood War one from a page whose address I found through search; its sunken colony and spore colony values are from there.
Read in the project: only `library/titles/WHAT_WE_HAVE.md`; no code opened.
Flagged for the owner: StarCraft's three-faction identity and the swarm's larva and morph mechanic are the original's trademark; kept as mechanics with new look and names. Section 5 lists 50 behaviour patterns (3 + 15 + 15 + 15 + 2).
