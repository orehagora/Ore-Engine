# Breakdown: Thief: The Dark Project (1998, single-player campaign; the original release, not the later Gold re-release)

Facts came from Wikipedia and a mirror of it (equipment, light gem, noise, difficulty, enemy kinds, mission count) and web-search summaries of guides and reviews (alert behaviour, hit counts). Fandom, StrategyWiki and GameFAQs refuse automated reads, so mission and creature numbers found only there are marked "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A first-person stealth game in a dark late-medieval city. You play a master thief who breaks into mansions, prisons, crypts and cursed ruins to steal things. You are weak in a fight, so you win by staying out of sight and out of earshot: you read a light gem on the screen that says how visible you are, you pick surfaces that make little noise, you put out torches with water, hush floors with moss, climb with rope arrows and knock guards out from behind. Each mission is one large, interlinked level with a set of objectives (steal an item, reach a place, do not kill anyone on harder settings) and loose loot to collect. What cannot be removed: the visibility meter tied to real light levels, noise that depends on floor and speed, AI that notices and searches in stages, the non-lethal knockout, and the toolkit of arrows and gadgets that change the level (dark, quiet, climbable).

## 2. Mechanics

**Camera and view**
1. **First person**: view from the thief's eyes, mouse look, a held weapon or the drawn bow in the lower part of the screen; leaning is possible in the original (memory).
2. **Light gem**: a gem on the HUD shows how visible you are; brighter means easier to spot (verified by Wikipedia). A review says it has no grey middle step (search summary).
3. **Inventory bar**: a cycling list of tools and arrows with counts (memory).

**Movement**
4. **Speeds and stances**: creep, walk and run (run is loud); crouching and creeping are quieter (verified for noise, numbers memory). Speed values are not stated in any page read.
5. **Jump and mantle**: a jump and a ledge-mantle to pull up onto edges (memory).
6. **Climbing**: ladders, and rope arrows that make a climbable rope on wooden surfaces (verified).
7. **Swimming**: water can be crossed; air runs out under water (memory).
8. **Fall damage**: a long drop hurts (memory).

**Stealth**
9. **Surface noise**: soft floors (carpet, grass) are quiet; metal and tile are loud (verified). Your own sound level drives what guards hear.
10. **Moss arrow**: covers a floor patch with plants that muffle footsteps (verified).
11. **Water arrow**: puts out fire and torches, which makes shade, and washes away blood (verified).
12. **Dark and shadow**: staying in shade keeps you hidden, but a guard very close in front can still notice you (verified).
13. **Throwing and lures**: thrown objects make noise to draw guards away (verified); noisemaker arrow does the same (search summary).
14. **Hiding bodies**: knocked-out or killed bodies raise alarm if a guard sees them (verified); bodies can be carried (memory).

**Combat**
15. **Blackjack**: knocks out humanoids; does not work on alerted ones (verified, alerted rule from a guide summary).
16. **Sword**: kills humanoids; three attacks and a parry; the thief is weak and takes hits badly (verified). A guide summary says a guard takes about five or six sword hits to kill and a guard kills you in about two hits; I mark those hit counts (memory) because the source version is not clear.
17. **Bow**: broadhead arrows for damage (memory); fire arrow relights torches and hurts creatures a lot (verified).
18. **Flash bomb**: briefly stuns people nearby (verified). Mines and gas arrows exist (memory).
19. **Potions and food**: health potion, breath potion, food (verified as a category; exact potions memory).

**Resources and tools**
20. **Lockpicks**: pick locks on doors and chests; two pick kinds, one for each lock kind (memory).
21. **Keys, doors, buttons, levers**: found keys open doors; levers and pressure traps (memory).
22. **Loot**: coins, gems, goblets and the like with a point value each; harder settings need a minimum share of the level's loot (verified: "set share of the loot").
23. **Between missions**: loot is turned into equipment purchases; unused items and loot do not carry over (verified).
24. **Readables**: books and scrolls with lore and level clues (verified).

