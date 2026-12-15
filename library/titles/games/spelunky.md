# Breakdown: Spelunky (2012 remake "HD", single player; the 2008 freeware original and Spelunky 2 are not covered)

Facts looked up on Wikipedia, a Steam community guide, search-result summaries of the Spelunky fandom wiki, Giant Bomb and
trophy guides, and Darius Kazemi's level-generator write-up (tinysubversions.com). Fandom itself refuses automated reads.
Our own side comes from `library/titles/WHAT_WE_HAVE.md`. Numbers marked "(memory)" were not confirmed.

## 1. Core idea

A short, brutal, random run. You drop into a fresh cave made of a 4 x 4 grid of room templates, find the exit, and go
down, with 4 hearts, 4 bombs and 4 ropes for the whole run. One death sends you back to the start and every cave is new.
Everything is a small physical system that can combine (a bomb frees a damsel, a thrown rock sets off a trap, a
shopkeeper turns on you). Cannot be removed: 2D side view, tile-exact movement, a new level every time, permadeath, and
items and enemies that interact with each other.

## 2. Mechanics

### Camera and view
- **Side view of one level**: the whole level (4 x 4 rooms of 10 x 8 tiles, so 40 x 32 tiles) scrolls under a fixed 2D camera.
- **Darkness in some levels**: a lit radius round the player and torches; a dark level is a modifier of the level.

### Movement
- **Run, jump, crouch, look up and down**: tile-exact feel, short fixed jump, no air control tricks beyond a short hang.
- **Ledge grab and pull-up**: reach a block edge and hang; up pulls you onto it (memory for exact reach).
- **Ladders and ropes**: climb up and down; a rope is thrown straight up and stays as a climbable line (4 at the start).
- **Falling**: a drop costs 1 heart (looked up); spikes and some traps kill outright regardless of hearts.
- **Gear that changes movement**: spring shoes (higher jump), spike shoes (stomp harder), climbing glove (cling to walls),
  cape (glide), jetpack (burn fuel to fly), parachute, pitcher's mitt (catch and throw further).

### Combat
- **Whip**: the starting melee; short reach in front, small damage (memory: 1).
- **Jump stomp**: landing on an enemy deals 3 damage, enough to kill over half of all enemies (looked up).
- **Throwing**: any held thing (rock, pot, damsel, dead body, torch) can be thrown to hurt or trigger.
- **Bombs and ropes**: bombs blow up earth and enemies after a short fuse; sticky bombs stay on what they hit.
- **Guns and special weapons**: machete (stronger melee), shotgun, boomerang, web gun, freeze ray, teleporter, camera, mattock.
- **Enemy hit**: most hits take 1 heart, some take 2 or more; hearts do not come in halves (looked up).

### Resources and items
- **Gold and gems**: embedded in the walls and carried by creatures; score and the money for shops.
- **Hearts**: 4 at the start; healing from kissing a rescued damsel (+1), Royal Jelly (+4), the Kapala (+1 per 8 blood drops) (looked up).
- **Ankh**: a once-per-run revive with 4 hearts (looked up).
- **Crates and chests**: random supplies; chests need a key from a pot or enemy (memory).
- **Idols**: a heavy treasure on a trap pedestal; lifting it sets off a trap (boulder in the Mines, collapsing ceiling in the Temple) (looked up).
- **Damsel**: carried to the exit for a heart; can be thrown, sold, or sacrificed on an altar for an item; two sacrifices give the Kapala (looked up).

### World rules and time
- **Level generation**: 4 x 4 grid; a solution path from top to bottom that can be walked with no ropes or bombs; random
  filler rooms off the path (looked up, Kazemi). The start is in the top row and the exit in the bottom row.
- **Destructible terrain**: most dirt can be blown up; some bedrock and the level edge cannot.
- **Ghost timer**: about 2.5 minutes into a level a slow ghost appears and kills on touch (looked up); it chases forever.
- **Shops**: hidden and open shops with a shopkeeper, many kinds (below).
- **Liquids**: water in Jungle levels and lava in the Temple; lava can be drained by bombs; it spawns fire creatures.
- **Secret routes**: a hidden Jungle market, a graveyard route to a castle, an Ice Caves tower to a space area, a golden city,
  and Hell behind the final boss (looked up).
