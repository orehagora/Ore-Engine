# Breakdown: Rust (full release 2018, current PC version; online survival with the other players played by AI)

Facts came from Wikipedia, the official Facepunch wiki (tool cupboard page; its animal page has pictures only), the Corrosion Hour bestiary (updated Feb 2026), hosting guides for the map-size setting, and web-search summaries of the Rust fandom wiki (not opened: it refuses reads). Legacy Rust (2013 early access) is not covered. Numbers marked "(memory)" were not confirmed.

## 1. Core idea

You wake naked on a shore of a big shared island with a rock and a torch, and every other player is a possible killer. You gather wood, stone, metal and cloth, craft tools and guns from researched blueprints, eat and drink so you do not fade, and build a base behind locked doors that other players try to break into while you sleep or log off. Everything is a trade between a safe boring base and risky, rich places on the map where armed groups meet. Servers wipe on a schedule so everyone starts again. What cannot be removed: first-person survival meters, gather-craft-build with tiers of wall strength, a base that can be raided by other people, the risk of losing everything on death, and the map's few rich places that pull players together.

## 2. Mechanics

**Camera and view**
- **First person**: only view; a held item shown at the bottom right; the whole body is visible to others. Head and body can be seen from third person only on a few seats.
- **Hit direction and compass**: a compass bar on top; hit markers on the crosshair; a red arc points to the shooter on damage.

**Movement**
- **Walk, sprint, crouch**: three speeds; crouch slows and quiets; sprint cannot shoot; exact speeds not found (memory: about 3 / 5.5 / 1.8 m/s for walk, sprint, crouch).
- **Jump and fall**: a jump about the height of a waist; a fall past a few metres hurts, a long one kills (memory: damage from roughly 5 m).
- **Swim**: a deep sea is swimmable; no breath meter on the surface; underwater with a snorkel or tank at labs.
- **Vehicles and mounts**: horses, rowboats, small boats, minicopter, modular cars, trains. Fuel and damage matter.

**Combat**
- **Guns**: hitscan-like shots with travel time and drop, recoil that pulls up and sideways, a spread; kinds: pistols, shotguns, SMG, rifles, snipers, launchers.
- **Melee and thrown**: rocks, spears, hatchets, knives; bows and crossbows (arrows drop with distance).
- **Armour and clothes**: layered slots (head, chest, legs, hands, feet); each gives protection kinds and cold or radiation resistance.
- **Damage kinds**: bullet, melee, explosion, fire, cold, radiation, bleeding, fall.
- **Explosives for raiding**: satchels, charges, rockets; each tier of wall has a known cost to breach.
- **Bleeding and wounded**: a hit can cause bleeding (health drains until bandaged); at 0 health you go "wounded", crawl, and can be revived by another player or give up (memory: wounded phase about 2-4 minutes).
- **Death**: you drop a corpse with all your items on it; loot stays for a short time (memory: 5 minutes) then the corpse decays.

**Survival and time**
- **Health 100** (memory). **Hunger and thirst**: two bars that fall over time and faster when sprinting or cold; below 40 hunger a starving effect applies and below 25 thirst a dehydrated effect applies (looked up); both drain health at zero.
- **Temperature**: cold at night, in snow and when wet; wearing clothes and standing near a fire counters it; heat in deserts. A cold body heals less and burns less food (looked up in summary).
- **Radiation**: four levels (minor, low, medium, high) near certain rich places; clothes and pills reduce it; a hazmat suit cuts 50 percent; a radiation pill takes off 25 points and dries you out by 50 (looked up).
- **Comfort**: a hidden bonus from nearby furniture and fire that adds to health recovery only when fed and watered (looked up).
- **Day and night**: a cycle of about 1 hour real time (memory), nights are dark and cold.
- **Sleeping bag and bed**: a respawn point you place; a short cooldown before it can be used again.

