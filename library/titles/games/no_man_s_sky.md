# Breakdown: No Man's Sky (2016, single player; current version after the October 2026 update)

Facts come from Wikipedia, two community-wiki pages (wanted levels; inventory layout reference) and search summaries; items marked (memory) were not found.
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

You are one traveller on foot, in a ship and in a base, in a galaxy built from a 64-bit seed (over 18 quintillion
planets). You gather elements from the ground, craft and refine, keep your suit alive against heat, cold, toxins and
radiation, upgrade suit, tool and ship, trade at stations, and jump to the next system to see what is there. Discovery of
new places and creatures, and the loop of mine, craft, fly, land, is what cannot be removed. Combat with robot guards,
pirates and animals is a pressure on the loop, not the goal.

## 2. Mechanics

**Camera and movement**
- **First and third person**: both exist since the 2018 update; on foot and in the ship.
- **On foot**: walk, sprint (limited by a refilling bar), jump, a jetpack with a fuel bar that refills on the ground (memory: about 2-3 s of thrust), swim and dive underwater with a breath bar.
- **Starship flight**: take off from any planet, pass through atmosphere into space without a load screen; boost, pulse drive between planets, landing anywhere flat; a ship needs launch fuel to take off.
- **Warp**: a hyperdrive needs fuel; pick a star on the galactic map, jump there. Black holes and portals move you far.
- **Exocraft (vehicles)**: wheeled and other ground vehicles added in 2017; summon them at a charging point.

**Combat and danger**
- **Multi-tool**: one tool with a mining beam, a bolt gun, a scan; weapon types and upgrade slots by class (C, B, A, S).
- **Shield and health**: a shield bar that refills, then health; a damage dealer must break shield first.
- **Wanted level (sentinels)**: sentinels react to mining under their eyes, attacking them or their pods, taking contraband; on the ground there are escalating waves: wave 1 (healers and combat drones), wave 2 adds summoners, wave 3 adds a hound, wave 4 many flyers and a large mech, wave 5 about 15 flyers and a huge walker; space has 1 to 5 interceptor waves, the last with a turret-covered freighter (looked up). Hide for 13 s at wave 1 up to 60 s at wave 5 to clear it; finishing wave 5 calms the planet.
- **Space combat**: ship weapons, shields, pirate raids; an emergency warp to escape.
- **Death**: you respawn and may fetch your lost cargo from a grave marker (memory).

**Survival**
- **Life support**: a bar that drains slowly and refills with oxygen-type elements.
- **Hazard protection**: starts working above 50 C or below -20 C, toxicity above 40, radiation above 4; drains on exposure; refills inside shelters, ships and caves, or from batteries (wiki; versions differ).
- **Weather and storms**: extreme weather per planet (heat, cold, toxic rain, radiation, thunder); some are very damaging.
- **Day and night**: rotating sun, night animals and light.
- **Game modes**: Normal, Survival (harsher), Permadeath, Relaxed (2022), Creative; Expeditions (timed guided runs, 2021).

**Resources, crafting, trade**
- **Gathering**: mine minerals and plants with the beam; the ground can be dug into; caves exist.
- **Inventory**: suit general slots and tech slots plus a cargo area; ship, tool, freighter, storage chests and exocraft have their own; stack sizes 9999 for substances, products far smaller (wiki layout reference: suit starts with 24 general-slot layout; tech slots up to 60; cargo up to 120 in recent versions, sources differ); one slot can be bought per station visit; drop pods add slots.
- **Refiner and blueprints**: put raw elements in a refiner for products; blueprints learned from stations, research or salvage unlock crafted parts; technology modules are installed in tech slots.
- **Economy**: units (main money), nanites (upgrade money), quicksilver (cosmetic money); sell at terminals, buy from merchants, discounts by faction standing.
- **Faction standing**: three alien species each have a rating that changes prices and whether their fleets help or attack.
- **Languages**: learn alien words from monoliths and NPCs; read signs and dialogue.
- **Farming and cooking**: grow plants, make food and stat boosts.
- **Creatures**: feed, tame, ride and keep pets; hatch eggs.