- **Tunnel man**: an NPC who unlocks shortcuts so a run can start at a deeper area (looked up).

### Saving and UI
- **HUD**: hearts, bombs, ropes and money across the top; a time shown on the end screen (memory).
- **Shortcuts and unlocks**: unlocked characters (the damsel and others) and shortcut starts persist; a run itself is not saved.
- **Death**: back to the start screen; there is no checkpoint inside a run.
- **Daily or seeded runs**: not in the 2012 game (memory). Local co-op and deathmatch for up to four with nine characters (looked up, console builds).

## 3. Themes and features

- Mine caves: dirt, wooden props, powder kegs, boulders; the gentle first area.
- Overgrown jungle: vines, water, tiki traps, large animals and a pocket of rushing water.
- Frozen caves: slippery floors, ice monsters, a crashed space craft.
- Ancient temple: stone block traps, lava, big ancient guardians, and the one big boss room.
- Hell: a fire and lava area behind the boss with a final king.
- Tone: jokey adventure with sudden death; treasure hunt in a danger cave.
- Modes: single run, co-op, deathmatch, a level editor in the 2008 version (not covered).

## 4. Level layout and count

- **Count**: 4 main areas of 4 levels each (Mines 1-1 to 1-4, Jungle 2-x, Ice Caves 3-x, Temple 4-x) then Hell as a fifth
  area of 4 levels with its final king in 5-4. The last Temple level (4-4) is always the boss room, so the Temple has only
  3 ordinary levels (looked up).
- **Level**: 40 x 32 tiles in a 4 x 4 grid, entrance on top, exit at bottom, one guaranteed walkable path, filler rooms and
  hand-made room templates that fit the four kinds (drop, landing, corridor, side) (looked up).
- **Variants of an ordinary level**: a snake pit (Mines), a graveyard and rushing water (Jungle), a dark level, a vault with
  gem chests under a shopkeeper (looked up).
- **Pacing**: Mines teaches (little danger), Jungle adds water and gathering hazards, Ice adds big hitters and lasers, Temple
  adds traps and lava; each area ends on a harder level with its mini-boss more or less (the guide names Anubis on 4-1, the
  Queen Bee, Yeti King, Alien Lord, Old Bitey as optional bigger enemies).
- **Gates**: no gate except the exit and the secret items for the secret areas: Ankh + Hedjet + Sceptre + Book of the Dead for Hell
  (looked up). Run length: one run at best about 20 minutes in experts' hands (memory); a new player dies in 5.

## 5. Everything with AI

Health class: light = dies to a stomp or whip hit or two, medium = 3-6 hits, heavy = many hits or needs bombs.
Replacement models are named from WHAT_WE_HAVE; any look-alike of the original is avoided.