**Resources and crafting**
- **Gathering**: hit trees (wood), rock nodes (stone, metal ore, sulfur ore) with a rock or tool; hit the sweet spot for more; hemp, corn, pumpkins from plants; animals give meat, fat, leather.
- **Smelting**: a furnace turns ore into metal fragments, burns wood or charcoal.
- **Crafting**: craft in the bag for basics; a workbench (3 tiers) opens higher blueprints.
- **Research**: spend scrap at a research table to learn a blueprint for one item for good (until a wipe on most servers); the scrap itself comes from barrels and roadside crates.
- **Barrels and crates**: roadside barrels and crates give low-tier parts and scrap.
- **Farming**: plant seeds in planters; water and sun speed growth; clones and genes decide yield.
- **Fishing**: a rod gives raw fish.
- **Electricity**: wires, batteries, turrets, doors; solar and wind.

**Building**
- **Free-form snap building**: foundations, walls, doorframes, floors, roofs and stairs snap onto each other; each piece needs stability from the ground or other pieces.
- **Tiers**: twig (10 health, falls apart in about 1 hour of upkeep failure), wood 250, stone 500, sheet metal 1000, armoured 2000 (looked up). Upgrading uses that tier's material.
- **Tool cupboard**: needs 1000 wood to build; it gives building rights, others cannot build in the area; it holds upkeep resources; when upkeep runs out each tier decays after 1, 3, 5, 8 or 12 hours (twig, wood, stone, metal, armoured; looked up).
- **Doors and locks**: wood, sheet metal, garage and armoured doors; a code lock or key lock; a door breaks to explosives.
- **Storage**: wooden boxes, large boxes, lockers; a stash is a hidden small box.

**World rules**
- **Map**: procedural island from a seed, side 1000 to 6000 m with a server default of 3000 m (looked up); biomes: arctic, temperate, arid, with a sea around; up to 1000 players on one server (looked up).
- **Wipes**: servers reset on a schedule; the maker forces a wipe on the first Thursday of each month; blueprints may be kept (looked up).
- **Rich places (monuments)**: some are safe trading places (outpost, bandit camp, fishing village), some hold high-tier loot and radiation (military base, lighthouse, oil rigs, airfield, launch site, missile silo, underwater labs, underground rail) (looked up).
- **Events**: airdrops from a plane, patrol helicopter, cargo ship, a chinook with a locked crate, a tank-like vehicle at the launch site (looked up).
- **Teams**: up to a set size of friends (memory) share a map marker, can unlock each other's doors.
- **Chat**: proximity voice and text; no other social tools needed offline.

**Saving and UI**
- **HUD**: bottom right health, hunger, thirst bars with icons for bleeding, cold, radiation; hotbar of 6 slots (memory); bag of 24 slots (memory) plus 3 clothing rows.
- **Map**: press to see the island map, markers, your teammates.
- **Server saves**: the world is saved on the server; you cannot save offline.

## 3. Themes and features

- **Tone:** harsh, lonely, then loud. A real feeling of being hunted; joy is rare and earned.
- **Look:** a grim wilderness of coast, forest, snow, desert; ugly industrial leftovers (silos, trains, rigs).
- **Modes:** survival servers, "vanilla" at normal speed, 2x and 10x gather rates, "softcore" with partial loss, "build" servers with no raiding (memory), a "creative" style for testing.
- **PvP rules:** open on most servers; some servers use "PvE" (no player damage) rules.
- **Progression:** none carried over; each wipe is a new life. The only keepers are skins and cosmetics.
- **Cosmetic skins** are a big business in the original; ours has none.
- **Events by date:** holiday event monsters in the original (a gingerbread man with 350 health, a scarecrow with 200 health; looked up). Our game leaves those out.

## 4. Level layout and count