**World rules and building**
- **Procedural systems**: a star system has about 2-6 planets, a station and a possible freighter; every thing is generated from the seed (planet biome, creatures, plants, colours).
- **Base building**: place buildings, power them, connect, claim planets; later settlements and several bases; freighters can be customised.
- **Missions**: a main thread (the Atlas path), many side missions, a settlement job board, an expedition each season.
- **Saving**: autosave plus manual; one slot per mode; creatures and discoveries uploaded to a shared catalog (online; dropped for us).

## 3. Themes and features

- Bright, saturated sci-fi planets: lush, desolate, frozen, toxic, radioactive, scorched, exotic, moon, ocean, with strange creatures.
- Tone is calm and lonely, with sudden danger from sentinels or storms.
- Three alien species and their space stations; a shared hub (anomaly).
- Space stations, freighters, trading outposts, ruins, crashed ships, abandoned buildings, monoliths.
- Multiplayer (up to 16 per planet) is excluded here; single player only.
- Updates added bases, freighters, vehicles, expeditions, corvettes (2025) and interstellar trading (October 2026); our target is the base game plus bases and one freighter.

## 4. Level layout and count

No levels; a galaxy. As rules and our counts:
- Galaxy: the original has 255 galaxies of 18 quintillion planets; ours: 3 star systems of 4 planets each (12 planets, each a smooth-ground world from a seed), 1 station per system, 1 freighter in a system.
- A planet is a smooth endless world with biomes, caves, water, props, points of interest (crashed ship, outpost, ruins, monolith, sentinel cache) placed by density, and 1-2 sentinels watching each outpost.
- Planet types: 6 (lush, arid, frozen, toxic, scorched, exotic); each has one hazard (heat, cold, toxin, radiation).
- Ordered gates: starting planet with a broken ship to repair (needs 3 element types) -> launch fuel -> second planet in the same system -> hyperdrive part (from a station trade or salvage) -> next system.
- Pacing: 20 minutes to leave the first planet; 3-5 hours to see all 12 planets; no ending; a main thread of about 8 missions.
- Space is a menu or a short flight scene between planet and station (our scope).

## 5. Everything with AI

