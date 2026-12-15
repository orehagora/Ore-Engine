# Breakdown: Spyro the Dragon (1998, single-player; the first game only)

Facts come from Wikipedia (six homeworlds, three abilities, Sparx health colours, armour rules, one boss and one flight stage per homeworld, the extra world) and a trophy guide of the 2018 remake of this same game (80 dragons, 12 eggs, 12,000 gems plus 2,000 in the bonus world, the five flight-level names, the five boss names, 6,000 gems to open the last homeworld's door). Fandom and StrategyWiki were not used. The remake's extras are not counted. Sequel moves (swim, hover, climb, ranged-attack kick, skate and extra heroes) are not in this game and are left out. Anything else is "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A third-person 3D collect-a-thon platformer. A small dragon runs, glides and charges through bright open levels reached from hub worlds, breathes fire at some enemies and charges at armoured ones, frees crystallised dragons, takes back stolen eggs and fills levels with gems. A dragonfly follows you as the health meter. Cannot be removed: fire plus charge as two attacks with enemies that need one or the other, glide for distance, a dragonfly that takes hits, treasure collecting, rescued dragons giving a save, portals from hubs to levels, a boss and a flight level per hub.

## 2. Mechanics

**Camera and view**
1. **Third-person free camera** behind the dragon, trailing and adjustable with buttons (verified: early camera caused nausea, later steadied); no first person (memory).

**Movement**
2. **Run** in any direction, one speed (memory: a fast run, slower on charge release).
3. **Jump** a short hop and a glide: hold jump in the air to glide forward and down (verified: glide is one of three abilities).
4. **Charge**: a fast run that damages armoured enemies and breaks locked boxes and gates (verified: the charge defeats fireproof armour); a charge cannot turn sharply (memory).
5. **Fire breath**: short flame in a cone, defeats unarmoured enemies and big ones (verified: larger enemies only fall to fire), lights fireworks and fuses (memory); no ammo (memory).
6. **No double jump**: the glide replaces it (memory).
7. **Flight levels**: a flying stage where Spyro flies on a fixed line at speed and shoots fire at targets, one hidden stage per homeworld (verified: one per homeworld).
8. **Fall into pits and lava** costs a hit or a life (memory).

**Health and lives**
9. **Dragonfly health**: three colours (yellow, blue, green) show hits it can still take (verified: three damage states); after too many hits it vanishes and the next hit costs a life (verified).
10. **Heal by butterflies** from killing sheep and small critters (verified: butterflies from sheep restore Sparx).
11. **Lives**: lost at zero dragonfly; extra lives in treasure and by gem milestones (memory); the game gives many extra lives (verified).
12. **Dragonfly pickups**: it also grabs gems nearby (memory).

**Collection**
13. **Gems**: 12,000 in the main game (verified), plus 2,000 in the bonus world (verified); colours and values 1, 2, 5, 10, 25 (memory); each level lists its gem total (verified: 400 and 500 in two named levels).
14. **Crystal dragons**: 80 to free (verified); touching one frees it, it gives a hint and acts as a save point (verified: save points).
15. **Eggs**: 12 held by thieves who run off; chase and charge or burn them (verified: 12 eggs from thieves).
16. **Chests and boxes**: some need a key, some contain gems (verified in the remake); fire breaks baskets (memory).
17. **Completion**: 100% per level, 100% total, and the extra world after all collected (verified: extra world with 2,000 gems).
18. **Gem-count gate**: a hub door needs 6,000 gems (verified for one door in the remake); other door counts (memory).

**World rules**
19. **Six homeworlds** (verified): five hubs plus the last one with the villain (verified: the plot names five and a sixth for the villain); each hub has portals to levels (verified) and one hidden flight stage and one boss fight (verified).
20. **Levels per hub**: five or six (memory), 35 in total (memory); one named boss fight per hub: five named bosses (verified) with the sixth the final fight.
21. **Hub portal travel**: jump into a portal, return at the portal (memory).
22. **Gliding platforms, springs, lifts, moving platforms, bridges that break, fire and ice hazards, water that kills on touch** (memory: water kills; the first game has no swimming).
23. **Save**: freed dragons are save points (verified); save to a memory card (memory).
24. **Music and look**: bright, cartoony, one music piece per hub (memory).

## 3. Themes and features

- **Tone**: playful, sunny, cartoon; a small hero and a pompous villain who turned dragons to crystal (story not copied).
- **Hubs** (memory): meadow and village, a castle and clifftop, a magic land, a beast land, a dreamy night land, and a villain's world.
- **Modes**: one single-player adventure. No multiplayer (memory).
- **Look**: chunky coloured polygons with a bright palette, a fixed fog (memory); our renderer is the same era.

## 4. Level layout and count

**Count**: 6 homeworlds, 5 boss fights plus the final, 5 or 6 flight levels (verified: five named in the remake; Wikipedia says one per homeworld), about 35 levels in all (memory), 80 dragons, 12 eggs, 12,000 gems plus the 2,000 bonus.

**Layout style and rules (style only)**:
- **Hub and portal layout**: an open hub with a few doors (gem-gated); each door leads to a level.
- **Level**: an open 3D area in one piece, 400-500 gems (verified for two levels), 4-8 crystal dragons, 0-1 egg thief, a marked goal where the last dragon waits (memory).
- **Flight levels**: a fixed line of rings, targets and gem trails, timed (memory).
- **Pacing**: the first hub is easy, hubs get steeper; each ends with a boss fight; the last hub is hardest.
- **Gates**: gem totals open doors; flight and boss levels lock until enough dragons are freed (memory).
- **Run length**: 6-7 hours to full completion (verified: trophy guide estimate for the remake), 3-4 hours to reach the end (memory).

**Scaled for our TV game (suggestion)**: 3 hubs x 3 levels (9), 1 flight stage and 1 boss per hub, 24 crystal pets, 3 eggs, 3,000 gems.

picture wanted: a hub top-down sketch with three portals and a gem gate.

## 5. Everything with AI

Enemy counts are not given in any readable source; the design rules (fire-weak, charge-weak, big) are verified. Health and speeds are from memory.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small creatures (sheep-like critters, rabbits-like) | Wander near a spot; flee when hit; killed by fire; drop butterflies (verified: butterflies from sheep) | **Woolly critter** [`woolly`], **goat** [`goat`], **rat** [`rat`] |
| E2 | Small armed gnomes (basic enemies) | Patrol; chase when near; one hit by fire or charge (memory) | **Goblin patrol** [`goblin`] |
| E3 | Armoured enemies | Immune to fire; only a charge kills (verified) | **Armour shells** [`haunted_armour`], [`knight_enemy`] |
| E4 | Large enemies | Too big to charge; only fire breath works (verified) | **Big brutes** [`armoured_ogre`], [`orc_brute`] |
| E5 | Ranged enemies | Stand and throw or shoot on a timer; fire or charge kills (memory) | [`skeleton_warrior`], [`turret`] |
| E6 | Flying enemies (bats, wasps) | Flit around in the air; fire kills (memory) | [`bat`], [`wasp_swarm`] |
| E7 | Water and crawling enemies (crabs, snakes, scorpions) | Slow patrol; some armoured (memory) | [`crab`], [`snake`], [`scorpion`] |
| E8 | Egg thieves | Run away at your approach, carry an egg, drop it when killed (verified: 12 eggs from thieves) | **Hurry imp** [`imp`] |
| E9 | Hub guards and spiky hazards | Fixed, patrol a short line (memory) | [`spike_trap`], [`spore_puff`] |
| E10 | Crystal dragons | No AI; freed by touch; give a hint (verified) | **Crystal pets** [`wyrm` frosted, small `dragon_red`] |
| E11 | The dragonfly | Follows the player, collects gems, shows health by colour (verified) | **Glow sprite** [`fire_sprite`] |
| E12 | Bosses (five named, verified) | Each repeats an arena pattern three times; uses a unique gimmick (memory) | [`stone_golem`], [`giant_beetle`], [`yeti`], [`spider_queen`], [`gargoyle`] |
| E13 | Final villain | Several phases in an arena; hit three times by a mechanic (memory) | [`armoured_ogre` huge, new crown], [`idol_head`] |
| E14 | Hub helpers (a dragon who explains) | No AI; speaks | [`s_wizard`] text |

**Players in multiplayer**: none.

## 6. Goals and achievements

- **Goal**: free every crystal dragon, take back every egg, collect every gem, win the final fight.
- **Win**: the final boss falls (and 100% opens the extra world). **Lose**: lives run out.

Achievement kinds:
1. Free your first dragon.
2. Free ten dragons.
3. Free all dragons of a hub.
4. Free all 80 (or all in our set).
5. Collect 100 gems.
6. Get 100% gems in a level.
7. Collect all gems.
8. Take back an egg.
9. Take back every egg.
10. Beat a boss.
11. Beat all bosses.
12. Finish a flight level.
13. Get every target in a flight level.
14. Glide across a long gap.
15. Charge through an armoured enemy.
16. Burn a big enemy.
17. Finish a level without dragonfly damage.
18. Win without losing a life.
19. Reach the final hub.
20. Open the bonus world.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Spyro the Dragon", the purple dragon hero, his design and voice | Our own title and hero from our kit (`s_catfolk`, `h_critter`) or a new small dragon |
| The dragonfly Sparx | **Glow sprite** (E11) |
| The villain and his minions, the boss characters | Section 5 replacements (E12, E13) |
| Every hub, level and boss name and their order | Our own names and 3 hubs |
| Crystal dragon elders and their hints | Crystal pets (E10) with our own hint text |
| The gem colours and chest, key and egg designs | Our own `gem` tints and models |
| Soundtrack and voices | `music_walk` and new loops |

**Not-allowed list for a building agent**: no purple dragon with horns and a gold chest piece, no yellow dragonfly sidekick, no named level or hub, no named boss, no original music, no copy of any level layout. Report each to the owner with the replacement and where it lives.

## 8. Match against what we already have

**Base it would run on**: the walking sim (`game.cpp`): third person, walk and jump, pickups of `gem` and `coin`, fixed levels and `next` chain. WHAT_WE_HAVE says no combat, no health, no enemies in it, the camera is a fixed offset, and a jump of 1 m with no glide.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Free third-person camera | fixed follow `cam.offset` | 30 | Orbit and look |
| 2 Run | walking speed 4 m/s | 70 | Tune |
| 3 Jump and glide | jump 1 m; no glide | 35 | Glide move |
| 4 Charge | none | 5 | Dash with damage |
| 5 Fire breath | sandbox bow bolts | 25 | Cone attack |
| 6 No double jump | none needed | 100 | Matches |
| 7 Flight levels | none | 5 | Fixed-line flight |
| 8 Pit and lava loss | fall out of world; lava in sandbox | 40 | Hit or life cost |
| 9 Dragonfly health | player health (sandbox) | 30 | Three-state follower |
| 10 Butterflies heal | none | 10 | Drop and pickup |
| 11 Lives | none | 5 | Counter |
| 12 Gem auto-grab | pickups | 50 | Radius |
| 13 Gems | `gem` pickups | 60 | Colour values |
| 14 Crystal dragons | `checkpoint_flag` model | 30 | Free and save |
| 15 Eggs and thieves | none | 5 | Chase and return |
| 16 Chests and boxes | `treasure_chest`, `crate` props | 25 | Break and open |
| 17 Completion | achievements | 50 | Per-level 100% |
| 18 Gem gate | gates every `gate_every` m; none count-based | 30 | Count-locked door |
| 19 Hubs and portals | `next` chain | 25 | Hub levels |
| 20 Levels and bosses | `next` | 30 | |
| 21 Portal travel | none | 15 | |
| 22 Platforms and hazards | none | 15 | |
| 23 Save | `levels.json` | 40 | Save pets freed |
| 24 Music and look | PS1 renderer | 80 | Brighter palette |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Small critters | `woolly`, `goat`, wander | 50 | Flee when hit |
| E2 Gnome patrol | `goblin` | 40 | Patrol |
| E3 Armoured | `haunted_armour` | 30 | Charge-only flag |
| E4 Large | `armoured_ogre` | 30 | Fire-only flag |
| E5 Ranged | sandbox ranged | 45 | Platformer version |
| E6 Flying | `bat` static | 25 | |
| E7 Crawlers | models | 30 | |
| E8 Egg thieves | `imp` | 15 | Flee with item |
| E9 Hazards | `spike_trap` | 30 | |
| E10 Crystal pets | models | 40 | |
| E11 Glow sprite | `fire_sprite` flyer | 40 | Follow |
| E12 Bosses | `boss` code | 25 | Five arenas |
| E13 Final villain | boss code, dragon | 25 | |
| E14 Hub helper | none | 15 | Text speaker |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Open level building | level editor, level mode | 45 | Place gems, enemies |
| F2 Hubs of levels | `next` | 25 | |
| F3 Flight stages | none | 5 | |
| F4 Gem and dragon counts | pickups, achievements | 45 | HUD counters |
| F5 Bonus world | none | 10 | |
| F6 Look | PS1 renderer | 85 | |
| F7 Sound | 54 sounds | 60 | |
| F8 Auto-player | walking-sim bot | 20 | Needs combat and collecting |
| F9 HUD | one text label | 15 | Gem count and health |

**Counts**: mechanics 24 + AI 14 + features 9 = 47 rows. At 80 or more: mechanics 2 (6, 24), AI 0, features 1 (F6) = 3 of 47 (6%).

## 9. To build (everything under 80)

**Code**
1. **Platformer combat and health** (rows 4, 5, 9-11; E1-E9): charge, fire cone, fire-only and charge-only flags, dragonfly health, butterflies, lives.
2. **Collection and gates** (rows 12-18; E8, E10; F4, F9): gems with values, crystal pets and saves, eggs and thieves, chests, completion, count-locked doors, HUD counters.
3. **Camera and glide** (rows 1, 3, 8).
4. **Hubs, portals and bosses** (rows 19-21; E12-E14; F2, F5).
5. **Flight levels** (rows 7; F3).
6. **Auto-player for the platformer** (F8).

**Model / art**
1. A small dragon hero body, a glow sprite, crystal pets, a hub portal, gem tints, five boss bodies where listed models are not enough, an egg.
picture wanted: a hub with three portals and a gem door, in our style.

## 10. Not verified

- **Looked up**: Wikipedia (six homeworlds, three abilities, Sparx colours and loss rule, butterfly healing, fire-only for big and charge-only for armoured, one boss and one flight stage per homeworld, extra world on all collected, camera complaint); a remake trophy guide (80 dragons, 12 eggs, 12,000 and 2,000 gems, 6,000-gem door, five flight names, five boss names, per-level gem totals 400 and 500, 6-7 hour estimate).
- **Still from memory**: total level count (35), gem values, lives, run speeds, enemy health, boss patterns, level contents, glide time, the sixth flight stage, door gem counts other than one, hub themes.
- **Conflict**: Wikipedia says six homeworlds but names five; five flight names in the guide against six in Wikipedia; remake figures are used only where the remake keeps the original's counts.
- **Read in our project**: `library/titles/WHAT_WE_HAVE.md` only.
- **Trademark behaviours for the owner to decide**: the dragonfly health meter, fire versus charge enemy rules and the crystal rescue are signature; mechanics kept, look and name changed.