- **One big map per server**, not many levels: an island of 1000-6000 m a side, default 3000 m (looked up). The sea fills the edges; land is placed by seed.
- **Rich places:** a dozen or more kinds, each spawned once or a few times per map (memory). They sit on land and sea: safe trade hubs near the middle, high-loot military places at the far ends, rigs in the sea, labs under it.
- **Roads and rail:** roads link the places; roadside junk piles and barrels line them; an underground rail net links the larger places.
- **Rivers, lakes, mountains, caves**: caves give a mid-tier risk (memory).
- **Progression order (a typical wipe):** day 1 gather and punch a first shack; day 2 base with a tool cupboard and a code door; then research and craft guns; then raid or be raided; then go to the rich places for a rifle and an armoured set; then roam in groups. There are no gates, only risk.
- **Run length:** a wipe is 1 to 4 weeks; one session is 1 to 6 hours.
- **Our scale for a TV game (suggestion):** a 600 x 600 m island, 5 rich places (1 safe trade spot, 3 loot places with radiation, 1 sea rig), roads between them, a wipe every few hours for a stream.

Style and rules only. We never copy the layout of any named place of the original (military base, oil rig, launch site and so on).

## 5. Everything with AI

Health numbers are the original's (looked up on the Corrosion Hour bestiary unless marked). Damage numbers were not found (memory).

### Animals

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Brown bear (325 HP) | Lives in all biomes; charges you from sight (memory: about 20 m) at higher speed than a walking player; claw hits; a sprinting player can outrun it only a short way; drops meat, fat, leather. | **Moss-hump bear stand-in**: use `boar` (heavy humped wild beast) retinted deep brown-green, scaled x1.4; call it a **thornback**. |
| A2 | Polar bear (420 HP) | Same as A1 but snow biome only; the most health and damage of any animal. | `yeti` (shaggy snow ape-man) as an animal; name **frostback**; snow areas only. |
| A3 | Wolf (150 HP) | Spawns in packs of three that path together and may split up when startled; bite from about 3 m after a lurch; hostile on sight. | `shadow_hound` retinted tawny grey, packs of three; **ridge hound**. |
| A4 | Boar (150 HP) | Hostile, hard to outrun, tusk gore; drops fat. | `alien_crawler` (eyeless four-legged predator) retinted rust: **rooter**; charges at a straight line. |
| A5 | Stag (150 HP) | Mostly flees, moves much faster when startled, sometimes attacks unprovoked with horns. | `goat` (rounded barrel body) enlarged x1.6 with the antlers as a new part: **antlerback**. |
| A6 | Chicken (25 HP) | Temperate biome only; does not fight; wanders and flees; gives raw meat; peck for about 2 damage in some guides (memory). | `bird` (plump flight bird) as **dusk hen**; flees when hit. |
| A7 | Shark (150 HP) | Open sea and shipwrecks; strikes, backs off, circles, strikes again. | `fish` scaled x6, with a fin new part: **grey wedge**; swims only in sea water (new: our sea). |

### Armed non-player people (NPCs)

All are AI humans with guns. Our replacement for all: `s_worker`, `s_robot`, `h_hunter`, `h_marine` and `h_soldier` actors, dressed in new clothes.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | Roadside junkpile scientist (115 HP, pistol) | Stands near a roadside pile; shoots at players that get near; not very dangerous. | `s_worker` with a pistol-sized held item, **scrapper**. |
| N2 | Standard scientist at rich places (150 HP, rifle or SMG) | Interlinked guards with a large wake-up radius: if one sees you, all nearby come; accurate; some stationary at a ship deck; arctic ones have a 50 percent chance to heal when hurt; they retreat when hurt (memory). | `h_soldier` retinted ochre, **watchman**. |
| N3 | Tunnel dweller (125 HP, rifle or pistol) | In the underground rail net; retreats when hurt and does not heal; respawns and chases; drops sewing kits. | `s_gremlin` actor, **rail rat**. |
| N4 | Underwater dweller (125 HP) | Guards underwater labs; shoots with a pistol or SMG. | `s_astro` actor, **sump diver**. |
| N5 | Heavy scientist (300 HP; machine gun, flamethrower, minigun or shotgun) | Appears at oil rigs after a timed crate unlock; does not heal; huge health; slow to turn. | `h_marine` x1.2, **ironback**. |
| N6 | Night-vision scientist (300 HP) | Guards the missile silo; retreats to reload; blinded by a flashbang; does not heal. | `s_ninja` actor, **dark-lens guard**. |
| N7 | Peacekeeper scientist at the safe trade place (150 HP) | Very accurate; kills anyone who shoots in the safe zone; ignores peaceful players. | `h_agent` actor, **gate warden**. |
| N8 | Bandit camp guard (250 HP) | Sentry: ignores you unless you start a fight; then shoots. | `s_pirate` actor, **fence guard**. |
| N9 | Trader NPCs (vendors at safe places) | Fixed; sell and buy for scrap; never fight. | `h_farmer` actor, **peddler**, with a booth. |
| N10 | Boat and helicopter pilots (shop vehicles) | Appear at a shore dock; rent a vehicle for scrap. | `h_driver` actor, **harbour clerk**. |

