# Breakdown: Banjo-Kazooie (1998, Nintendo 64, single player)

Facts came from the Wikipedia article on the game (first half read: worlds, collectibles, moves, transformations, cheats) and a web-search summary of a fan wiki and the manual page (the manual PDF could not be decoded). Fandom and StrategyWiki were not tried.
Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A bear with a bird in his backpack runs, jumps, climbs and flies through big, bright 3D worlds, hunting for jigsaw pieces. Every world is a toy box of small tasks: collect notes, rescue five small helpers, beat a boss, ride a trick, learn a move, take on a short-term shape from a helper. Collected pieces open the doors to new worlds from a hub, until a final boss at the top of the hub. The feel is playful, no risk of losing progress, and a lot to find. Cannot be removed: free-roaming 3D worlds, a two-character move set (ground moves and bird moves), collecting, a hub that gates worlds by counts, and transformations.

## 2. Mechanics

### Camera and movement
- **Third person follow camera**: the player chooses from three views and can spin the camera; some areas fix the angle, which can hide items (Wikipedia).
- **Walk, run, jump, long jump, climb, swim, fly, roll, ground-pound**: the base set; Banjo and Kazooie have 14 special moves in total, some taught by a mole helper (Wikipedia).
- **Kazooie moves**: a fast-running talon trot that climbs steeper slopes, a diving beak bomb, blue egg shots forward or backward, wing glide (Wikipedia).
- **Flight and high jump pads**: flight needs a red-feather pad; a spring pad gives a high jump (Wikipedia).
- **Swimming** with air meter (memory): the air runs out in about 8 s (memory) and a drowning loss of health follows.
- **Ladders and climb poles** and steep slopes that slide the player (memory).

### Health, lives and items
- **Health**: honeycomb pieces; each world hides two empty honeycomb pieces that grow the bar (Wikipedia); the starting bar is five (memory).
- **Lives**: extra-life statues give lives (Wikipedia); losing all lives sends you back to the hub (memory).
- **Eggs and feathers**: blue eggs (cap 100, raised to 200 by a cheat) and red feathers (cap 50, raised to 100) (Wikipedia); gold feathers block damage (Wikipedia); speed shoes and swamp boots (Wikipedia).
- **Cheat codes**: a book in the hub teaches codes that raise caps (Wikipedia).

### Collecting and counting
- **Nine worlds** around a hub (Wikipedia).
- **Jiggies**: 10 per world, 100 in all; all 100 for the best ending (Wikipedia). 94 of 100 are enough to reach the final boss (fan wiki summary).
- **Notes**: 100 per world, 900 in all (search summary of a fan wiki). Note doors in the hub: the biggest asks for 880 notes and 765 are needed to reach the final section (Wikipedia); the fan wiki gives 810 needed for the final boss. These conflict.
- **Jinjos**: five captive helpers per world; freeing all five gives a jiggy (Wikipedia).
- **Mumbo tokens**: a set number found in a world lets a magician helper turn the pair into a termite, alligator, walrus, pumpkin or honeybee (Wikipedia); transformations open areas and some jiggies (Wikipedia).
- **Moves taught by helper**: a mole teaches the moves (Wikipedia).
- **Doors and gates**: hub doors open on jiggy counts (memory) and notes doors on note counts.

### World rules
- **Enemies**: contact hurts the player; stomp or egg removes them (memory).
- **Bosses**: one boss per world (memory); the last fights on a roof, knocking the witch off a tower (Wikipedia).
- **Mini games**: a jiggy per puzzle, a quiz, a tricky ride, a carried-item delivery (memory).
- **Timed tasks**: some jiggies need a time (memory).
- **Hazards**: poison water, quicksand, lava, spikes, falling (memory).

### Saving and UI
- **Save**: three save slots, saved at world exit (memory).
- **HUD**: note count, egg count, feather count, honeycomb health, lives; pops when collected (memory).
- **Stop-n-swop**: seven items (six eggs and an ice key) persist across a reset (Wikipedia), a later feature that was cut from the original release in other versions; not needed.

## 3. Themes and features