### Regular enemies

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Snakes (plain) | Patrol a platform back and forth, bite on touch for 1 heart, light health, turn at ledges; harmless if not touched. | **Nubworm** [`spore_puff`]: squat warty puffball that rolls left and right. |
| E2 | Cobra | Like E1, plus spits a poison glob at range every few seconds that adds damage over time. | **Spit toad** [`snapping_clam`]: ribbed clam that opens and flicks a green glob. |
| E3 | Bats | Hang from the ceiling; wake when you walk under, then dive and flap in a curve, bite for 1; light health. | **Ember mote** [`fire_sprite`]: small flame wisp that hangs from the ceiling and swoops. |
| E4 | Small spiders | Cling to ceilings and drop when you are below, then jump at you in unpredictable hops; light health; worst when in the dark. | **Drop shrew** [`rat`]: low pear-bodied rodent that falls from ledges and hops erratically. |
| E5 | Spinner spiders and giant spiders | Spinner sits in a web and swings on a thread; giant spider drops, shoots webs, does 2 hearts, medium health; drops a paste item. | **Thread weaver** [`spider_queen`, scaled x0.5]: bloated armoured spinner on a line; spits sticky webs. |
| E6 | Skeletons (Mines pits, Temple) | Walk and stop; fall apart when hit and rebuild? (not in HD; they stay down) (memory); touch hurts for 1; light health; may carry a bone or rock. | **Rattle walker** [`wrapped_shambler`]: gaunt cloth-bound walker; pushed apart by a hit. |
| E7 | Scorpions | Low walker with a stinger; 2 HP (looked up); poisons on touch (memory); patrols. | **Spikeback** [`crab`]: wide flat crab with spiky shell, patrols low. |
| E8 | Cavemen | Walk; when they spot you in line they charge and club for 1; stomp kills; may be dropped from rock. | **Brow lug** [`goblin`]: hunched goblin that rushes in a straight line. |
| E9 | Tiki men | Throw a boomerang that returns; stand on platforms; light-medium health. | **Hoop thrower** [`imp`]: small imp flinging a returning ring. |
| E10 | Frogs, fire frogs, giant frogs | Frogs hop at you; fire frogs explode on being hit; giant frogs medium-heavy, need spike shoes or bombs to stomp (looked up). | **Plunk** [`snow_slider`]: round stout bird that bounces; a red variant bursts; a giant variant needs bombs. |
| E11 | Piranha and Old Bitey | Piranha swim in water, bite for 1 when you swim in; Old Bitey is a large fish boss in the rushing-water level. | **Pondnip** [`fish`]: lunging pond fish; the large one is a scaled `fish`. |
| E12 | Killer bees and queen bee | Swarm flyers that sting for 1; queen has heavy health, sits in a hive and drops healing jelly; needs bombs or spike shoes. | **Buzz clutch** [`wasp_swarm`]; queen is a scaled `wasp_swarm` on a hive prop. |
| E13 | Snail | Slow crawler that blows a bubble for 1 heart (looked up). | **Slow shell** [`giant_beetle`, scaled x0.5]. |
| E14 | Monkeys | Cling to walls and ceilings, jump onto you and steal an item then flee; light health. | **Thief imp** [`gargoyle`, scaled x0.5]: grabs and runs. |
| E15 | Jiang Shi and vampires | Hop with arms out; do 1; vampires leap and drop a cape; medium health. | **Hop husk** [`haunted_armour`]: stiff empty armour that hops. |
| E16 | Mantraps | Rooted plant; instant kills if you are in reach, immune to jump attacks (looked up); bomb it. | **Gulp stalk** [`carnivorous_plant`]. |
| E17 | Yeti and Yeti King | Yeti: 3 HP (looked up); cannot be whipped (looked up); walks, punches, jumps; King has heavy health and drops items. | **Frost lump** [`armoured_ogre`, scaled x0.6, retinted pale blue] for the ordinary one; the king is the full-size `armoured_ogre`. |
| E18 | UFOs, aliens and alien lord | UFO fires a beam and crashes; alien walks and shoots; lord has a reflective shield and a jetpack drop behind him (looked up). | **Hover pod** [`security_drone`] and **Glint walker** [`robot_guard`]; the lord is `mech_walker`. |
| E19 | Mammoth | Large; ice blasts; sometimes drops a freeze ray (looked up). | **Floe walker** [`stone_golem`, retinted white]. |
| E20 | Hawk men, croc men | Hawk man swoops and jumps; croc man teleports when hit (looked up). | **Dart bird** [`bird`, scaled x1.2] and **Blink gator** [`sewer_gator`] teleporting. |
| E21 | Magma men | Immune to normal attacks, spawn from lava, walk and damage on touch (looked up). | **Slag walker** [`voidling_small`, retinted red]; only bombs and water harm it. |
| E22 | Scorpion flies, mummies | Fly in a pattern; mummies vomit a bug attack and drop a heart if the player holds the Kapala (looked up). | **Wing grub** [`wasp_swarm`, single] and **Dust shell** [`wrapped_shambler`, retinted]. |
| E23 | Anubis (Temple mini-boss, 4-1) | Floats, casts a blast and summons; drops a sceptre; takes two sticky bombs (looked up). | **Sky jackal** [`wraith`]. |
| E24 | Shopkeepers | Calm; get angry when you steal, damage the shop or bomb them; then faster and jump higher than you, have lots of health and a shotgun (looked up). | **Stallkeep** [`h_builder`, a streamer kit body] with a scatter gun prop. |
| E25 | Ghost | Appears at about 2.5 min per level, drifts slowly toward you, touch kills, cannot be hurt (looked up). | **Hourwisp** [`ghost`]. |