### Machines and big events

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| M1 | Patrol helicopter (9895.6 HP) | Roams the whole map; fires a machine gun and rockets at anyone with two or more armour pieces or any ranged weapon but a hunting bow; weak rotors take extra damage; leaves after a while or when killed; drops crates. | `tiny_ufo` scaled x3, **hum-kite**, a hovering saucer with two glow lamps; keeps flying circles. |
| M2 | Armoured tank-like vehicle at the launch site (1000 HP) | Patrols; cannon and machine gun; spawns scientists as it takes damage; drops crates. | `mech_walker` (giant war machine), **rubble walker**. |
| M3 | Cargo ship | Sails round the map; carries scientists and locked crates. | `boat_small` scaled x6 with `crate_stack` on deck; our own **barge**. |
| M4 | Chinook | Flies in, drops a locked crate that needs two keycards and a long timer. | `satellite` model as a falling pod; **supply pod**. |
| M5 | Airdrop plane and crate | A plane crosses the sky and drops a crate on a parachute; the crate has a smoke signal and good loot; players race to it. | new model (a fat striped canvas balloon with a crate); **drift crate**. |
| M6 | Turrets, shotgun traps, flame turrets, sam sites (player-built) | Fire at any person in range that is not authorised; each uses ammo. | `turret` (eight-sided gun emplacement), authorised-list rule is new. |

### The other players (AI bots)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Lone naked newcomer | Gathers wood and stone with a rock, kills a chicken, makes a hut. Must be nearly harmless; may beg. | AI bot "newcomer": gathers, builds a one-room twig-to-wood hut, flees armed players, trades if offered. Uses a streamer actor. |
| P2 | Settled solo builder | Builds a tool-cupboard base with a code door; researches; crafts a gun; guards; raids a neighbour only if rich. | AI bot "homesteader": base loop (gather, upgrade tier by tier, upkeep stocking), sleeps in the base at night, shoots at any intruder. |
| P3 | Roamer / "KOS" killer | Roams roads and shores, shoots anyone without checking. | AI bot "roamer": walks route loops between rich places, kills any visible player with a rifle, loots corpses. |
| P4 | Clan raider | Group of 3-5 with rockets and satchels; raids a base while its owner is asleep. | AI bot squad "breakers": sees a base with tier-low walls, brings explosives, breaches the weakest wall, loots. |
| P5 | Peaceful trader | Walks to safe places with goods and sells for scrap. | AI bot "hawker": a non-fighting walker between safe places; flees when shot at. |
| P6 | Fisher and farmer | Lives off the land, never fights unless cornered. | AI bot "tiller": plants, harvests, eats cooked meals. |

**How the AI must play:** each bot picks a life (P1-P6) when it spawns and can change to another when its base is destroyed. All bots obey the same survival meters (they eat and drink), cannot see through walls, use the player's real aim limits (error that grows when sprinting), and give up a chase at about 60 m. At most 12 bots on our small island; they log off and on (leave and spawn) to feel like real players.

## 6. Goals and achievements