- Bright story-book worlds: a grassy mountain, a swamp, a toy-box pirate bay, a snow region, a spooky mansion, a desert tomb, a desert-with-sand-castle, a jungle, a seasonal tree (memory for the list). Our versions: a fruit hill, a bog, a harbour, a frost peak, a haunted house, a dune pyramid, a garden, and so on (own kinds).
- A witch who is the villain; animal helpers; cartoon music with note-based voices.
- Modes: one single-player mode, three save slots (memory).
- Tone: silly, bright, with joke dialogue and music.

## 4. Level layout and count

- **Nine worlds and a hub** (Wikipedia). The hub is a tower with a ring of doors that open as counts rise (memory).
- **World layout**: one large open space, 10 tasks, a central landmark, a boss area, separate small rooms (memory). Each world is about 400-600 m wide (memory).
- **Pacing**: roughly 1.5-2 hours a world on a first visit (memory); 15-20 hours for the whole game (memory).
- **Gates**: note door counts, jiggy door counts, and Mumbo transformations as locks inside worlds (Wikipedia). A final section gate at 765 notes (Wikipedia) or 810 (fan wiki).
- **Order**: the first worlds are open, later worlds need more jiggies (memory).
- **Run length**: 100% in under 2 hours for a speed run (a TAS page); 15-20 hours for a first run (memory).

## 5. Everything with AI

Enemies are small bounded behaviours: patrol a spot, notice at a few metres, rush or throw, retreat. Most die to one stomp or a few eggs (memory). Damage is one honeycomb to a player's bar (memory); bosses take a few hits and a gimmick. Replacements keep the mechanics and change every look.

