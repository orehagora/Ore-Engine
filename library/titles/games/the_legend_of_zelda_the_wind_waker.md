# Breakdown: The Legend of Zelda: The Wind Waker (2002 Japan, 2003 elsewhere, single player, GameCube original)

Looked up 28 Nov 2026: Wikipedia (gameplay, sailing, baton, Tingle, history), search summaries of Zelda Dungeon, Zelda Wiki, Game8, Thonky, Prima Games (hearts, shards, wallet and bag sizes, bosses and dungeon pairing, Picto Box). Zelda Wiki, Zelda Dungeon and StrategyWiki pages refused direct reads; Wikibooks has only a front page. Numbers are from the GameCube version unless said (the HD remake changes some). Anything marked (memory) is listed in section 10.
Our side comes only from `library/titles/WHAT_WE_HAVE.md`. Compared against our own file `library/titles/games/the_legend_of_zelda_ocarina_of_time.md`; shared parts there are not repeated here, only the differences.

## 1. Core idea

A young hero on a drowned world of tiny islands sails a talking boat across a 7 x 7 grid sea, using wind direction as a movement rule, and on each important island enters a dungeon to take a tool and beat a boss. A conducting baton changes the wind and works other powers by playing tunes. Combat keeps lock-on but adds a parry strike and a freely turning camera. Remove the sea voyage with wind, the baton, or the island-by-island structure and it stops being this game.

## 2. Mechanics (only what differs from the Ocarina breakdown, plus what is shared)

### Shared with Ocarina of Time (not repeated)
- Lock-on, context button, hearts, sword and shield, bombs, bow, boomerang, hookshot-like pull tool, bottles, rupees, small and big keys, map and compass, boss gimmicks, pause with item screens (Wikipedia: lock-on returns).

### What is new or changed
- **Free camera**: the camera can be rotated around the hero by a stick, new for the series (Wikipedia).
- **Cel-shaded look**: cartoon visuals on a 3D world (Wikipedia).
- **Sailing**: a talking boat moves on the open sea; the wind blows from one of 8 directions; sailing with a tail wind is fastest; the baton's first tune changes the wind direction (Wikipedia).
- **Sea charts**: the sea chart fills in square by square; later charts show treasure and key places (Wikipedia).
- **49 sea squares**: each holds an island or an island group, some required, some optional (Wikipedia).
- **Baton and melodies**: conduct with the stick; control pitch and time signature; 1 wind tune and 5 more that give powers such as warping and switching day and night (Wikipedia); each tune is learnt in one place (memory).
- **Parry attack**: block timing then a jump strike; removes a heavy enemy's armour or helmet (search summary of fan guides); used to defeat guards; enemy weapons can be taken and used (Wikipedia: use of enemy weapons).
- **No ocarina songs, no time travel, no two eras, no horse, no mask quest, no child-adult split** (memory; the Wikipedia comparison names the sea, baton and camera as the differences).
- **No swimming** by the hero: water is crossed by boat or by a drifting leaf; he drowns in open water (memory).
- **Leaf glide**: a leaf item lets him glide a short distance and blow air; it costs magic (memory; cost not found).
- **Grappling hook**: opens the first dungeon and works as a crane for sunken treasure at sea (Wikipedia).
- **Picto Box**: a camera; stores 3 pictures at a time, 12 in the HD remake (search summary); opens side quests.
- **Treasure salvage**: a crane on the boat lifts sunken chests by charts (Wikipedia).
- **Triforce shard quest**: 8 shards hidden across the sea (Thonky); a chart for each, deciphered by a merchant at 398 rupees a chart, 3,184 for all eight (Thonky); two dungeons were cut late and replaced by this hunt (Wikipedia); the HD remake shortens it.
- **Wallet**: 200, 1,000 and 5,000 rupees (search summaries; the HD remake starts at 500).
- **Bomb bag and quiver**: base 30, upgrades to 60 and 99 (search summary; which fairy island gives which is disputed).
- **Hearts**: 3 at the start, 6 from bosses, 44 pieces giving 11 more, maximum 20 (search summary).
- **Bottles**: 4 (search summary; the same as the older game).
- **Magic meter**: a bar for the leaf and some items; two sizes (memory).
- **Tingle Tuner**: a second player with a handheld link; the HD remake swaps it for a bottle that used an online service until 2017 (Wikipedia). Not a feature we build.
- **Fast sail**: a faster sail was added in the HD remake (Wikipedia); not the original.
- **Game over**: back to the start of the area or last save (memory).
- **Save**: from the pause menu (memory); three files (memory).
- **HUD**: hearts, magic bar, rupees, three item buttons, a wind compass showing direction (memory).