- **What the player works towards:** no end, no story. Short goals: survive the first night, build a base that holds, research and craft guns, hold and raid, take loot from a rich place. The long goal is to be the last base on the island at the wipe.
- **Win condition:** none in the original; ours can grant a "wipe winner" screen when the timer ends.
- **Lose condition:** death (lose everything carried; keep the sleeping bag spot).

Achievement kinds (our words):
1. Survive your first night.
2. Eat your first cooked meal.
3. Craft your first tool from stone.
4. Place a sleeping bag and respawn at it.
5. Build a wooden shelter with a lockable door.
6. Place a tool cupboard and fill its upkeep.
7. Upgrade every part of a base to stone, then to metal.
8. Research your first blueprint.
9. Kill an animal of each kind (one achievement each).
10. Kill a pack of ridge hounds with no loss.
11. Reach a rich place and leave alive.
12. Cure a bleeding wound with a bandage.
13. Survive a high radiation zone with correct gear.
14. Breach a wall with explosives.
15. Defend a base from a raid.
16. Revive a wounded teammate.
17. Take down the hum-kite helicopter.
18. Take the crate from a supply pod.
19. Live through a whole wipe.
20. Die at your front door (a joke one).

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and logo "Rust", the hazard-yellow look, the font | Our own title per game; our own genre font |
| Item names and exact lists (hatchet, pickaxe, the named guns and their stats, named clothing, named explosives, scrap research table, workbench tiers, tool cupboard name, the code-lock) | Plain generic names in our items.json: "stone axe", "hand gun", "wall plan", "home chest" (`game/sandbox/items.json`) |
| The exact blueprint and recipe lists, tech tree order | Our own recipe set (`recipes.json`) |
| Named rich places (military base, oil rig, launch site, missile silo, outpost, bandit camp, fishing village, airfield, trainyard, lighthouse, and others) and their layouts | Our own 5 kinds of place, new layouts |
| The animals' own look: bears, wolves, boars, stags, chickens, sharks | Section 5 replacements |
| The scientists in hazmat-orange suits and the heavy scientist look | New clothes on our actors |
| The patrol helicopter, the tank-like vehicle, the cargo ship, the chinook, the airdrop plane and crate look | Section 5 M1-M5 |
| Map procedural generator and the island silhouette | Our own seed generator (`worldgen.cpp`) |
| The holiday event creatures | Left out |
| Cosmetic skins, store, rewards of the original | None |
| Music and sounds | Our own sounds only |
| Named in-game systems "wipe" and "force wipe" (generic words are ok) | "Reset" |

**Not-allowed list for a building agent:** no copy of any named place layout; no original gun look or exact stat list; no original scientist suit; no original helicopter or tank look; no original animal look; no original logo; report each avoided copy to the owner with its replacement.

## 8. Match against what we already have

