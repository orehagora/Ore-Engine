# Breakdown: Garry's Mod (2006, as a physics sandbox plus three common game modes; other players are AI)

Facts came from the English Wikipedia article, the game's own open gamemode source on GitHub (round, karma and role settings) and web-search summaries of other pages. Fandom, StrategyWiki, GameFAQs were not used. Anything not confirmed is marked "(memory)".
Matches come from `library/titles/WHAT_WE_HAVE.md`. The three modes are the sandbox's most-played community modes: a hidden-traitor round game, a hide-as-an-object game, and a role-play city game ("most common" is (memory)).

## 1. Core idea

A first-person toy box with real physics. You spawn objects, characters and creatures from a menu, lift them with a grab beam, glue them with a joining tool and build whatever you like; there is no goal in the base mode (confirmed). On top of that, players run rule sets ("game modes") on a shared server: a social-deduction round where a few players secretly hunt the rest; a hide-and-seek where one team turns into furniture; and a city role-play where people take jobs and money rules. What cannot be removed: spawn-anything, the physics beam and the join tool, a world of loose physical things, and rule sets that other players join. In our version the other players are AI, so each mode needs a bot that plays the role.

## 2. Mechanics

### 2.1 Sandbox (base mode)

| # | Mechanic | How it works |
|---|---|---|
| M1 | First-person view | Eye view, mouse look; a third-person view can be toggled (memory). |
| M2 | Walk, run, jump, crouch | Standard FPS movement; a sprint and a duck (memory). |
| M3 | Noclip | A toggle that lets you fly through walls in single player; off on many servers (the setting exists; default (memory)). |
| M4 | Spawn menu | A big menu tabbed by kind (props, creatures, ragdolls, vehicles, weapons, effects); a click spawns the thing at the crosshair (memory). |
| M5 | Props | Hundreds of loose solid objects (crates, barrels, planks, wheels) with real mass; they fall, slide, break joints, stack. |
| M6 | Ragdolls | Characters that fall limp on physics; limbs can be moved and frozen individually (confirmed for the physics gun). |
| M7 | Physics gun | A beam that picks up, rotates and freezes props and ragdolls (confirmed); the held thing follows the crosshair; scroll changes distance. |
| M8 | Tool gun | A multi-mode tool: welds and constrains props together (confirmed), plus rope, hinge, wheel, thruster, balloon, light, button and more (list memory); also edits ragdoll face expressions (confirmed). |
| M9 | Gravity gun | A weapon that pulls and flings props (from the engine the mod came from; not named in the article (memory)). |
| M10 | Constraints | Weld, rope, axis, ball-socket, slider, elastic, pulley; joined props act as one machine. |
| M11 | Vehicles | Spawnable cars, boats, aircraft with real wheel physics (memory). |
| M12 | Creatures (AI spawn) | You can spawn NPCs and set them friendly or hostile (confirmed they can be spawned); they fight each other with weapons (memory). |
| M13 | Weapons | A set of guns, grenades, a crowbar (memory); one weapon spawn per click. |
| M14 | Spawn limits | A per-player cap on props, ragdolls, creatures, vehicles and more; default for props 150 (memory); an admin can change. |
| M15 | Cleanup and undo | Remove your things in one go; undo the last spawn. |
| M16 | Player-vs-player damage | A setting; on by default (confirmed: `sbox_playershurtplayers` true). |
| M17 | God mode | A setting that stops all damage (confirmed `sbox_godmode`). |
| M18 | Freeze | A frozen prop is fixed in the world; freeze effect plays (confirmed). |
| M19 | Duplication | Save a built machine and paste it again (memory). |
| M20 | Maps | The world is a map; a gamemode picks which; open flat maps are for building (memory). |
| M21 | Workshop and addons | Downloadable content and scripts (confirmed Workshop since version 13, Lua scripting). Left out: our version has none. |
| M22 | Saving | A world snapshot can be saved and loaded (memory). |
| M23 | Multiplayer and single player | Both (confirmed); here the other players are AI. |

### 2.2 Mode A: hidden-traitor round game (TTT-style)

Numbers are the open gamemode's defaults (confirmed from its source).