Health classes: light dies in 2-4 hits, medium 5-10, heavy 10-20, boss a long bar. "Notices" is how it finds you.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Herbivore fauna (grazers, herds) | Wander in groups; flee at 2x speed for a few seconds when shot or when the player gets close with a weapon drawn; can be fed (tame); light-medium health; drop meat-like resource. | **Woolly grazer** [`woolly` 84], **Hill goat** [`goat`] |
| A2 | Predator fauna (hostile or neutral) | Neutral until you come within about 3 m or hurt them, then hostile for 20 s; bite or claw hits; medium health; some hunt at night. | **Pale wolf** [`wolf`], **Dune scorpion** [`scorpion`] |
| A3 | Skittish small fauna (birds, rodents, hoppers) | Flee at first notice within 10 m; harmless; light health. | **Flutter** [`bird`], **Burrow rat** [`rat`] |
| A4 | Flying fauna (gliders, swarms) | Orbit in the air above their spot; swarms follow you for a time; light health; hard to hit. | **Gale bat** [`bat`], **Wasp cloud** [`wasp_swarm`] |
| A5 | Aquatic fauna (fish, big swimmers) | Swim in schools; flee from a nearby swimmer; some big ones bite; light-medium health. | **Reef fish** [`fish`], **Bell drifter** [`jellyfish`] |
| A6 | Giant burrowing worms | Hidden underground; surface when you walk near for a few seconds; lunge for a heavy hit; very heavy health. | **Dune ringworm** [`sand_worm`] |
| A7 | Sentinel drones (scouts and healers) | Hover in set patrols; scan; alarm raised when you mine or attack; light health; healers restore others; fire bolts from 15 m. | **Watch orb** [`security_drone`]; healer = **Mender orb** (`hover_mine` retinted green) |
| A8 | Sentinel hounds (quadruped) | Fast, run in pairs when alarm is raised; charge to bite; medium health. | **Rust hound** [`shadow_hound` retinted rust] |
| A9 | Sentinel walkers (mech) | Slow, large; lasers at range, a flamethrower at half health; heavy health; weak points on the back/legs; wave 5 giant walker. | **Iron stomper** [`mech_walker`], **Tower strider** (new model: 12 m four-legged rust tower) |
| A10 | Sentinel interceptors in space | Fly fast in 1-5 waves; shoot; flee if the freighter is destroyed. | **Wasp drone** [`tiny_ufo` retinted] in a space scene (scene scope) |
| A11 | Pirates (ships that scan and raid) | Raid when you carry a lot; scan, then attack; dodge and fire; flee at low health; drop cargo. | **Rustboat raider** (new model: patched scrap fighter) |
| A12 | Station traders and quest givers (three species) | Stand at terminals; talk (a menu); buy/sell by standing; some give missions. | **Merchant clan** [`s_gremlin`], **Sage clan** [`s_robot`], **Hunter clan** [`h_hunter`] |
| A13 | Outpost workers and tourists | Wander a small zone; speak a line; give a gift or a hint. | **Camp hands** [`h_survivor`, `h_farmer`] |
| A14 | Freighter captains and crews | Stand on a bridge; sell ships; allow hiring. | **Hull skipper** [`s_pirate`] |
| A15 | Pets (hatched or tamed fauna) | Follow within 3.5 m; dig or find items on a timer; fed treats. | **Tame wolf / goat pet** [`wolf`, `goat`] |
| A16 | Story guide entity | Appears in cutscenes, gives mission text. | **The Lantern** [`lamplight`]: a hovering lamp-beast that speaks mission text |

## 6. Goals and achievements

- Goals: survive, repair the first ship, reach every planet in range, scan and name everything, build a base, own a freighter, finish the main thread, fill the creature log.
- Lose: death (grave, no game over); in Permadeath the save is lost.
- Achievements: first mined element; first craft; first night survived; repair the ship; first launch; first planet left; first warp; first station trade; first discovery named; first creature fed; first pet; first base piece; survive a storm; clear a sentinel wave; survive wave 5; buy 5 inventory slots; refine 100 items; visit all 12 planets; build a base on 3 planets; sell 100 units worth; learn 20 words.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and the word "Sky" | Our own title (prompt record) |
| Gek, Korvax, Vy'keen | Merchant clan, Sage clan, Hunter clan (section 5) |
| Sentinels, Atlas, Anomaly, Nexus, Travellers | Watchers, the Lantern, the Hub, Wanderers (our text) |
| Units, nanites, quicksilver | Coins, sparks, charms (`items.json`) |
| Exosuit, Multi-tool, Hazard Protection | Wearsuit, Rig-tool, Guard shell (item names) |
| Freighter and ship class names (S, A, B, C classes may stay as grades) | Our own names |
| Exocraft names | Our own: hauler, roller, glider, digger |
| Element names that are original (Carbon, Ferrite, Gravitino) | Plain ones may stay (copper, iron); invent Gravitino -> "heavy seed" |
| Procedural names and the art style (neon planets) | Our PS1 palette; our name generator |
| All music, voice and sounds | Our own `sounds.json` ids and 3 calm tracks |

Not-allowed list for a building agent: none of the species names or their languages; no Atlas story beats; no named
vehicles or ship models; no copy of the original logo or creature designs; no music.

## 8. Match against what we already have