### Bosses

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Olmec (4-4) | A huge stone head that slams down onto the floor, then jumps to the player; the only way to win is to make it fall into the lava pit under the floor to open the exit; no time limit (looked up). | **Plug Colossus** [`idol_head`, huge, scaled x4 and made mobile]. |
| B2 | King Yama (5-4, Hell) | Final boss in a throne room with fists and fire; hard to hit; defeating him is the "hard way" win (looked up). Exact health and pattern: memory. | **Cinder King** [`armoured_ogre`, retinted ember]. |

### Ally and others

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Damsels | Walk, can be picked up and carried; scream; heal you by a kiss at the exit; can be thrown. | **Lost pilgrim** [`h_farmer`, calm]. |
| A2 | Hired hand | An AI partner for rent in a shop; follows you and fights (looked up). | **Rented guide** [`s_worker`]. |

## 6. Goals and achievements

Reach the exit of every level, collect gold, and finish the Temple; the hard way beats the Hell king. Lose by dying with
no Ankh; no lives.

Achievement kinds: first level; first death; reach each area; kill with a stomp; kill with a thrown rock; kill with a bomb;
rescue a damsel; rescue five; get through without bombs; get through without gold; steal from a shop and survive; buy the
Ankh; use the Ankh; beat the boss; open each secret area; drop Olmec into lava; complete all area shortcuts; die to each
trap kind; carry an idol out; finish with only the starting kit; finish a no-damage run.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Spelunky title, "the Spelunky guy" and every named character | A new explorer character from the streamer kit (`s_hero` etc.) |
| Every enemy name and look (section 5) | The replacement models above |
| Olmec, King Yama, Anubis, Ankh, Hedjet, Sceptre, Kapala, Udjat Eye, Book of the Dead | Different names and shapes, same effects |
| Damsel (the pink-dressed rescue figure) | A different rescue character |
| Specific room templates and every level of the original | New handwritten templates we draw |
| The soundtrack | New audio |

Not allowed: copying the original's rooms, level maps, secret routes, names or music. Use only the rules and counts above.

## 8. Match against what we already have