| # | Mechanic | How it works |
|---|---|---|
| M24 | Rounds | 4 states: waiting, prep, active, post (confirmed); prep 30 s (the first prep 60 s), round 10 minutes, post 30 s; a map changes after 6 rounds or 75 minutes (confirmed). |
| M25 | Roles | Innocent, Traitor, Detective (confirmed). |
| M26 | Role split | Traitors 25% of players (cap 32), detectives 13% (cap 32); detectives need at least 8 players; a minimum of 2 players to run (confirmed). |
| M27 | Traitor goal | Kill everyone else before the clock; innocents win if the traitors die or time runs out (confirmed: win states traitor, innocent, time-limit). |
| M28 | Detective rule | Role is visible to all (confirmed from a summary); has a scanner tool and gets 1 credit at start (confirmed 1). |
| M29 | Credits | Traitors start with 2, gain 1 for each detective killed, plus a share for dead innocents (35% threshold) and a bonus for being alone (confirmed numbers); spent at a shop for items (traps, a radio, a disguiser, a body-armour, extra health, a knife, a C4 bomb). |
| M30 | Haste mode | On by default: the clock starts at 5 minutes and each death adds 0.5 minutes (confirmed). |
| M31 | Loose weapons | Weapons are spread over the map; carry slots by kind: melee, pistol, heavy, grenade, carry, two equipment, role (confirmed list). |
| M32 | Bodies | A dead player leaves a body; searching it shows role, weapon, time (memory); the event is logged. |
| M33 | Karma | Starts and caps at 1000; reduced by hurting teammates; +5 each round, +30 for a clean round, +40 for killing a traitor; below 450 the player is auto-kicked and banned for 60 minutes (all confirmed); low karma lowers damage dealt (confirmed). |
| M34 | Spectators | Dead players watch and cannot talk to the living (memory). |
| M35 | Proximity chat | Voice and text in range only (memory). Replaced here by text lines from bots. |
| M36 | Traps | Map props that kill (a fan, an exploding barrel) are triggered by the traitor's buttons (memory). |

### 2.3 Mode B: hide-as-an-object game (Prop Hunt-style)

| # | Mechanic | How it works |
|---|---|---|
| M37 | Teams | Props hide, Hunters search; teams swap each round in many versions (found). |
| M38 | Disguise | A prop player scans a prop in view and becomes it (turns into that model) (memory). |
| M39 | Hide time | Hunters are blinded for a short time while props hide; one source gives 30 s (found); a variant used 5 s (found). |
| M40 | Hunters' cost | Hunters lose health when they shoot a real, harmless prop (found; amount (memory)); gain health by killing. |
| M41 | Lock and taunt | A prop can lock its rotation and make a taunt sound to give itself away for points (memory). |
| M42 | Round time | A set number of minutes; props win if any survives until time (memory). |

### 2.4 Mode C: city role-play game (DarkRP-style)

| # | Mechanic | How it works |
|---|---|---|
| M43 | Jobs | Players choose from jobs, each with a salary, weapons, a player limit and a command (confirmed structure; list and salaries (memory)). |
| M44 | Money | Wallet; paid on a timer by job; spent at shops and on bribes; dropped as notes (memory). |
| M45 | Law | A mayor sets laws; police arrest, jail and warrant (found: a mayor-led laws, arrests and trials appear on a server); wanted status has a reason (found). |
| M46 | Property | Doors and rooms can be bought; owners lock them (memory). |
| M47 | Shops | A gun dealer sells weapons; a cook sells food; a shipment is bought (memory). |
| M48 | Crime | Stealing, an illegal item maker, kidnapping, raids are allowed by server rules (memory). |
| M49 | Hunger | A food bar; needs food (memory). |
| M50 | Chat commands | Ads, whispers, a voting system for mayor (memory). |

## 3. Themes and features

- **Setting:** flat building maps and test rooms for the sandbox, small city maps for role-play, a house or a school for the traitor game, a big warehouse or yard for hide-and-seek.
- **Tone:** silly, free-form, jokes; players make machines, comedy scenes and role-play.
- **Modes:** sandbox (no goal), three rule sets here; many others exist and are left out.
- **Look:** pieces from a 2004 shooter engine; ours is a PS1 version with simple prop models.
- **Community:** the game is made of other people; here the AI stands in.