**Progress and rules**
25. **Difficulty settings**: three; harder ones add objectives (no killing humans, loot goal), lower your health and make NPCs more sensitive (verified).
26. **Fail**: dying or failing a key objective fails the mission; you reload or replay (verified). Saving anywhere is allowed (memory).
27. **Objectives**: a list, some of which change as you play (verified).

## 3. Themes and features

- **Tone**: gloomy, quiet, low-lit; a city where three groups pull in different directions (a hammer-and-order sect, a nature cult, a thieves' fence) and a creeping supernatural thread (undead, beasts, spirits) that turns the later missions into survival horror (verified for the horror turn).
- **Setting**: one city seen through its mansions, a prison, a cathedral-like temple, a mage tower, caves, a ruined city and a final haunted structure (memory). Our version: a lantern-lit port city with an equally varied set of break-in targets.
- **Sound as design**: footsteps tell you the floor; guards chatter and whistle so you can find them (verified).
- **Modes**: campaign only; no multiplayer in the original (memory).

## 4. Level layout and count

- **Count**: 12 missions in the original; the later Gold release has 15 (verified, Wikipedia). We break down the 12.
- **Style**: each mission is one big connected space (a manor, a prison, a crypt complex, caves) with several floors, locked rooms and 2-4 routes to each goal (roof, sewer, front door, vent) (memory). Rooms have both lit and shadowed areas with torches you can douse. Loot sits off the main path.
- **Structure**: a short briefing, then a free-roam level; one goal item and several side goals; return to the start point to finish (memory). Some missions have no guards at all but monsters.
- **Pacing**: early missions are human-only break-ins; the middle adds the sects' guards and a prison; the last third turns to undead and creatures with fewer places to hide and fewer humans (memory).
- **Gates**: keys, locks and trapped doors gate rooms; objective order is mostly free (memory).
- **Run length**: 20-60 minutes a mission, 12 missions (memory).
- Not recorded: any specific mission map, route, puzzle chain or item list.

## 5. Everything with AI

Health class: light = dies in 2-4 hits, medium = 5-10 hits, heavy = 10-20. Hit counts for humans from a guide summary (verified-as-summary); the rest (memory). "Notices" = how it finds you. All replacements are new looks; models from WHAT_WE_HAVE in brackets. Alert ladder shared by humans (verified in kind, step count memory): calm, suspicious (turns toward a sound or sight, then goes back), searching (walks to the last known spot and sweeps, checks hiding places), hunting (sees you: alarm, attacks, calls others).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | City watch guards (sword) | Patrol a fixed route or stand post; notice by sight in light within about 15 m (memory) and by sound (verified); the alert ladder above; raise an alarm that makes others come; badly hurt ones flee to find help (verified); can be blackjacked from behind while unalerted; medium health, about two hits kill you. | **Lamp warden** [`robot_guard`]: tall boxy machine with a lantern chest and a brass cudgel arm; same patrol and alert rules. |
| E2 | Archer guards | Same senses; keep distance and shoot arrows from range; retreat when you close in (memory). | **Dart warden** (new model): small tripod lantern-machine with a dart tube. |
| E3 | Servants and civilians (unarmed) | Run for help when they see you or a body (verified); never fight; flee through doors; knock out in one hit; light health. | **Pantry goblin** [`goblin`]: small hunched worker with a tray; runs for a warden. |
| E4 | Hammer-sect priests / elite temple guards | Armoured melee; slower but heavy hits; priests also fight and are tougher; patrol in sets (memory); medium-heavy health (about four hits for a priest, guide summary). | **Gearsworn** [`knight_enemy`]: dark plate knight; guard-break slow swings; same patrol rules. |
| E5 | Nature-cult fighters | Hide in forest-like ruins and ambush from foliage; fast melee; notice by sound; medium health (memory). | **Thornling** [`mushroom_walker`]: knee-high toadstool fighter that blends into moss. |
| E6 | Zombies | Slow shambling, hit hard on contact, notice by sound and by closeness (not light); do not flee; heavy health; holy water hurts them most (memory). | **Wrapped shambler** [`wrapped_shambler`]: bound-head gaunt figure; slow; hit by a "salt flask" for big damage. |
| E7 | Ghosts and haunts | Float or walk in graveyards and crypts; haunts are fast, scream and teleport short ranges; melee hit builds fear; weak to holy water; can pass some walls (memory). | **Pale drift** [`ghost`] (floating); **Hushveil** [`wraith`] (the fast one, short blink). |
| E8 | Beast type A (large rooting biter) | Lunges at you, ignores light, hunts by sound; medium-heavy; one leap attack; flees when low (memory). | **Gristle runner** [`alien_crawler`]: eyeless four-legged crawler; lunge and retreat. |
| E9 | Giant spiders | Ambush from ceilings and corners; poison bite with delay; fast; medium health (verified as a creature kind; numbers memory). | **Dusk beetle** [`giant_beetle`]: low climbing beetle, bite builds venom; climbs wall. |
| E10 | Ape-like creatures | Large, strong, fast; notice by sound; two heavy swings; medium-heavy (memory). | **Mossback** [`orc_brute`]: hunched brute with a root club. |
| E11 | Frog-like spitters | Hop and spit a ranged blob; ignore you in the dark; medium (memory). | **Bog slime** [`slime`]: hopping jelly that spits globs in an arc. |
| E12 | Amphibian clawed hunter (crayman) | Lives near water; fast swim and bite; hunts by sight and sound; medium (memory). | **Snapping clam** [`snapping_clam`]: giant clam that hops from the water edge and bites. |
| E13 | Fire elementals | Float; burn anything near; immune to fire arrows; hurt by water arrows; heavy health; found only in one late area (memory). | **Hover bell** [`hover_mine`]: floating bronze bell wreathed in sparks; water flask is the weapon. |
| E14 | Final-act antagonist (a trickster god in human shape) | Scripted: appears at the end as a confrontation or chase, not a fair fight (memory). | New model: a tall figure of stitched cloth with antlers; scripted only. |
| E15 | Ambient animals (rats, cats) | Run away; used for atmosphere and noise (memory). | **Rat** [`rat`]. |

## 6. Goals and achievements

- **Goals**: steal the mission's key item, reach a place, do not be seen (some missions), do not kill (harder settings), collect a loot share (harder settings), come back to the start (verified for the kinds; exact goal lists memory).
- **Win**: finish all objectives and leave. **Lose**: die, or fail a key objective such as being seen or killing a person where forbidden (verified).

Achievement kinds (our words): 1. Finish a mission without being seen. 2. Finish without a single knockout. 3. Finish without a kill. 4. Finish with every loot item. 5. Douse ten lights in one level. 6. Cross a loud floor silently with moss. 7. Knock out five guards. 8. Climb a rope arrow to a high ledge. 9. Hide a body before it is seen. 10. Pick twenty locks. 11. Survive the undead without a fight. 12. Use a flash bomb to escape. 13. Lure a guard away with a thrown object. 14. Finish on the hardest setting. 15. Finish in under half the usual time. 16. Read every note. 17. Open a shortcut from the far side. 18. Reach the end with all supplies unspent.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Thief", "The Dark Project", the hero and his name | Working title "Lamplight Burglar", player is an unnamed climber (title in the record) |
| The city, its factions, their names and symbols | A port city with three rival guilds, all new names (record text) |
| Each mission's map, story, characters, dialogue, item and loot lists | New levels drawn from building blocks: mansion, jail, vault, crypt, caves, ruin |
| The antagonist and the plot | A scripted new figure (E14) and a different story |
| Specific named arrows, items, books | Generic: water flask arrow, moss arrow, rope arrow, noise arrow, flash bomb |
| Voices, music, ambient tracks | Our `music_walk` and `ambience` ids; new tracks needed |

Not-allowed list for a builder: no mission, map, route or puzzle chain of the original; no faction names, symbols, hero or villain; no lore text or book text; no original voice lines or music; no specific loot list.

## 8. Match against what we already have

Base it would run on: the block sandbox (it is the only base with creatures, a bow, light levels and first person). A walking-sim base has none of the combat or AI. Scores below are for the block sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | sandbox first person, hand item | 85 | Held lantern or tool graphic only |
| M2 Creep / walk / run / crouch with noise per speed | walk speed only | 35 | New stances, speed and a noise number per stance |
| M3 Jump | sandbox jump 1.25 m | 80 | Tune to Thief jump height |
| M4 Mantle | none | 5 | New code: grab edge and pull up |
| M5 Ladders and rope | ladder blocks 2.6 m/s | 70 | Add a rope that appears when an arrow hits wood |
| M6 Light gem | `light_level` and torches exist; no HUD gem | 35 | HUD gem fed by the player's cell light |
| M7 Surface noise | footstep sounds by block (3 kinds) | 25 | Noise number per block kind that AI can hear |
| M8 AI hearing | none (sensing 16 m, no hearing) | 0 | New: noise events with radius |
| M9 AI alert states | one-step chase | 10 | New alert ladder with last-known-spot search |
| M10 Blackjack knockout | none, backstab 5 | 5 | Angle test plus a locked "downed" state |
| M11 Sword and parry | melee 0.45 s, no parry | 40 | Three swings and a parry window |
| M12 Bow, broadhead | bow with draw, 2-8 damage, sticks in blocks | 60 | Same bow; small data changes |
| M13 Water arrow | none; no fire to douse | 10 | Torch block that can go out; light recalculated |
| M14 Fire arrow | no fire | 15 | Torch relight and a burn effect |
| M15 Moss arrow | none | 0 | Block patch that sets the floor noise to quiet |
| M16 Rope arrow | none | 0 | Spawn a ladder column on a wood block |
| M17 Noise arrow and throws | none, no throwing | 0 | New projectile that emits a noise event |
| M18 Flash bomb | area attack (data) with no stun | 25 | Area stun state for creatures |
| M19 Lockpicks | none | 0 | Lock state on doors and chests plus a pick timer |
| M20 Keys and doors | placed doors open and shut; no keys | 30 | Key items open matching doors |
| M21 Loot and values | coins and gems as pickups in walking sim | 30 | Value on items plus a loot total |
| M22 Shop between missions | villager swap list | 25 | Shop screen with loot as currency |
| M23 Difficulty objectives and health | record data, tune.json | 30 | Per-record objective set and health scale |
| M24 Inventory cycle | 9-slot hotbar | 60 | Add arrow and gadget slots |
| M25 Health, fail and reload | health 20, death bundle | 50 | Fail the mission instead of respawn |
| M26 Save anywhere | sandbox save every 60 s | 55 | Quick-save key |
| M27 Readables | scroll pickups, no reading UI | 15 | A text panel |
| M28 Bodies and carrying | none | 0 | Carry state, drop |
| M29 Swimming and breath | flowing water, no depth | 35 | Water volume plus an air bar |
| M30 Fall damage | after 3.5 m | 75 | Data only |
| M31 Torches that light and go out | torches, no off state | 25 | State on the torch block |
| M32 Potions | food only | 40 | Healing and breath items as data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Guards | hostile with 1 m melee, 16 m sense | 30 | Patrol, sight cone, alert ladder |
| E2 Archer guards | ranged (bolts, 6-11 m) | 45 | Needs sight and retreat |
| E3 Servants | passive flee | 40 | Run for help and trigger alarm |
| E4 Elite guards | hostile with data attacks | 40 | Heavy slow attacks |
| E5 Ambushers | hidden creatures | 15 | Hide state and ambush trigger |
| E6 Zombies | hostile walker, `wrapped_shambler` model | 55 | Sound-only sensing; holy water weakness |
| E7 Ghosts and haunts | `ghost` model; no wall pass | 20 | Wall-pass and blink |
| E8 Lunging beast | hostile + `alien_crawler` | 55 | Leap attack in data |
| E9 Spiders | climber `giant_beetle`, no poison | 50 | Poison status |
| E10 Apes | hostile + `orc_brute` | 60 | Data only |
| E11 Spitters | ranged | 50 | Arc shot and hop |
| E12 Water biters | no swim | 20 | Swim and water edge |
| E13 Fire elementals | no fire; `hover_mine` flyer | 20 | Water damage rule |
| E14 Final antagonist | boss slot (code only) | 20 | Scripted phase |
| E15 Ambient animals | passive flee | 80 | Data only |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Twelve missions in a chain | `next` chain, no record uses it | 35 | Records and a chain; gets sandbox enemies |
| F2 Large multi-floor interiors | 48-block-high voxel, hand-build with block editor | 35 | Needs many hand-built levels |
| F3 Briefing and objectives screen | menu text | 25 | Objective panel |
| F4 Loot counter and timer | none in sandbox | 15 | HUD number |
| F5 Dark lighting and torches | light 0-15, omni torches | 75 | Add flicker and shadow rooms |
| F6 Crypts, mansions, caves look | template biomes, textures, props | 70 | Data and props |
| F7 PS1 look | PS1 renderer | 90 | Already there |
| F8 Footstep and ambience sound | 54 sounds, 3 floors | 65 | Add a metal and tile footstep |
| F9 Achievements | per-game list, stats | 85 | Data only |
| F10 Mission-fail screens | game over sound only | 25 | Screen |
| F11 Auto-player can play stealth | bot never sneaks | 5 | New stealth bot goal |
| F12 Level editor for creature spawns and goals | none places creatures or goals | 15 | Editor tools |

Counts: 32 + 15 + 12 = 59 rows; at 80 or more: M1, M3, E15, F7, F9 = 5 of 59 (8%).

## 9. To build (everything under 80)

**Code**
1. **Stealth sensing set** (lifts M6, M7, M8, M9, E1-E5): noise events, light-gem input, sight cones, alert ladder with search.
2. **Stances and noise** (M2, M7): creep, walk, run, crouch with a number each.
3. **Knockout and bodies** (M10, M28): backstab angle, downed state, carry, found-body alarm.
4. **Arrow kinds** (M13-M17, M31): water, fire, moss, rope, noise arrows; torch states.
5. **Locks, keys, loot values** (M19-M21, M22): lock timer, key matching, value totals, shop.
6. **Mission layer** (F1, F3, F4, F10, M23, M25): objectives, difficulty set, fail, chain, loot HUD.
7. **Mantle and swim depth** (M4, M29).
8. **Creature extras** (E7, E12, E13): wall pass, swim, fire and water rule.
9. **Stealth bot** (F11) and editor creature placement (F12).

**Model / art**
1. Tripod lantern gunner (E2); stitched antler figure (E14); a stalking-hall set of pieces (dim hall, vent, rope hook).
2. picture wanted: a lit and a shadowed corridor side by side, to tune the light gem.
3. picture wanted: a silent-floor patch with moss on tile, for the moss arrow.

## 10. Not verified

- **Looked up**: Wikipedia and a Wikipedia mirror (release year, camera, tools, arrow kinds, light gem, noise, difficulty, enemy kinds, alert behaviour, mission count 12 vs 15), and web-search summaries of guides (arrow descriptions, guard hit counts, floor noise).
- **Still from memory**: every number in section 5 except hit counts and every creature statistic; the creeping, walking and running speeds; the potion list; mission length; mines and gas arrows; leaning; lock kinds; save anywhere; creature behaviours for the beast types, ghosts, fire elementals.
- **Fact refused**: Fandom and StrategyWiki would not be read, so no per-creature or per-mission pages were checked.
- **Edition**: kept to the original 12 missions; Gold's three added missions are not used.
- **Our project**: scores read from WHAT_WE_HAVE only; the code was not opened.
- **For the owner**: the antagonist is a trademark-like figure (E14); mechanics kept, look and name replaced.