Base: the closest is the block sandbox (voxel, first person) or the walking sim (third person); neither has a 2D side view.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Side-view camera | `cam.offset` and `mover.lock` in walking sim (no record uses it) | 25 | Test the lock; no bounds or look-ahead |
| 2 Run, jump | walking-sim mover | 60 | Sprite tweaks, add a hang time |
| 3 Ledge grab, ladders, ropes | sandbox ladders | 25 | Ropes spawned as ladder blocks; no ledge grab |
| 4 Fall damage | sandbox fall damage | 40 | 1 heart per fall, a lethal case |
| 5 Whip and stomp | sandbox melee (crosshair) | 20 | New melee box and a stomp check |
| 6 Throwing | none | 0 | Hold, throw, hit |
| 7 Bombs, destructible terrain | `breaks_blocks`, `area` attack | 40 | Thrown bomb with a fuse, uses block removal |
| 8 Ropes | none | 15 | A climbable line spawned in a column |
| 9 Hearts, damage | `survival.cpp` 20 hit points | 55 | 4 hearts, no halves |
| 10 Ghost timer | none | 0 | A timer spawning a chaser |
| 11 Gear (shoes, cape, jetpack) | none | 0 | New movement modifiers |
| 12 Gold, score, money | none (xp only) | 10 | New counter |
| 13 Shops and shopkeeper | trade list | 30 | Price list and a theft rule |
| 14 Lava and water | lava `harms`, flowing water | 50 | Lava exists; no drain |
| 15 Traps (arrow, spike, boulder, crush) | none | 5 | New trap blocks |
| 16 Level generation of rooms | `worldgen.cpp` | 15 | New grid-of-templates generator |
| 17 Darkness and lit radius | light levels | 35 | Dark level modifier |
| 18 Permadeath and restart | death bundle (the opposite) | 10 | Death returns to start |
| 19 Secrets and unlocks | achievements only | 10 | Persistent shortcut flags |
| 20 HUD hearts/bombs/ropes/money | sandbox HUD | 40 | New counters |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 patroller | passive wander | 50 | Platform edge turn and contact damage |
| E2 spitter | `ranged` | 50 | Bolt in 2D |
| E3 ceiling swooper | none | 15 | Hang and dive state |
| E4 dropper | none | 10 | Drop and hop |
| E5 web spinner | none | 5 | Thread and web |
| E6 skeleton | hostile | 50 | Walk and bump |
| E7 scorpion | hostile | 55 | Reskin |
| E8 caveman rusher | hostile | 55 | Reskin and line sight |
| E9 boomerang | `ranged` | 35 | Returning bolt |
| E10 frogs | `slime` hop | 40 | Explode on hit |
| E11 water biters | none (no depth) | 5 | Water AI |
| E12 swarm | none | 15 | Flyers |
| E13 snail | passive | 50 | Bubble |
| E14 monkey thief | none | 5 | Steal |
| E15 hoppers | hostile | 45 | Hop gait |
| E16 mantrap | none | 15 | Static killer |
| E17 yetis | hostile | 55 | Heavy health |
| E18 UFO and aliens | `ranged` | 35 | Beam |
| E19 mammoth | hostile | 50 | Blast |
| E20 hawk and croc | teleport | 40 | Teleport on hit |
| E21 magma man | none | 10 | Immunity rule |
| E22 flies and mummies | none | 15 | Flyer |
| E23 Anubis | `attacks` | 40 | Blast and summon |
| E24 shopkeeper | trade villager | 25 | Anger state |
| E25 ghost | none | 5 | Unkillable chaser |
| B1 Olmec | `_boss` code | 25 | Slam and fall rule |
| B2 King Yama | `_boss` code | 25 | Fists |
| A1 damsel | villager | 20 | Carry and heal |
| A2 hired hand | pet | 40 | Follows and fights |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 4 areas x 4 levels | `next` chain | 30 | Records chained |
| F2 Room-grid generator | worldgen | 15 | New |
| F3 Variant levels | none | 5 | Data |
| F4 Secret areas | none | 5 | Gates |
| F5 Shortcuts/Tunnel man | `levels.json` | 35 | Per-area unlocks |
| F6 Idol traps | none | 5 | New |
| F7 Co-op and deathmatch | none | 0 | Skip |

Counts: 20 mechanics + 29 AI + 7 features = 56. At 80 or more: 0 of 56 (0%). Honestly none are at 80 because no side view combat base exists.

## 9. To build (everything under 80)

### Code
1. A 2D side-view game base with combat, hearts and tile-exact movement (lifts rows 1-5, 9, 18, all E rows).
2. Grid-of-templates level generator with a guaranteed path (F2, 16).
3. Throw, bombs and ropes (6-8).
4. Traps and idol rules (15, F6).
5. Shops with theft and anger (13, E24).
6. Ghost chaser timer (10, E25).
7. Boss rules for Olmec and the king (B1, B2).
8. Gear modifiers and gold counter (11, 12).

### Model / art
- picture wanted: side-view tile set for four areas.
- New models: none for most (reuse above); `Plug Colossus` needs a mobile form.

## 10. Not verified

Looked up: Wikipedia, a Steam guide, search summaries of fandom pages, trophy guides, tinysubversions (Kazemi). Still from
memory: whip damage, ledge reach, scorpion poison, skeleton behaviour, chest keys, a typical run time, King Yama's health,
Olmec's exact pattern, Hell level count beyond the sources. Not opened: our code; scores from WHAT_WE_HAVE only. Olmec is a
trademark boss gimmick (falling into lava): owner to decide.