## 4. Level layout and count

- **Sandbox maps:** a few big open flat maps (an empty field, a blank room, a city block); no objective points. For us: 2 maps of 60 x 60 m.
- **Traitor mode maps:** closed buildings of 10-30 rooms and 2-3 floors; weapons scattered; hiding corners; one or two traitor-trigger traps; the count of spawn points about 16-32 (memory).
- **Hide-and-seek maps:** a yard with many props and a few hiding rooms; several hundred loose objects (memory).
- **City maps:** streets with 3-6 blocks, a police station, shops, apartments with buyable doors, a spawn plaza (memory).
- **Run length:** a traitor round is up to 10 minutes (confirmed); a hide round is 5-10 minutes (memory); the role-play has no end; the sandbox is open.
- **Scaled for our TV game (suggestion):** 1 sandbox field, 1 house map for the traitor game, 1 yard for hide-and-seek, 1 small town for role-play; 8 bot players per round.

## 5. Everything with AI

The other players are AI. Each bot must pick a role and play its mode's rules like a human would; the same bot body (a kit actor) is used in all modes.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Other sandbox players | Wander, spawn props, build simple machines, throw things, shoot each other if PvP is on; ask for nothing. | **Builders**: bot actors [`h_builder`, `s_worker`, `s_farmer`] that spawn from a short list and nudge props. |
| A2 | Spawned NPCs (friendly) | Walk to the player, follow, stand. | **Companions**: reuse the tame rule [`goat`, `bird`]. |
| A3 | Spawned NPCs (hostile) | Attack the player and each other. | Creatures from [`zombie`, `goblin`, `rat`]. |
| A4 | Traitor-mode innocent | Walks between weapon spawns, picks a weapon, stays with a few players, reports a body, shoots someone seen killing, doubts a lone wanderer. | **Neighbour bot** [`s_*` actors]. |
| A5 | Traitor-mode traitor | Keeps a plan: picks a lone target, kills when no witness is in view, hides or blends in, may use a credit item, triggers a trap, lies when asked. | **Plotter bot**. |
| A6 | Detective | Gets the scanner, checks bodies, calls out a suspect, shoots on proof. | **Inspector bot** [`h_agent`, `h_rookie`]. |
| A7 | Prop-team player | Chooses a prop that fits the area, goes to a quiet spot, stands still, locks rotation, moves only if the hunter is near. | **Mimic bot**, the body turns into a prop [`crate`, `barrel`, `bench`, `crate_stack`]. |
| A8 | Hunter-team player | After the blind time, sweeps rooms, shoots suspicious props, learns that moving props are false, loses health when wrong. | **Seeker bot**. |
| A9 | City-mode citizen | Walks the street, goes to shops, buys, goes to its home, follows the law with chance. | **Townsperson bot**. |
| A10 | City-mode police | Patrol, ask for a warrant, arrest a wanted player, take them to jail. | **Watch bot**. |
| A11 | City-mode mayor | Sets laws, holds a vote at times. | **Reeve bot** (one per game). |
| A12 | City-mode criminal | Steals, hides, runs from police. | **Pilferer bot**. |
| A13 | City-mode shopkeeper (gun dealer, cook) | Stays at a counter, sells items on use. | **Stallkeeper** [`h_farmer` actor, `market_stall` prop]. |
| A14 | The server's admin, game voice | Not an in-world person. | Skip. |

### 5.1 Behaviour patterns the bots need

1. Wander and look at things.
2. Spawn and nudge props (sandbox).
3. Pick up and carry a prop.
4. Follow a leader.
5. Collect weapons from spawns.
6. Group with a few others.
7. Report a body.
8. Pick a lone target.
9. Kill unseen.
10. Pretend innocence.
11. Use a shop item.
12. Choose a prop shape.
13. Freeze still.
14. Sweep a room.
15. Shoot a suspected prop.
16. Take a job.
17. Walk a patrol route.
18. Arrest and jail.
19. Buy and sell.
20. Vote.

## 6. Goals and achievements

- **Goal:** sandbox has none (confirmed); the three modes have goals as above: win the round as your team, earn the most money, or make the best thing.
- **Win:** per round (confirmed for the traitor game: traitors, innocents or time).
- **Lose:** per round; low karma gets a player removed.

