# Breakdown: Conker's Bad Fur Day (2001, single player campaign plus four-player versus with AI opponents)

Facts from: Wikipedia (Conker's Bad Fur Day article: gameplay, structure, multiplayer parts), web-search summaries (Wikipedia, TV Tropes, other pages).
Fandom and StrategyWiki refused. Anything marked (memory) was not confirmed. Our project facts come from `library/titles/WHAT_WE_HAVE.md`.
The film parodies, crude jokes, songs and gags are content to redesign; only the mechanics are kept.

## 1. Core idea

A third-person platform-adventure with a fixed, zoomed-out camera. A small cartoon hero walks a hub landscape,
takes errands in several themed chapters, earns cash to open the next chapter, and meets each problem with a
context-sensitive pad: step on a marked pad, press one button, and you get a one-use tool (a weapon, a transformation,
a lifted object) that solves just that puzzle. Combat is a melee smack plus the pad weapons; health is food you pick
up. Between chapters the hub opens up by paying cash. Take away the pad-based problem solving and the cash-gated hub
and it stops being this game. Versus modes (seven types, up to four players) run in their own small arenas, with
computer bots for the missing players.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| M1 | Fixed third-person camera | The camera follows from behind and above; heavily zoomed out; it can clip into objects (confirmed). |
| M2 | Walk, run, jump | Analogue walking and running, one jump; no double jump (memory). |
| M3 | Melee smack | The basic attack is a swing with a household tool; chains of 2-3 swings (memory); hits knock small enemies back. |
| M4 | Context pads | Standing on a marked pad and pressing the action button gives a temporary ability or tool (confirmed). |
| M5 | Pad weapons | Pads give a shotgun, blow torch, throwing knives, slingshot, later a blade and a robot suit (confirmed list). |
| M6 | Transformations | Pads may turn the hero into a heavy object, or a drunk or sick state (confirmed anvil and drink examples). |
| M7 | Health from food | Eating pickups scattered in each area restores health; health is shown as pieces of a food bar (confirmed: chocolate, count memory). |
| M8 | Max health growth | The health bar grows with certain secret pickups (memory). |
| M9 | Cash | Wads of cash are found everywhere; mission rewards pay cash (confirmed). |
| M10 | Cash gates | Entrances to chapters stay locked until the player has paid a fixed amount, e.g. 1,000 to guards and 2,110 to a barrel character (confirmed). |
| M11 | Hub world | A large open starting landscape links to most chapters (confirmed). |
| M12 | Chapter structure | Chapters are long and separate; the game is split into chapters to fit save data (confirmed); the exact count is (memory) about 10. |
| M13 | Missions as errands | Each chapter gives a short task chain: fetch an item, break a barrier, help a character (memory). |
| M14 | Swimming | Swimming underwater for a limited time (confirmed). |
| M15 | Climb ladders and ropes | Confirmed; also push objects. |
| M16 | Push and carry | Push blocks and carry small objects to switches (memory). |
| M17 | Throwing | Thrown objects and knives hit targets in a line (memory). |
| M18 | Drift/hover | A hair-tail hover to cross gaps was said not to appear (page text said none); do not add it. |
| M19 | Switches and plates | Pressure and lever puzzles open gates (memory). |
| M20 | Boss fights | Bosses take four hits to defeat (confirmed), each fight has its own gimmick. |
| M21 | Lives and death | Dying plays a short reaper scene and restarts from the last point (confirmed scene, rule memory). |
| M22 | Save points | The game saves between chapters (confirmed split reason). |
| M23 | Mini-games and set pieces | Rail-like shooting, a vehicle run, a tank scene (memory). |
| M24 | Dialogue cutscenes | Long talk scenes with voices and jokes. |
| M25 | Weapon ammo | Pad weapons have limited ammo (memory). |
| M26 | Ledge grab | None (memory). |
| M27 | Targeting | Auto-targeting arrived only in the later remake (confirmed); the original has none. |
| M28 | Cash prompts | The cash count shows on screen; the barrels ask for fixed prices (confirmed). |
| M29 | Bot-based versus | Versus modes accept bots, with setting for lives and score limit (confirmed). |
| M30 | Versus score limits | Score limit and number of lives set per match (confirmed). |
| M31 | Versus pickups | Arenas hold health and weapon items, with collectable "powerups" in Race (memory for detail). |
| M32 | Four-player split screen | The versus modes use a split screen up to four (confirmed player count). |
| M33 | Versus: Beach | One team runs to an escape vehicle while the other shoots from fixed positions (confirmed). |
| M34 | Versus: Raptor | One team plays dinosaurs feeding a young one; the other plays cavemen stealing eggs (confirmed). |
| M35 | Versus: Heist | Grab the cash bag from the centre and carry it to your vault without taking damage (confirmed). |
| M36 | Versus: War | Capture the flag, or Total War where a team takes the opposing gas canister and releases it to wipe the other side (confirmed). |
| M37 | Versus: Tank | Vehicle combat with tanks and gas canisters (confirmed). |
| M38 | Versus: Race | Two versions of one course, pick up items to use on rivals (confirmed). |
| M39 | Versus: Deathmatch | Third-person shooting, score limit, lives, bots (confirmed). |

## 3. Themes and features

- Tone: crude, mocking, adult humour; swearing, bodily jokes; story is a send-up of film plots (all to redesign).
- Hub landscape with a river, a barn area, a mountain, a castle, a battlefield and a fortress (kinds only).
- Chapter themes: a farm, a rotten-music cave, a stone-age valley, a haunted house, a heist and a war.
- Non-stop sight gags with context-pad jokes.
- Voiced cutscenes between chapters.
- Four-player versus in seven modes.
- Monster-of-the-week bosses: a giant food-pile singer, a robot, a space invader.
- Cash as both score and key.
- Set-piece mini-games.
- Humour that depends on cartoon animals acting like adults; we keep the cartoon animals, tone down the crudeness (see section 7).

## 4. Level layout and count

- One hub landscape plus about 8-10 chapters, each its own long zone (count memory).
- Chapters open one by one by paying cash or finishing a task chain; the hub itself has about 6 entrances (memory).
- Each chapter is a linear chain with branches for secrets; chapters take about 30-60 minutes (memory).
- Versus: 7 modes, each with its own arena (counts memory: about 2 arenas per mode).
- The campaign runs about 10-15 hours (memory).
- The order is a main line through the hub with gates by cash; the last chapter is a war ending in the final boss (confirmed final boss in a robot suit).

## 5. Everything with AI

Replacement: the hero is a different cartoon animal (a hedgehog-like ringed-tail animal) using `h_critter`, retinted.
Health class: light = 1-2 hits, medium = 3-6, heavy = many, boss = 4 hits (confirmed rule) but each hit lands only at a vulnerable moment.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Wasps and small flying insects | Fly at the player in 2-4, dive, sting for small damage; die in one smack; light | **Gnat dart** [`wasp_swarm`] recoloured pink |
| E2 | Weasel guards (gate guards) | Stand at a gate; accept a payment to leave; hostile if attacked; light-medium | **Gate toad** [`goblin`] holding a ledger; payment gate |
| E3 | Teddy-bear thugs (hostile toys, with weapons) | Walk at the player in groups; some throw things; medium | **Plush brawler** [`plush_toy`] hostile with small clubs |
| E4 | Cavemen | Walk, club swing; carry eggs in raptor mode; medium | **Cave bruiser** [`yeti`] shrunk, with a stone mace |
| E5 | Dinosaur raptors | Fast chasers, bite, run in packs; medium | **Lizard sprinter** [`wolf`] retinted to green, no relation to raptors |
| E6 | Soldiers in grey (war chapter) | Shoot at range, take cover, throw grenades; medium | **Tin soldier** [`robot_guard`] with a toy rifle |
| E7 | Imps of fire | Small, run at player, burn on touch; light | **Cinder imp** [`imp`] |
| E8 | Zombies in the haunted house | Slow walkers, groan, swipe; medium | **Rag shambler** [`wrapped_shambler`] |
| E9 | Bats | Fly in and bite; light | **Dusk bat** [`bat`] |
| E10 | Spiders and bugs underfoot | Skitter, bite; light | **Floor spider** [`spider`] |
| E11 | Rats and mice | Run in packs; light | **Tile rat** [`rat`] |
| E12 | Large brutes (a muscled mid-boss) | Slow swings and stomps with long windups; heavy | **Barrel ogre** [`armoured_ogre`] |
| E13 | Giant dung-pile singer boss | Stationary; sings, throws projectiles, boss fight with four hits on weak points | **Mud tenor** (new model): huge stacked mud-and-straw heap that sings and hurls clods |
| E14 | Space-alien final boss | Walks in, uses a wall of lasers, mid fight changes form; four hits | **Visitor automaton** [`security_drone`] grown large; 3 phases |
| E15 | Robot mid-boss (war chapter) | Large machine; guns and a stomp; heavy; four hits at the open back | **Rust engine** [`mech_walker`] |
| E16 | Villagers / non-hostile talkers | Stand near their spots; talk; give errands | **Fieldfolk** [`h_farmer`] and [`h_builder`] |
| E17 | The reaper who appears on death | Cutscene figure; no combat | **Pale usher** [`wraith`] cutscene only |
| E18 | Versus bots: Beach attackers/defenders | Defender bots shoot from fixed posts at the nearest runner within 25 m; runner bots sprint along the safest line and swerve (memory) | Bots with weapon drops; use `s_*` presets for look |
| E19 | Versus bots: Raptor | Dino bots chase eggs holders; egg bots grab the nearest egg and flee to base | Same rules, new creatures |
| E20 | Versus bots: Heist | Grab the bag, run to vault, avoid damage; chasers hit bag holder | Bot with 3 states: fetch, carry, chase |
| E21 | Versus bots: War | Flag carriers and defenders; Total War: bots take the canister and open the valve | 4 roles: carrier, escort, defender, raider |
| E22 | Versus bots: Tank | Bots drive and fire at nearest tank, pick up gas | Tank AI with turn and fire |
| E23 | Versus bots: Race | Bots follow a path and use items on the nearest rival | Waypoint driver |
| E24 | Versus bots: Deathmatch | Bots seek weapons then enemies; flee at low health | Seek, fight, flee, pickup |

## 6. Goals and achievements

Win: finish the last chapter and defeat the last boss. Lose: run out of lives (memory). Versus: reach the score limit first.

Achievement kinds:
1. Finish the first errand.
2. Pay the first gate.
3. Open the hub's every entrance.
4. Finish each chapter.
5. Collect all cash in one chapter.
6. Use every pad weapon once.
7. Finish a chapter without dying.
8. Defeat a boss without being hit.
9. Defeat each boss.
10. Find every health upgrade.
11. Finish the story.
12. Win a versus match in each of the seven modes.
13. Win a versus match against three bots.
14. Win Deathmatch without dying.
15. Carry the heist bag to the vault four times in one match.
16. Win a race.
17. Fire a pad weapon at three targets with one use.
18. Hold the war canister for 30 seconds.
19. Swim 20 seconds in one dive.
20. Finish the story under a set time.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, hero, girlfriend, boss and all character names | Our own cartoon hero and cast; `library/prompts.json` record names |
| The film parodies (the chapter plots) | Our own genre send-ups with different sources; chapter kinds only |
| The specific chapters, their puzzle chains and jokes | New errands built from the mechanic list |
| The crude jokes, songs and swearing | Milder gags; new lyrics; none copied |
| The giant singing boss and its song | Mud tenor with a new tune |
| Cash prices (1,000, 2,110) | Our own price table in data |
| The seven versus arenas | New arenas in the same rule sets |
| The weasel guards and the barrel salesman | Gate toad and a new barrel merchant |

Not-allowed list: copy the hero or any named character; copy chapter plots, puzzle chains, jokes, dialogue or songs; copy versus maps; use any film's plot beats.

## 8. Match against what we already have

**Base:** the walking sim (`game.cpp`): third-person follow camera, walk and jump, fixed levels, goals. No combat or health there. The sandbox has combat, health, cash-like items and bots, but first person only. Versus modes and bots do not exist.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed third-person camera | `main.cpp camera` follow at `cam.offset` | 85 | Record `cam.offset` change; no clip fix needed |
| M2 Walk, run, jump | `game.cpp _move` | 80 | Data change to mover |
| M3 Melee smack | `sandbox.cpp attack` | 40 | Move to walking sim; arc test |
| M4 Context pads | None (levers only) | 15 | New trigger pad |
| M5 Pad weapons | `bow.cpp` | 25 | Third-person aim needed |
| M6 Transformations | h_* part swaps | 15 | Body swap on pad |
| M7 Health from food | `survival.cpp` food | 60 | Move health to walking sim |
| M8 Max health growth | None | 10 | Pickup raises max |
| M9 Cash | `items.json` coin pickups | 45 | Counter and HUD |
| M10 Cash gates | Gates by distance | 15 | Gate with price |
| M11 Hub world | `next` chain, fixed level | 30 | Hub with entries |
| M12 Chapters | `next` chain | 40 | Records per chapter |
| M13 Errands | Pickup + goal | 35 | Chains of tasks |
| M14 Swimming | Sandbox water | 20 | In walking sim |
| M15 Climb | Sandbox ladders | 20 | Move to walking sim |
| M16 Push and carry | None | 5 | Rigid push code |
| M17 Throwing | Arrow only | 15 | Thrown objects |
| M18 Hover | none (not in game) | 100 | Not needed |
| M19 Switches | `lever`, `pressure_plate` models | 30 | Wire to gates |
| M20 Boss fights | `_boss` unused | 20 | Four-hit boss rule |
| M21 Lives and death | `survival.cpp _die` bundle | 40 | Lives and restart |
| M22 Save | Sandbox save only | 25 | Chapter save in walking sim |
| M23 Mini-games | None | 5 | Per set piece |
| M24 Cutscenes | None (no dialogue boxes) | 5 | New text scene |
| M25 Ammo | `bow` arrows | 50 | Count per weapon |
| M26 Ledge grab | None | 100 | Not in game |
| M27 Targeting | None | 100 | Not in game |
| M28 Cash prompts | None | 15 | Price prompt |
| M29 Bot versus | Sandbox bot (one player) | 10 | Opponent bots |
| M30 Score limits | None | 10 | Match rules |
| M31 Versus pickups | Pickups | 30 | Arena drops |
| M32 Four-player split screen | None | 0 | AI replaces players; one screen |
| M33 Beach | None | 5 | Arena rule set |
| M34 Raptor | None | 5 | Arena rule set |
| M35 Heist | None | 5 | Carry-and-score rule |
| M36 War | None | 5 | Flag or valve rule |
| M37 Tank | None (no vehicles) | 0 | Vehicle code |
| M38 Race | None | 0 | Vehicle and track code |
| M39 Deathmatch | None | 10 | Bots and spawn |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Wasps | `wasp_swarm` model, no flying AI | 30 | Add flyer AI |
| E2 Gate guards | Villagers | 30 | Payment trade |
| E3 Teddy thugs | `zombie` AI hostile | 60 | Data change and model |
| E4 Cavemen | `zombie` | 60 | Data change |
| E5 Raptors | `wolf` | 65 | Data |
| E6 Soldiers | `skeleton_warrior` ranged | 55 | Cover missing |
| E7 Imps | Hostile | 60 | Data |
| E8 Zombies | `zombie` | 80 | Data |
| E9 Bats | Flyer motion, no AI | 30 | Flyer AI |
| E10 Spiders | `giant_beetle` climber | 65 | Data |
| E11 Rats | Hostile | 60 | Data |
| E12 Brutes | Boss attacks | 40 | Windups exist |
| E13 Mud tenor | None | 15 | New boss |
| E14 Visitor | None | 15 | New boss |
| E15 Rust engine | None | 15 | New boss |
| E16 Fieldfolk | `h_farmer` villager | 60 | Errand dialogue |
| E17 Pale usher | None | 10 | Cutscene |
| E18-E24 Seven bot kinds | Sandbox bot | 10 each | New bot rules; list below |

Score for E18-E24 counted as seven rows at 10.

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Hub plus chapters | `next` | 35 | Records |
| F2 Cash gating | None | 15 | Price gates |
| F3 Tone and gags | None | 5 | New writing |
| F4 Voiced cutscenes | None | 0 | Skip; text only |
| F5 Seven arenas | None | 5 | Maps |
| F6 Chapter themes | Library of props | 55 | Props exist, levels hand-built |
| F7 Run length | N/A | 50 | Fewer chapters |

Counts: mechanics 39, AI 24 (E1-E17 plus 7 bot rows), features 7 = 70 rows. At 80 or more: M1, M2, M18, M26, M27, E8 = 6 of 70 (9%).

## 9. To build (everything under 80)

Code:
1. Combat, health and enemy AI in the third-person walking sim: melee arc, health, hostile creatures (lifts M3, M7, M21, E3-E12).
2. Context pads with timed tools and one-use weapons, ammo (M4-M6, M25, M17).
3. Cash counter, gate prices, hub with entries, chapter chain and save (M9-M13, M22, F1, F2).
4. Boss framework with four vulnerable moments (M20, E13-E15).
5. Versus match layer: rules for seven modes, bots, score limits, arenas (M29-M39, E18-E24, F5).
6. Vehicles and a tank/race mode (M37, M38).
7. Text cutscenes with a talk box (M24, F4).

Model / art:
- Mud tenor boss, visitor automaton, rust engine, pale usher, gate toad (E13-E15, E17, E2).
- Picture wanted: the pad prop; the seven arena sketches.

## 10. Not verified

Looked up: Wikipedia (single-player structure, gameplay, versus modes); web-search summaries from other pages.
Fandom and others refused. Still from memory: chapter count, health bar size, lives, bot behaviours, run length, arena counts, weapon ammo, swing chain count.
Read in our project: `WHAT_WE_HAVE.md` only.
Doubt: the page said the hair-tail hover is not in this game; kept out. Trademark behaviours: context pads; kept, with new look.
Edition: the original 2001 console release only; the later remake's auto-target and zoom are excluded.
A search result carried text addressed to an AI; ignored.