**Base:** the block sandbox (WHAT_WE_HAVE section 0) already is first-person survival with mining, placing, crafting, smelting, farming, hostile creatures, bow, armour, bed, death bundle and saving. Rust runs on it. The walking sim is no use. No other human players, no guns, no vehicles, no tiers or upkeep.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 First person and hit markers | first person view; crosshair | 70 | Add hit marker and a damage arc to `hud.cpp` |
| 2 Walk, sprint, crouch | walking only, no sprint or crouch | 30 | Speed multipliers plus noise |
| 3 Jump and fall damage | `sandbox.cpp _move` fall damage over 3.5 m | 80 | Tune the numbers |
| 4 Swim | flowing water only; no depth or breath | 20 | Deep water volume |
| 5 Vehicles and mounts | none | 0 | New rule set |
| 6 Guns with recoil and spread | `bow.cpp` (draw, arrow gravity) | 25 | Fast hitscan with recoil table |
| 7 Melee and thrown | `sandbox.cpp attack` (0.45 s hits) | 70 | Add throw items |
| 8 Armour and clothes slots | one suit slot | 35 | More slots and kinds |
| 9 Damage kinds | one damage number | 10 | Kinds and resistances |
| 10 Explosives vs walls | `area` attack `breaks_blocks` (boomer) | 40 | Item that places a timed blast and scales to tier |
| 11 Bleeding and wounded | none | 5 | New status and a wounded state |
| 12 Death and loot corpse | death bundle `survival.cpp` | 85 | Keep; make bundle decay |
| 13 Health and hunger | `survival.cpp` hunger 20 and health 20 | 70 | Add thirst, scale |
| 14 Temperature | none (day/night only) | 5 | New meter with clothes and fire |
| 15 Radiation | none (lava harm only) | 15 | Zones that fill a meter |
| 16 Comfort bonus | none | 0 | Hidden regen modifier |
| 17 Day and night | `sandbox.cpp _day` | 85 | Tune length |
| 18 Sleeping bag respawn | bed home point | 80 | Cooldown and carry anywhere |
| 19 Gathering by hits with sweet spot | mining time by tool | 65 | Resource nodes with a hit spot |
| 20 Smelting | furnace | 90 | Data |
| 21 Crafting | grids 2x2 and 3x3, 47 recipes | 70 | Queue crafting; workbench tiers |
| 22 Research and blueprints | none | 10 | A learned list; scrap cost |
| 23 Farming | hoe, wheat | 50 | Planters, more crops, genes optional |
| 24 Fishing | none | 0 | New |
| 25 Electricity | none | 0 | New |
| 26 Free snap building with stability | blocks, slabs, stairs, doors | 55 | Building plan pieces, stability rule, tiers |
| 27 Wall tiers with health | block hardness only | 20 | Per-piece health, upgrade |
| 28 Tool cupboard and upkeep decay | none | 5 | Claim area and decay timer |
| 29 Code locks and teams | none | 0 | Lock list per door |
| 30 Storage boxes | chests | 90 | Data |
| 31 Procedural island and biomes | voxel world, 6 biomes | 60 | Island shape, sea edge |
| 32 Wipes | world reset exists for NEW GAME | 40 | Timed reset |
| 33 Airdrops, helicopter, ship events | none | 10 | Spawn rules for events |
| 34 Trade at safe places | village barter | 50 | Scrap price list |
| 35 Map screen and markers | compass and place name only | 25 | New map UI |
| 36 HUD with meters and icons | hearts and pips | 55 | Add status icons |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Thornback (bear) | `hostile` boar model | 75 | Data and tint |
| A2 Frostback (polar) | `hostile` yeti | 70 | Data; snow spawn rule |
| A3 Ridge hound pack | kiln hounds `group` | 85 | Data |
| A4 Rooter (boar) | `hostile` fast | 80 | Data |
| A5 Antlerback (stag) | `passive` flee plus rare attack | 65 | Add provoke chance |
| A6 Dusk hen | `passive` | 90 | Data |
| A7 Grey wedge (shark) | no swimming creatures | 10 | Swimming creature in water |
| N1 Scrapper | `ranged` skeleton | 55 | Speed 0 plus guns |
| N2 Watchman (linked guards) | `ranged`; no group alarm | 35 | Group alarm and healing |
| N3 Rail rat | `ranged` | 55 | Retreat behaviour |
| N4 Sump diver | none underwater | 10 | New place |
| N5 Ironback | `hostile` plus `attacks` | 50 | Gun fire pattern |
| N6 Dark-lens guard | `ranged` | 40 | Flash vulnerability |
| N7 Gate warden | `neutral` plus ranged | 40 | Zone rule: shoot only when you shoot |
| N8 Fence guard | `neutral` | 55 | Same |
| N9 Peddler | villager trades | 55 | Fixed booth, scrap prices |
| N10 Harbour clerk | villager | 40 | Rent a vehicle (needs vehicles) |
| M1 Hum-kite | `dragon` circling and fan of bolts | 50 | Roams whole map, targets armed players, weak-point damage |
| M2 Rubble walker | `boss` slam and volley | 55 | Spawn adds below health thresholds |
| M3 Barge | none | 5 | Moving boat with scientists |
| M4 Supply pod | none | 5 | Falling crate with timer |
| M5 Drift crate | none | 5 | Airdrop event |
| M6 Turrets | `turret` model; no placed AI | 20 | Placed auto gun with owner list |
| P1 Newcomer bot | sandbox bot gathers and crafts | 60 | Move to a Rust profile |
| P2 Homesteader bot | sandbox bot builds a hut | 50 | Tool cupboard loop |
| P3 Roamer bot | none (never fights players) | 25 | Hunt visible humans |
| P4 Breaker bot squad | none | 5 | Raid planning |
| P5 Hawker bot | none | 10 | Trade route walker |
| P6 Tiller bot | bot farms hunger | 45 | Planters |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Island with sea edge | endless voxel world | 40 | Bounded map |
| F2 Five rich places with set loot | one village with chest | 30 | Place builder |
| F3 Roads and rail | none | 10 | Path painting |
| F4 Radiation places | realms light only | 15 | Zone data |
| F5 Safe trade place | village | 45 | No-shoot rule |
| F6 Events (heli, ship, drop) | none | 5 | Scheduler |
| F7 Server wipe cadence | none | 30 | Timer reset |
| F8 No ending, achievements | achievements list | 80 | New list |
| F9 PvP rules | no other player | 0 | Bot players |
| F10 Teams | tamed companion | 10 | Bot allies |