Achievement kinds (our words):
1. Spawn your first prop.
2. Weld two props together.
3. Build a moving machine.
4. Spawn a creature.
5. Spawn a set number of things.
6. Win a round as a traitor.
7. Win as an innocent.
8. Find a body.
9. Kill a traitor.
10. Reach full karma through ten clean rounds.
11. Survive as a hider.
12. Find all hiders.
13. Earn money in role-play.
14. Hold a job for a set time.
15. Arrest someone.
16. Buy a door.
17. Fling an object far with the grab beam.
18. Build a vehicle that moves.
19. Make a tower of a set height.
20. Play for a set time.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title "Garry's Mod", the maker's name | Our own title: "Toybox" (menu text in the record). |
| Names "Trouble in Terrorist Town", "Prop Hunt", "DarkRP" | "Mole Round", "Mimic Hunt", "City Roles". |
| Tool names "Physics gun", "Tool gun", "Gravity gun" | "Grabber", "Binder", "Flinger". |
| Characters, models and props taken from the shooter the mod came from (the combine soldiers, the ragdoll dummies, the barrel, the citizens) | Our own models: the actors and props listed in section 5 and in WHAT_WE_HAVE. |
| Real maps (the flat grid map, the city map, the TTT maps) | Own layouts, style only (section 4). |
| Karma, credits, detective as names | These are generic; `Detective` kept as "Inspector"; shop items renamed (C4 -> "bang pack"). |
| Sounds and music | Own loops and the 54 stock sounds. |

Not-allowed list for a building agent: no copy of any map, model, sound, or the shooter's weapon and character roster; no reuse of the named game modes' text, shop lists or job lists; no addon content.

## 8. Match against what we already have

Base it would run on: the block sandbox (first person, creatures, hotbar, chests, health). It has no physics: "no rigid bodies, no bouncing, no rolling, no throwing objects, no ragdolls", so every physics row is 0-10.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view | first person (`game.cpp look`) | 100 | As is. |
| M2 Movement | sandbox walk, jump | 70 | No sprint or crouch. |
| M3 Noclip | none | 5 | A debug toggle. |
| M4 Spawn menu | sandbox bag screens, crafting list | 30 | A new menu screen; spawn-from-list. |
| M5 Props | prop models (124); solid boxes | 20 | They are static scenery; no mass or motion. |
| M6 Ragdolls | none | 0 | |
| M7 Physics gun | none | 5 | Grab the prop and move it; no physics. |
| M8 Tool gun | none | 0 | |
| M9 Gravity gun | none | 5 | |
| M10 Constraints | none | 0 | |
| M11 Vehicles | none | 0 | |
| M12 Creature spawn | creature spawner by pool (random, not by hand) | 30 | A spawn-by-choice command. |
| M13 Weapons | sword, bow items | 35 | |
| M14 Spawn limits | creature caps (12 wild) | 25 | |
| M15 Cleanup and undo | none | 5 | |
| M16 PvP damage | none (player vs creature only) | 15 | |
| M17 God mode | none | 5 | |
| M18 Freeze | none | 0 | |
| M19 Duplication | none | 0 | |
| M20 Maps | records and levels | 50 | |
| M21 Workshop, addons | none | 0 | Left out. |
| M22 Saving | sandbox save | 50 | |
| M23 Multi / single | single player | 30 | Other players become bots. |
| M24 Rounds | none | 10 | State machine. |
| M25 Roles | none | 5 | |
| M26 Role split | none | 5 | |
| M27 Traitor goal | win events (`win`) | 30 | |
| M28 Detective rule | none | 5 | |
| M29 Credits | xp | 25 | |
| M30 Haste mode | none | 5 | |
| M31 Loose weapons | pickups, items | 40 | |
| M32 Bodies | death bundle | 35 | A body + search. |
| M33 Karma | none | 5 | |
| M34 Spectators | none | 5 | |
| M35 Chat | text messages | 15 | |
| M36 Traps | `spike_trap`, `pressure_plate` props | 25 | |
| M37 Teams | none | 5 | |
| M38 Disguise as a prop | `treasure_mimic` model; head swaps | 15 | |
| M39 Hide time | none | 10 | |
| M40 Hunters' cost | health system | 40 | |
| M41 Lock and taunt | none | 5 | |
| M42 Round time | none (no clock in walking sim) | 20 | |
| M43 Jobs | villager types (farmer, builder, healer) | 35 | |
| M44 Money | none | 10 | |
| M45 Law | none | 5 | |
| M46 Property | placed doors, chests | 30 | |
| M47 Shops | trade list | 45 | |
| M48 Crime | none | 5 | |
| M49 Hunger | hunger bar | 95 | As is, sandbox. |
| M50 Chat commands | none | 5 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Builders | villager stroll | 30 | |
| A2 Companions | tamed pet follow | 80 | Fits by data change. |
| A3 Hostile creatures | hostile creatures | 90 | creatures.json data. |
| A4 Neighbour bot | villager; bot (`sandbox_bot.cpp`) | 30 | |
| A5 Plotter bot | none | 10 | |
| A6 Inspector bot | none | 10 | |
| A7 Mimic bot | none | 5 | |
| A8 Seeker bot | hostile hunt (through walls) | 25 | Needs sight. |
| A9 Townsperson | villager | 45 | |
| A10 Watch bot | hostile | 25 | |
| A11 Reeve bot | villager | 15 | |
| A12 Pilferer bot | none | 5 | |
| A13 Stallkeeper | villager + trades | 55 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Open building field | voxel world, level editor | 60 | |
| F2 Closed house map | village huts; fixed levels | 40 | |
| F3 Yard of props | fixed level items | 40 | |
| F4 City map | village (one) | 25 | |
| F5 Streamer reactions | `stream.cpp REACTS` | 90 | |
| F6 Achievements | `achievements.*` | 80 | |
| F7 Title, menu, loading | menus | 85 | |
| F8 PS1 look | renderer | 85 | |
| F9 Auto-player | sandbox bot | 50 | Fits sandbox, not roles. |
| F10 Sounds | 54 ids | 60 | |