Grouped into 16 behaviour patterns (about 30 enemy kinds, from memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Small grunts with weapons (the villain's minions) | Patrol 4-8 m, rush at 8 m, one honeycomb damage; die to one stomp (memory). | `goblin`: a small hunched goblin retinted green. |
| B2 | Walking ant-like crawlers (termites, snippets) | Slow walk; touch damage; sometimes a pincer snap; die to one stomp. | `giant_beetle`. |
| B3 | Hoppers (frogs and beetles) | Hop in a line; land damage; stun if hit. | `slime`. |
| B4 | Bouncing biters (plants that snap) | Rooted; snap at 3 m; need an egg or a roll to kill. | `carnivorous_plant`. |
| B5 | Veggie fighters (an onion, a carrot, a cauliflower) | Rush then roll or spin; die in one or two hits; come out of the ground. | `mushroom_walker` and `spore_puff`. |
| B6 | Throwers (apes that throw fruit, a ghost spirit) | Keep 8-12 m; throw a lobbed object every 3 s (memory); retreat to a perch. | `yeti` (lobs rock) and `ghost`. |
| B7 | Flying nuisances (bees, bats, flying gloves) | Fly in a loop; dive at the player; low health. | `wasp_swarm`, `bat`. |
| B8 | Water enemies (sharks, piranhas, clams) | Patrol the water at a depth; bite on touch; clams snap at range 2 m and open to show a treasure. | `fish`, `snapping_clam`. |
| B9 | Ghosts and spooks | Pass through walls (memory); fade in and out; harm on touch; killed by eggs. | `wraith`. |
| B10 | Mines and stationary hazards | Do not move; blow up at 3 m; large damage. | `hover_mine`, `turret`. |
| B11 | Big bruisers | Slow, high health; ground slam stun; need several hits. | `armoured_ogre`. |
| B12 | Slimy and ice walkers (snow area) | Slide on ice; push the player; bounce on contact. | `snow_slider`, `ice_elemental`. |
| B13 | Chasers (a snowman, a tomb guard) | Chase with a speed above the player's walk; stop at edges. | `wolf`. |
| B14 | Boss with a trick (one per world) | One signature gimmick (throws at you, grows, fills the room); three hits; heals if missed. | `stone_golem`, `sand_worm`, `spider_queen`, `mech_walker`: own tricks. |
| B15 | The final villain (a witch) | Several rounds; a turn by turn pattern (memory); a roof fight with falls; a time attack on the tower. | New model: a bent old sorceress on a broom. |
| B16 | Helpers (small captives, a mole, a magician, a skeleton shopkeeper) | Idle; click to talk; some give a move or a transformation. | New models: a "badger teacher" and a masked "straw mage" (`scarecrow` is a prop, not a body). |

Count: 16 AI things.

## 6. Goals and achievements

Goal: collect jiggies and notes to open worlds and win the final fight; best ending needs all 100 jiggies (Wikipedia). Lose: lose all lives and return to the hub; no game over.

Achievement kinds (our words):
1. Finish a first world.
2. Collect 10 jiggies; 50; all 100.
3. Collect 100 notes in a world.
4. Rescue all five helpers in a world.
5. Find all honeycomb pieces.
6. Learn each move.
7. Use each transformation.
8. Beat the first boss.
9. Beat all world bosses.
10. Open every hub door.
11. Fly for the first time.
12. Reach the final area.
13. Win the final fight.
14. Win without losing a life.
15. Finish a world in under 20 minutes.
16. Get all jiggies without a transformation.
17. Hit 100 enemies with eggs.
18. Collect all lives.
19. Win with 100% collected.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the two characters, the witch, all helpers | New names and a different pair (record) |
| The nine worlds and their layouts, the hub tower, each world's puzzle chain | New worlds as style: hub plus 9 themed spaces, our own tasks |
| Moves' names and the specific move set as written | Our own names; generic ground and air moves stay |
| Note-based voices, music, jingles | New music and voices |
| Collectible names and the specific count tables | Our own collectible names and counts |
| Enemy names and looks | Section 5 replacements |
| Cheat codes and the exact items | Our own |
| Jinjos, tokens and transformation list | Our own helpers and forms |
| The story | Original story |

Not-allowed list for a building agent:
- the title, characters, villain and helper names;
- each world's layout and puzzle chain, the hub design;
- the music, the speech sounds, the move names;
- the exact count tables (100 / 900) and the transformation list as written; use our own counts.

## 8. Match against what we already have

Base: the walking sim (third person, fixed level or chunk world, pickups, goals) is nearest; it has no combat, health or enemies. The sandbox has combat and health but is first person (WHAT_WE_HAVE 0, 1, 2, 3).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person follow camera | third person fixed offset | 55 | Add orbit and spin |
| M2 Walk, run, jump | `game.cpp _move` speeds, jump | 70 | Data tuning |
| M3 Long jump, ground-pound, roll | none | 5 | New states |
| M4 Climb, slopes | slopes over 45 degrees are walls; ladders in sandbox | 25 | Pole climbing |
| M5 Swim with air | flowing water only, no depth | 15 | Swim and air meter |
| M6 Flight pad | none | 0 | Flight state |
| M7 Egg shot | bow arrows (first person) | 25 | Third-person aim |
| M8 Beak-bomb dive | none | 5 | Move |
| M9 Talon trot climb | none | 0 | Speed state |
| M10 Mole teacher moves | none | 0 | Unlock data |
| M11 Honeycomb health | hearts HUD in sandbox | 30 | Health in walking sim |
| M12 Lives | none | 0 | Lives counter |
| M13 Collect 900 notes | pickups: coin, gem | 70 | Counts per area |
| M14 Jiggies per task | goal and gate pickups | 55 | Count per world |
| M15 Note-door and jiggy-door gates | gates in walking sim; doors | 40 | Counted doors |
| M16 Five helpers per world | pickups of one kind | 45 | Rescue a creature |
| M17 Transformations | none | 0 | Body swap |
| M18 Mumbo tokens | pickups | 60 | Token count |
| M19 Gold feather shield | `shield_orb` pickup model | 20 | Timed shield |
| M20 Eggs and feathers caps | arrow ammo, inventory counts | 35 | Counters |
| M21 Boss fights | boss code, no creature uses it | 30 | Boss data |
| M22 Mini games, timed tasks | none | 5 | Timer and rules |
| M23 Hazards | `harms` blocks (lava) | 40 | Hazard zones in smooth world |
| M24 Save slots | levels.json only | 15 | Collection save |
| M25 HUD counters | one text label | 25 | Counters |
| M26 Hub gating | `next` chain | 25 | Hub scene |
| M27 Pause | pause menu | 80 | As is |
| M28 60-step loop | fixed step | 90 | As is |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| B1 Grunts | `goblin`, hostile | 30 | Walking-sim AI needed |
| B2 Crawlers | `giant_beetle` | 30 | AI in walking sim |
| B3 Hoppers | `slime` (blob hop) | 35 | Land damage |
| B4 Snap plants | `carnivorous_plant` | 30 | Rooted AI |
| B5 Veggie fighters | `mushroom_walker`, `spore_puff` | 25 | Rush and roll |
| B6 Throwers | `yeti`, `ghost`, bolts | 30 | Lobbed arcs |
| B7 Flyers | `wasp_swarm`, `bat` | 20 | Flyer AI |
| B8 Water enemies | `fish`, `snapping_clam` | 15 | No swim AI |
| B9 Ghosts | `wraith` | 30 | Wall pass |
| B10 Mines and turrets | `hover_mine`, `turret` | 30 | Blast on near |
| B11 Bruisers | `armoured_ogre` | 40 | Slam attack |
| B12 Ice walkers | `snow_slider`, `ice_elemental` | 25 | Slide rule |
| B13 Chasers | `wolf` | 40 | Speed above player |
| B14 World bosses | `stone_golem`, `sand_worm`, `spider_queen`, `mech_walker` | 30 | Per-boss gimmick |
| B15 Final witch | new model | 10 | New |
| B16 Helpers | villager AI | 30 | Dialogue and move teaching |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Nine open worlds | endless chunk world, notables | 45 | Records with large fixed levels |
| F2 Hub | none | 15 | Hub level |
| F3 World task sets | gates, goals | 30 | Task chains |
| F4 Level kits (hills, bog, snow, ...) | textures, level pieces, biomes | 55 | Built from pieces |
| F5 Collection counts and doors | gates found tally | 35 | Count door |
| F6 Cutscenes and dialogue | none | 0 | 2D scenes |
| F7 Sound | coin, gem, key pickups, powerup, secret_found, goal, music_walk | 70 | Reuse |
| F8 Achievements | data lists | 55 | Counters for notes, jiggies |
| F9 Auto-player | walking-sim bot with A* | 35 | Pickups and enemies |
| F10 TV picture fit | 276 x 191 | 80 | HUD counters must be big |

Counts: mechanics 28 + AI 16 + features 10 = 54 rows. At 80 or more: 3 of 54 (6%): M27 pause, M28 loop, F10 picture fit.

## 9. To build (everything under 80)

### Code
1. Health, hurt and enemies inside the walking sim (combat is sandbox-only): lifts M11, M12 and every B row.
2. Move set: long jump, ground pound, roll, climb, swim with air, flight pad, dive, egg shot: M3-M9.
3. Counters and doors: M13-M16, M18, M26, F5.
4. Orbit camera and spin: M1.
5. Transformations (body swap with new move set): M17.
6. Bosses with gimmicks and the final fight: M21, B14, B15.
7. Tasks, timers, mini games, hazards: M22, M23, F3.
8. Save of collection state: M24.
9. HUD counters: M25.
10. Bot that collects and avoids: F9.

### Model / art
- New models: sorceress, mole teacher, a mage helper; the player's pair (a creature on a creature's back).
- 9 world kits plus a hub.
- Collectible models for pieces and counters.
- picture wanted: a bright world with the counter row at 276 x 191.
- Original cheerful music.

## 10. Not verified

- Looked up: Wikipedia (nine worlds, 100 jiggies and 900 notes, two honeycombs per world, five helpers per world, 14 moves, five transformations, cheat caps, three camera views, final roof fight, stop-n-swop items); a search summary of a fan wiki (94 jiggies and 810 notes to reach the last boss; conflicting with Wikipedia's 765 and 880); a TAS page (100% in under 2 hours).
- Manual PDF unreadable; Fandom and StrategyWiki not tried.
- Still from memory: the enemy list and behaviour, boss gimmicks, starting health, air time, save slots, world themes, world size, pacing, hazards.
- Flag for owner: the signature pair and the transform helper are trademark; mechanics kept, looks and names changed.
- Scores from WHAT_WE_HAVE only; no combat in the walking sim.