Base: two bases only. Planet-side play (walking, mining, crafting, hunger, creatures, saving, base building) fits the
**block sandbox** (first person only, voxel 48 high, one realm pair). Smooth endless planets fit the **walking sim**
(no combat, no health). Neither flies. A flight/space scene does not exist.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First/third person toggle | sandbox first person; walking sim third person | 50 | Same camera code, a key to switch; sandbox third person untested |
| M2 On-foot walk and sprint | `_move` both bases | 60 | Add sprint and stamina |
| M3 Jetpack | none; jump only | 10 | Hold jump = thrust with fuel |
| M4 Swim and dive | flowing water only; no breath | 10 | Water volume and breath bar |
| M5 Starship flight | none | 0 | New flight mode |
| M6 Atmosphere to space | none | 0 | Scene change planet -> space |
| M7 Warp and galactic map | none | 0 | Menu of systems (see M6) |
| M8 Exocraft | none (`rideable` flag only) | 0 | Vehicle mover |
| M9 Multi-tool mining beam | `_dig` voxel mining with tool tiers | 40 | Voxel only; smooth planet needs terrain edit |
| M10 Scanning and discovery | `notables` in worldgen | 15 | Scan key, name entry, a log |
| M11 Combat tool and ranged | melee + bow (`bow.cpp`) | 30 | Beam gun on the bow's projectile code |
| M12 Shield and health | health 20, armour slot | 40 | Add a refilling shield layer |
| M13 Wanted level and waves | hostile spawning (caps 8) | 20 | Wave script keyed to a stat |
| M14 Space combat | none | 0 | Needs M5 |
| M15 Death and grave | death bundle (`survival.cpp _die`) | 75 | Keeps all items; exact rule: no loss on respawn |
| M16 Life support | hunger bar and drains | 30 | A second bar for oxygen-type fuel |
| M17 Hazard protection | none; lava harms only | 30 | A suit bar drained by zone type (`harms` data) |
| M18 Weather and storms | none | 5 | New particles and damage ticks |
| M19 Day and night | sandbox `_day` | 60 | Walking sim lacks a clock |
| M20 Game modes | none; NEW GAME only | 15 | Record flags (hunger on/off, permadeath) |
| M21 Gathering | mining, chests, drops | 50 | Smooth-planet pickups from walking sim |
| M22 Inventory and slots | 36 slots, stacks of 64 | 50 | Need tech and cargo split, stacks 9999 |
| M23 Refiner and crafting | furnace, 47 recipes, 3x3 | 50 | Refiner = multi-input furnace |
| M24 Blueprints and tech modules | recipes; none for modules | 25 | Module slots as data |
| M25 Economy and currencies | villager swap list, no money | 10 | A coin counter and price list |
| M26 Faction standing | none | 0 | Per-clan number |
| M27 Languages | none | 0 | Word list and a text swap |
| M28 Farming and cooking | wheat, furnace food | 50 | More crops |
| M29 Taming and pets | taming (`feed`, `_pet`) | 55 | Add item-finding timer |
| M30 Procedural planets and systems | endless smooth world from a seed | 40 | One world per record; need 12 records |
| M31 Base building | block placing, door, bed | 55 | Power and snap rules missing |
| M32 Missions | achievements only | 10 | Mission list data |
| M33 Saving | sandbox save (one slot) | 60 | Add several slots |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Herbivores | passive, flee 2.2x when hit, `woolly`, `goat` | 80 | Data change (`creatures.json`) |
| A2 Predators | neutral anger at 3 m for 20 s, `wolf` | 80 | Data change; add night hunt |
| A3 Skittish small fauna | passive flee behaviour | 70 | Flee on sight (needs sensing trait) |
| A4 Flying fauna | `flyer` motion, `bat` | 25 | Flyers other than the dragon do not exist |
| A5 Aquatic fauna | none (no swimming) | 0 | New swimming AI |
| A6 Burrowing worm | none | 15 | Hidden-until-near state |
| A7 Sentinel drones | `security_drone` model; no flyer AI | 25 | Hover and alert; a kind of ranged AI |
| A8 Sentinel hounds | `shadow_hound` packs (Kilnlands 3.0 speed) | 60 | Alarm trigger only |
| A9 Sentinel walkers | boss code (`_boss`: slam, volley) | 40 | Add half-health attack; no creature uses it today |
| A10 Interceptors in space | none | 0 | Needs M5, M14 |
| A11 Pirates | none | 0 | Needs M5 |
| A12 Station merchants | villager and trade list | 30 | Standing and money |
| A13 Outpost workers | villager strolling | 45 | Lines and gifts |
| A14 Freighter crew | none | 10 | A hub scene |
| A15 Pets | tamed follower | 70 | Add digging timer |
| A16 Guide entity | none | 10 | A text speaker |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Galaxy scale (3 systems, 12 planets) | `library/prompts.json` records | 10 | 12 world records |
| F2 Planet biomes | temperature/moisture biomes, 6 voxel biomes | 45 | More palettes |
| F3 Points of interest | `notables`, village, gates | 40 | New POI kinds |
| F4 Sentinel waves on timers | spawn rules | 20 | See M13 |
| F5 PS1 look | PS1 renderer | 100 | Already there |
| F6 Fauna models | finished creatures | 90 | Reuse the models in section 5 |
| F7 Base and outpost pieces | props and level pieces (cabin, tent, door, lamp) | 90 | Reuse for bases and outposts |
| F8 Sky bodies visible from ground | none | 5 | Sun/moon quad |
| F9 Space station and freighter interior | scifi pieces (`scifi_corridor_wall`, `airlock_door`) | 55 | Assemble in level editor |
| F10 Achievement list | achievements data | 70 | New list in a record |