Counts: mechanics 50, AI 13, features 10, total 73. At 80 or more: M1 (100), M49 (95), A2 (80), A3 (90), F5 (90), F6 (80), F7 (85), F8 (85) = 8 of 73 (11%).

## 9. To build (everything under 80)

Code
1. **Rigid-body physics** (lifts M5-M11, M18, M19, M36, A7): mass, gravity, collision between loose props, joints.
2. **Spawn menu and grab tools** (lifts M4, M7, M8, M9, M14, M15, M12): a list screen, grab beam, join tool.
3. **Round engine and roles** (lifts M24-M30, M33, M37, M39, M42): states, role split, win checks, karma.
4. **Bot players** (lifts A1, A4-A13, F9): role-aware bots using shared perception (sight cone, line of sight).
5. **Prop disguise** (lifts M38, M41, A7).
6. **City layer** (lifts M43-M48, M50, A9-A13): jobs, money, doors, law.
7. **Ragdolls** (lifts M6).
8. **PvP and settings** (lifts M16, M17, M3).

Model / art
1. Loose props set: planks, wheels, balloons, thrusters, hinges, buttons (new).
2. Maps: a house, a yard, a town (use `house_small`, `fence_segment`, `shop_front`).
3. Bot actor outfits (use `s_*`, `h_*` sets).
picture wanted: a small sketch of the spawn menu tabs.

## 10. Not verified

- **Looked up:** English Wikipedia article (sandbox, physics gun, tool gun, Lua, release dates, notable modes); open source for the traitor mode (round states, roles, round time, prep time, roles split, credits, haste, karma values, round limit); `sandbox` mode source (PvP default, god mode, freeze effect); web-search summaries for Prop Hunt hide time, hunter health, team swap, and for role-play job structure and law.
- **Still from memory:** per-player prop limit 150, noclip default, gravity gun, vehicles, duplication, tool list, spawn menu tabs, shop items, traitor traps, prop disguise details, job list and salaries, hunger, run lengths, map sizes, which three modes are "the most common".
- **Not used:** Fandom, StrategyWiki, GameFAQs, Giant Bomb.
- **Our project:** only `WHAT_WE_HAVE.md` read.
- **Owner decision flagged:** the physics gun and the join tool are the game's trademark; we keep the mechanics and rename them.