Counts: mechanics 36, AI things 29 (A 7, N 10, M 6, P 6), features 10 = 75 rows. At 80 or more: mechanics 6 (#3, #12, #17, #18, #20, #30), AI 3 (A3, A4, A6), features 1 (F8) = 10 of 75 (13 percent).

## 9. To build (everything under 80)

**Code**
1. Bounded island with sea edge, deep water, swimming (lifts F1, mechanic 4, A7, M3).
2. Building plan with stability, tiers and health per piece, upkeep claim (cupboard) and decay (lifts 26, 27, 28, F2, P2, P4).
3. Guns: hitscan with recoil, spread, ammo kinds, new damage kinds, bleeding (lifts 6, 9, 11, N1-N8).
4. Bot players: rover, raider, trader, farmer; bots obey meters and aim limits (lifts P1-P6, F9, F10).
5. Meters: thirst, temperature, radiation, comfort (lifts 13-16).
6. Sprint and crouch (2).
7. Events: patrol machine, barge, falling crate, airdrops (M1-M5, F6).
8. Research and blueprints (22); workbench tiers (21).
9. Vehicles (5), wounded state (11).
10. Zone rules for safe places (N7, F5).
11. Group alarm AI (N2).
12. Map screen (35).

**Model / art**
- Pod and balloon crate (M4, M5), barge (M3), sea fish with fin (A7), antler part (A5), water. picture wanted: one island overview sketch in our own style, one raid-ready base.

## 10. Not verified

- **Looked up:** Wikipedia (dates, rich places, wipes, up to 1000 players, radiation levels); Facepunch wiki (tool cupboard: 1000 wood, decay times 1/3/5/8/12 h; map type options 1000-6000); Corrosion Hour (every animal and scientist health, helicopter 9895.6 HP, armoured vehicle 1000 HP); hosting guides (map size default 3000, range 1000-6000); xgamingserver guide and search summaries of the Rust fandom wiki (starving below 40, dehydrated below 25, radiation pill 25, hazmat 50 percent, tier health 250/500/1000/2000, twig 10).
- **Still from memory:** player health 100; wounded timer; sprint, crouch and walk speeds; day length; hotbar and bag sizes; animal and NPC damage numbers; chase ranges; team size; corpse timer; fall damage threshold; whether caves rank mid-tier; the count of rich places per map.
- **Unsure in our code:** none read; relies on WHAT_WE_HAVE.
- **Owner decision:** the animals and NPC mechanics are generic; the patrol helicopter's targeting rule (armed or armoured players only) is a signature gimmick kept as mechanics with a different look.
- Page text addressing me: none.