## 3. Themes and features

- A drowned fairy-tale world of small islands, bright blue sea, bold outlines and cartoon faces.
- A boy who becomes a hero through a family reason (a rescue), a pirate crew and a talking boat.
- Ships, whales of stone, bird people and fish people.
- Sky and sea monsters; sunken castles under the waves.
- Short dungeons of one theme each, a final tower made of rooms that recall the earlier dungeons (search summary).
- A music loop on a baton with six tunes.
- Collection: shards, hearts, charts, pictures, treasure.

## 4. Level layout and count

- **Sea**: a 7 x 7 grid, 49 squares (Wikipedia), each with one island or island group; a hub-free open world; travel by sailing, a warp tune and a ride on a bird or cannon (memory).
- **Dungeons**: 7 main dungeons in order including the opening fortress and the final tower (search summary); the sources disagree on the exact order; bosses: 8 listed in all (the 6 dungeon bosses plus a pair of finale bosses) (search summary).
- **Dungeon shape**: one theme, 3-4 floors, a mini-boss, a boss door, one item per dungeon (Wikipedia: items unlock areas and bosses) (memory for floors).
- **Side places**: a deep optional labyrinth with at least 30 floors (Thonky), grottos, the platforms and submarines at sea (Wikipedia notes), 2 inhabited towns (search summary).
- **Gating**: tool (grappling hook for the first dungeon), wind (direction), chart (shard hunt), story (a boy's rescue), key (small and big).
- **Pacing**: a quiet start island, a fortress heist, three or four early dungeons, then the hunt for 8 shards late (critics found it tedious: Wikipedia), then a tower finale.
- **Run length**: 20-25 hours for a normal clear (memory).
- **Compared with OoT**: 101 scenes against 49 sea squares; 9 dungeons against 7; one overworld field against open sea; two eras against one.

## 5. Everything with AI

Only behaviour that differs or is new is described in full; kinds shared with the Ocarina file (fire bats, skeleton fighters, ghosts, shockers) reuse the same replacement models.

### Regular enemies

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small common melee goblins (small and large kinds) | Chase, strike; a shield block can be broken by a parry; large kind is slower and swings a club; stunned by a thrown boomerang (search summary); health 2-4 hits (memory) | **Goblin** [`goblin`] small, **Orc brute** [`orc_brute`] large |
| E2 | Armoured heavy knights | Armour pieces fall by parry or repeated hits; stripped, they punch and kick and cannot be parried (search summary) | **Haunted armour** [`haunted_armour`] |
| E3 | Tiny swarming fighters | Weakest enemies, many at once, mostly in the opening fortress (search summary); 1 hit | **Rat** [`rat`] |
| E4 | Bird kinds that dive (the sea's main fliers) | Fly over the sea and swoop; shot from the boat by arrow or boomerang | **Bird** [`bird`] |
| E5 | Blob jellies of colours | Small blobs that split or change by colour (memory), element effect on touch | **Slime** [`slime`] tinted |
| E6 | Wizard-like casters | Teleport and call other enemies (search summary: one summons knights, goblins, fire bats and others) | **Wraith** [`wraith`] |
| E7 | Undead walkers and shriekers | Slow, paralysing grab or scream; fire or light drives off (memory) | **Wrapped shambler** [`wrapped_shambler`] |
| E8 | Ghost lanterns (poes) | Float with a lamp, vanish, drop a spirit that pays rupees (memory) | **Ghost** [`ghost`] |
| E9 | Sea monsters (big ones that bite the boat; tentacle kinds) | Rise at sea, attack the boat; cannon or bomb them | **Jellyfish** [`jellyfish`] huge |
| E10 | Boat fighters (ships with cannons, sea platforms with guards) | Shoot cannons at the boat, shielded decks | **Mech walker** [`mech_walker`] on a raft |
| E11 | Fire and ice bats | Flutter and ignite or freeze | **Spark mote** [`tiny_ufo`] two tints |
| E12 | Climbing and wall crawlers | Hang on walls, drop | **Giant beetle** [`giant_beetle`] |
| E13 | Plant mouths and mimics | Lunge or lie as a chest | **Treasure mimic** [`treasure_mimic`] |
| E14 | Sprites and spirit swarms | Fly in groups, harass | **Wasp swarm** [`wasp_swarm`] |
| E15 | Gas and flame floaters | Burn if touched; extinguish by wind | **Fire sprite** [`fire_sprite`] |

### Bosses (the ones this game has; the eight listed boss kinds in the search summary)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | First dungeon boss (a fire-breather in a volcano cave) | Stands on a high ledge, drops fire; hit the eye after pulling it down with the grappling hook (memory) | **Wyrm** [`wyrm`] |
| B2 | Second boss (a plant in the forest) | A giant plant with bulbs; hit its roots (memory) | **Carnivorous plant** [`carnivorous_plant`] |
| B3 | Third boss (a giant stone idol tower) | Large body with a weak head, arms drop bombs | **Idol head** [`idol_head`] |
| B4 | Fourth boss (an earth temple fight with a spirit) | Spirit-based, alternating light and dark (memory) | **Ghost** [`ghost`] |
| B5 | Fifth boss (a wind temple bird-like) | Flies in circles, strike with the leaf wind | **Bird** [`bird`] huge |
| B6 | Opening fortress boss (a big bird captor) | Chase on the roof; spotlight; hit when it lands | **Bat** [`bat`] huge |
| B7 | Tower mini-bosses (earlier bosses return) | Rooms repeat boss fights in short form (search summary) | their own replacements |
| B8 | Final two bosses (a puppet form, then a king) | Puppet form with parts; then a sword duel with parries and reflected magic (memory) | **Armoured ogre** [`armoured_ogre`], **Knight enemy** [`knight_enemy`] |

### Allies and others

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | Talking boat | Moves under the player's control; speaks; cannons and a crane | New model: a small red-sailed boat with a face |
| N2 | Sea merchants and charts clerk (an odd man who deciphers charts) | Sells decoding for a fee, 398 per chart (Thonky) | [`s_gent`] |
| N3 | Pirate crew | Talk, give boats and a ride (memory) | [`s_pirate`] |
| N4 | Villagers of two towns | Set paths, daily schedules, quest givers | [`s_pupil`], [`s_granny`], [`h_farmer`] |
| N5 | Bird people and fish people | Talk, deliver letters (memory) | [`s_catfolk`], [`bird`] |
| N6 | Fairies at fairy islands | Upgrade capacity (30 to 60 to 99) (search summary) | [`fire_sprite`] |
| N7 | Mail carrier (a bird) | Delivers letters; a side quest (memory) | [`bird`] |
| N8 | Wind spirits that give tunes | Teach the six tunes (memory) | [`ghost`] |

## 6. Goals and achievements

- **Win**: beat the final king and see the ending.
- **Lose**: no lasting loss; game over returns to a checkpoint.
- **Side goals**: all 44 heart pieces, 8 shards, charts, 4 bottles, pictures, treasure, all fairy upgrades, the deep labyrinth.

Achievement kinds (our words):
1. First sail across the sea.
2. Change the wind direction.
3. Finish the first dungeon.
4. Beat each boss (8).
5. Gain a heart container.
6. Reach 10, 20 hearts.
7. Find 8 shards.
8. Decipher a chart.
9. Fill the picture box.
10. Take a picture of every kind of creature.
11. Fill all four bottles.
12. Upgrade the wallet, bomb bag and quiver.
13. Parry-strike an armoured enemy.
14. Strip a knight's armour.
15. Finish a dungeon with no damage.
16. Reach the labyrinth's 30th floor.
17. Visit all 49 squares.
18. Salvage 10 sunken chests.
19. Learn all six tunes.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, hero, boat, pirate leader, villain, king and all names | Our own names |
| The Great Sea, the 49 squares, the island and dungeon names, the order | Our own sea of 49 named squares; zone names in records |
| The baton, its six tunes, their names | A short wand with our own six tunes |
| The creature and boss names and looks | Section 5 replacements |
| The grappling hook, boomerang, leaf and other item names | Plain names: reel line, curve-blade, glide leaf (our own look) |
| The shard quest, chart names and merchant | Our own pieces and a clerk |
| The soundtrack | Our own tracks |
| The story and the dialogue | Our own |

Not allowed: no "Zelda", "Link", "Ganon", "Hyrule", "Triforce", "Tingle", "Rupee" (use coin); no copy of a dungeon, an island, or a boss fight; no sailing-song notes.

## 8. Match against what we already have

Base it would run on: the **walking sim** (third-person, fixed levels, goal reach) for islands and dungeons; the block sandbox only for creature AI. The sea itself (open water, a boat, wind) has nothing.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Free-rotating camera | `cam.offset` fixed | 10 | Orbit input |
| M2 Cel look | PS1 renderer with outlines on actors | 35 | Different look, outlines exist |
| M3 Sailing with a boat | none; no vehicles | 0 | A vehicle body on water |
| M4 Wind direction rule | none | 0 | Per-sea wind vector |
| M5 Sea chart that fills in | none | 0 | Map screen |
| M6 49-square sea | endless chunks | 15 | Fixed grid of island records |
| M7 Baton and six tunes | none | 0 | Input widget |
| M8 Parry attack | none | 0 | Timed block and strike |
| M9 Take enemy weapons | none | 0 | Pickup from enemy |
| M10 Leaf glide | none | 5 | Glide state and magic |
| M11 Grappling hook, crane | none | 0 | Pull and lift |
| M12 Picto box | none | 0 | Capture to a bag |
| M13 Treasure salvage | none | 0 | Fishing-like tool |
| M14 Shard quest with charts | counters | 15 | Fee and flags |
| M15 Wallet 200, 1,000, 5,000 | none | 5 | Capacity |
| M16 Bomb bag and quiver upgrades | no ammo cap | 5 | Capacity data |
| M17 Hearts 3 to 20 | 10 hearts, 20 health | 55 | Rescale |
| M18 Four bottles | `pail` holds water | 30 | Items |
| M19 Magic meter | none | 5 | Bar |
| M20 Lock-on | `Mobs::pick` crosshair | 10 | Target lock |
| M21 Sword, shield | melee 0.45 s, `dmg` | 45 | One swing kind only |
| M22 Bomb, bow, boomerang | bow, area blast | 40 | Third-person aim |
| M23 Small keys, boss key, map | none | 15 | Lock graph |
| M24 Fall and knockback | sandbox rules | 50 | Hearts |
| M25 Game over and save | KNOCKED OUT, one slot | 45 | Slots |
| M26 HUD with wind dial | sandbox HUD | 40 | New |
| M27 Dialogue boxes | none | 5 | Text box |
| M28 Footsteps | footstep sound ids | 85 | Data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Melee goblins | `goblin`, hostile melee | 55 | Shield block, stun |
| E2 Armoured knights | `haunted_armour` | 25 | Armour pieces |
| E3 Tiny swarmers | `rat` | 45 | Groups exist |
| E4 Diving birds | `bird` | 30 | Dive |
| E5 Colour blobs | `slime` | 40 | Split |
| E6 Casters that summon | `wraith` | 20 | Summon |
| E7 Undead grabbers | `wrapped_shambler` | 45 | Hold |
| E8 Ghost lanterns | `ghost` | 30 | Lamp |
| E9 Sea monsters | `jellyfish` | 5 | Water AI |
| E10 Boat fighters | `mech_walker` | 5 | Boat AI |
| E11 Fire and ice bats | `tiny_ufo` | 25 | Status |
| E12 Wall crawlers | `giant_beetle` climber | 50 | Climber exists |
| E13 Mimics | `treasure_mimic` | 40 | Model ready |
| E14 Swarms | `wasp_swarm` | 45 | Flyer |
| E15 Flame floaters | `fire_sprite` | 40 | Fire |
| B1 Fire boss | `wyrm` | 30 | Phases |
| B2 Plant boss | `carnivorous_plant` | 30 | Weak spot |
| B3 Idol boss | `idol_head` | 15 | Phases |
| B4 Spirit boss | `ghost` | 15 | Light and dark |
| B5 Bird boss | `bird` | 15 | Circle |
| B6 Fortress boss | `bat` | 15 | Chase |
| B7 Tower repeat bosses | each | 10 | Reuse |
| B8 Final two bosses | `armoured_ogre`, `knight_enemy` | 15 | Phases |
| N1 Talking boat | new model | 0 | Vehicle plus voice |
| N2 Chart clerk | `s_gent` | 20 | Fee trade |
| N3 Pirate crew | `s_pirate` | 25 | Dialogue |
| N4 Villagers | villager code | 50 | Day strolls |
| N5 Bird and fish people | `s_catfolk`, `bird` | 25 | Talk |
| N6 Upgrade fairies | `fire_sprite` | 20 | Fee-free upgrade |
| N7 Mail bird | `bird` | 15 | Delivery |
| N8 Tune spirits | `ghost` | 15 | Teach |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 49-square sea map | endless chunks | 15 | A grid of island levels |
| F2 Seven dungeons | fixed levels, `door_dungeon` | 20 | Locks and tools missing |
| F3 Island pieces (palm, dock, cliff) | `palm_tree`, `fishing_dock`, `cliff_face`, `lighthouse` | 60 | Models exist |
| F4 Sea and boats | `boat_small`, `water_ripple` | 15 | No water surface physics |
| F5 Boss rooms | none | 10 | Arena records |
| F6 Gating by tool and wind | gates | 15 | Lock graph |
| F7 Side areas (labyrinth, grottos) | fixed levels | 25 | Generated floors |
| F8 Title menu | main menu | 90 | Data |
| F9 Achievements | list | 80 | Data |
| F10 Sound and music | 54 sounds, 2 loops | 55 | More tracks |
| F11 Auto-player | walking-sim bot | 10 | Knows nothing of sailing |

Counts: mechanics 28, AI things 15 + 8 + 8 = 31, features 11; total 70.
At 80 or more: 3 of 70 (4.3%): M28 (85), F8 (90), F9 (80).

## 9. To build (everything under 80)

Code:
1. **The boat and the sea**: a vehicle on a water surface, wind vector with 8 directions and speed rules, tunes that change the wind, sail travel between island levels. Lifts M3-M7, F1, F4, E9, E10, N1.
2. **Fixed-level combat in third person** (shared with the Ocarina plan): creatures on walking-sim levels, hearts, lock-on, sword and shield, parry strike, enemy weapon pickup, armour breaking. Lifts M8, M9, M20-M22, M24, E1-E15, B1-B8.
3. **Tools**: reel line pull and crane, glide leaf with magic, picto box, boomerang and bow in third person. Lifts M10-M13, M19, M22.
4. **Locks, keys and dungeon structure**, bosses with parts. Lifts M23, F2, F5, F6.
5. **Chart, shard and capacity systems**: wallet, bag, quiver, charts with a fee. Lifts M14-M16, N2, N6.
6. **HUD, dialogue boxes, three save slots.** Lifts M25-M27.

Model / art:
- New models: **the boat with a face** (tiny sail, red hull), a **reel line** icon, a **picture box**.
- picture wanted: the boat in three-quarter view with sail and crane (for the vehicle model).
- picture wanted: a sea square tile (blue water, island, chart marker).
- A **hero in a short tunic** from the people kit (hat swap) and **king and puppet bosses** from existing bodies.
- Outline shader tuning for a cel look.

## 10. Not verified

Looked up (site names only): Wikipedia (gameplay: lock-on, free camera, counterattacks and enemy weapons, hearts, 49 squares, sailing and 8 wind directions, charts, baton with 1 + 5 tunes, grappling hook, Picto Box, Tingle, two dungeons cut for the shard quest, HD changes, release 2002 and 2003); search summaries of Thonky (8 charts, 398 and 3,184 fee, shard places, labyrinth at least 30 floors), Game8 and Zelda Dungeon (44 heart pieces, 11 containers, 6 from bosses, 3 start, 20 max, 4 bottles, wallet 200 / 1,000 / 5,000, bag and quiver 30 / 60 / 99, picto box 3 and 12), a Zelda Wiki boss list (8 bosses), and the Prima guide. Sources disagree on the dungeon order and on which fairy island gives which bag size. Zelda Wiki, Zelda Dungeon and StrategyWiki direct reads were refused.

Still from memory: enemy health values and the full enemy roster, the leaf's magic cost, magic meter sizes, the exact tunes and what each does, the boss mechanics (all of B1-B8 except the parry notes), save slots, HUD layout, whether he can swim (no), run length, floor counts, the time of day.

Our project: all from WHAT_WE_HAVE; no code opened. The Ocarina file was read for the comparison. Owner decisions flagged: the parry-and-armour-break behaviour is a trademark-like feel; kept as mechanics with new looks and names.