Counts: mechanics 33 + AI 16 + features 10 = 59 rows; at 80 or more: 5 of 59 (8%).

## 9. To build (everything under 80)

**Code**
1. Flight and space scene (lifts M5-M7, M14, A10, A11, F9): a ship mover, planet-to-orbit switch, a system menu.
2. Smooth-planet survival layer on the walking sim (M12, M16, M17, M18, M20): health, shield, hazard bar, life support, weather ticks. Or move the voxel base to smooth terrain; the first is cheaper.
3. Wanted level and sentinel waves (M13, A7-A9, F4): alarm triggers from a stat, wave script, hide timer.
4. Inventory split into suit/tech/cargo, big stacks, buying slots (M22, M24).
5. Economy: coins, prices, clan standing (M25, M26, A12).
6. Refiner, mission list, scan and name (M23, M10, M32).
7. Swimming and breath; flying creatures; burrowing worm (A4-A6, M4).
8. Jetpack and sprint (M2, M3); exocraft mover (M8).

**Model / art**
- Starship set: 3 ship bodies, 1 freighter, 1 exocraft; (M5, M8, A11).
- Tower strider, Rustboat raider, Mender orb (A9, A11, A7).
- picture wanted: a planet-from-orbit view in PS1 style (F8).
- Tracks: 3 calm ambient loops plus one tense wave loop; ship and weather sounds.

## 10. Not verified

- Looked up: Wikipedia (release, modes, updates, sentinels, factions, multiplayer, current update); a community wiki book page (wanted-level waves and timings); a community wiki and a hazard summary (hazard thresholds 50 C, -20 C, toxicity 40, radiation 4, version unclear); an inventory reference (24 general layout, stacks 9999); search summaries for 60 tech slots and 120 cargo (sources disagree).
- From memory (marked): jetpack time, grave rule, many AI numbers (flee time, ranges, shot timing); the A12-A16 behaviours; the "255 galaxies" fact.
- Several fandom and gamepedia pages refused automated reads.
- Our project: only `WHAT_WE_HAVE.md` read. Owner call: `s_gremlin`, `s_robot`, `s_pirate` are streamer-kit heads, used only as clan faces; swap if not allowed. The Tower strider is a walking-tower design flagged because the original's walker is its signature.
