# Breakdown: Crash Bandicoot (1996, single-player; the first game)

Facts come from an encyclopedia page (level count, bosses, mask rule, crate kinds, fruit rule, gems, key, bonus rounds, save, camera, moves, level types) and search listings (enemy kinds, hazards, level-count disagreement). Fandom and StrategyWiki refused or were not tried, so wiki-only numbers are marked "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`. Fixed numbers for jump height, speed, crate counts per level and enemy timings were not found in any readable source, so they are from memory and flagged.

## 1. Core idea

A third-person 3D platformer on rails: Crash runs down mostly corridor-like levels (away from the camera, toward it in boulder chases, or sideways), jumps and spins, breaks crates for fruit and masks, and avoids enemies and hazards. One hit with no mask kills; a mask absorbs one hit. Level goals: reach the end, and for full marks break every crate without dying. What cannot be removed: the jump-and-spin pair, one-hit death with a mask buffer, crates that hold fruit, masks, checkpoints and hazards, 100 fruit for a life, a gem for a perfect clearing, a chase level and a boss at the end of each island, and a world map with a save system.

## 2. Mechanics

**Camera and view**
1. **Third-person rail camera**: follows behind Crash down a corridor (verified: trailing view); the camera reverses in boulder-escape levels and goes sideways in side-scroller levels (verified).
2. **Fixed depth path**: the player goes forward, back or sideways but the world is narrow; no free camera (memory).

**Movement**
3. **Run in all directions** on the path (verified: movement in all directions); a walk-and-run feel, one speed (memory).
4. **Jump**: a squashing jump that kills small enemies when landing on them (verified); a hold-for-higher jump (memory); a double-tap for a higher boost off a bounce crate (memory); no double jump (memory).
5. **Spin**: a spin attack that kicks small enemies off screen (verified) and breaks crates, can be used in mid-air for a short glide (memory); kicked enemies can hit other enemies (verified); spin has a short recovery (memory).
6. **Slide-and-jump**: a low slide and a jump from it for farther distance (memory).
7. **Ride a boar**: two levels where Crash rides a fast boar that you steer with no jump control (verified: wild boar riding levels).
8. **Vehicles and unique rails**: bridges with missing planks, temporary platforms, invisible bridges, a river that kills on touch (verified from listings: "vanishes on contact with water").
9. **Fall into a pit**: dying and restarting from the last checkpoint (verified for the pit kills).

**Combat and damage**
10. **One-hit damage**: any enemy or hazard kills Crash unless he has a mask (verified: the mask absorbs one hit).
11. **Mask stack**: one mask absorbs one hit; the third mask in a row gives a short invulnerability against small dangers (verified: temporary invulnerability to minor dangers); the mask time is about 20 s (memory).
12. **Enemy kinds by method**: stomp, spin, or both; some enemies cannot be hurt by a jump (spikes, fire, electric) and need a spin or an avoid; some enemies cannot be harmed at all (verified: unkillable boars in bridge levels).
13. **Bosses**: six boss encounters (verified: six named); each repeats a pattern three times with a faster phase; the player hurts the boss by spinning it into a hazard, dodging an attack and returning a projectile (memory).

**Crates and collectibles**
14. **Fruit**: 100 gives one extra life (verified); one crate holds a handful (memory).
15. **Crate kinds** (verified): fruit crate; mask crate; checkpoint crate (marked "C"); metal "!" crate that changes the environment (makes outline crates solid); red TNT crate that blows up 3 s after a stomp, or at once when spun (verified); unbreakable crates (verified by listings); plus plain wooden bounce crates (memory).
16. **Checkpoint**: touching a checkpoint crate saves the respawn spot inside the level (verified: checkpoint crates).
17. **Bonus tokens and rounds**: three tokens of one character open a bonus round (verified); about half the levels have one (verified); three characters set difficulty: the girlfriend's easiest and most common, the scientist's harder, the villain's hardest in only two levels (verified); falling off costs no life (verified).
18. **Extra lives and the end**: lives are shown; running out restarts the level or ends the game (memory); the starting number of lives is not stated in any source we could read.
19. **Gems**: 26 in total (verified); one for each level where you break every crate and finish without losing a life (verified); six coloured gems open extra paths inside earlier levels (verified); all 26 unlock an extra ending from the second-to-last level (verified).
20. **Key**: one key from the hardest bonus round opens one secret level (verified).
21. **Save**: unlocked by finishing the easiest bonus round (verified); saves to a memory card (memory).
22. **Level end and score screen**: after the level, a screen of crates broken out of total, a gem if earned (memory).

**World rules**
23. **World map**: a map of islands with level nodes; choose the next unlocked level (verified: map shown after a level).
24. **Thirty-two levels** (verified); three islands (memory; the encyclopedia mentions a "second island" and an archipelago, no total).
25. **Level types** (verified): forward run, boulder escape (reverse view), side scroll, boar ride.
26. **Hazards** (memory unless noted): spikes that pop up, fire jets, electric floor, swinging saws, moving rock blocks, falling sections, quicksand, water gaps, rolling boulders, stone-faced crushers.
27. **No fall damage and no timer** (memory).
28. **Difficulty**: no difficulty setting; the hardest parts are the optional gem paths (memory).

Out of scope: the sequels' extra moves (slide kick, body slam, jump-hold), two-player mode (the first game has none, memory).

## 3. Themes and features

- **Tone**: bright, cartoon, slapstick; a mad-scientist plot told in short cut-scenes; a rescue of a girlfriend (original story, not copied).
- **Settings** (memory): a jungle beach island, a ruin and jungle island, and a mad-scientist castle and lab island.
- **Look**: chunky coloured polygons on a PS1 and bold colour per area; our renderer is the same era.
- **Modes**: one single-player adventure (verified by the encyclopedia page that there is a single mode); no multiplayer. A speed-run timer is not in this game (memory).
- **Tone of death**: Crash falls, a comic spin and fade (memory).

## 4. Level layout and count

**Count**: 32 levels (verified; listings range from 30-plus to 33 depending on how secret ones are counted), reached from a hub map; two levels need a key or extra gems (verified: key to a secret level, six gems to open paths). Bosses: six (verified): one at the end of each island's set, plus the final lab boss; the boss list also includes a tribal chief, a kangaroo, a gorilla-type, a bandicoot-hater scientist and the mad scientist (names not copied).

**Layout style and rules (style only, no copy of any level):**
- **One long corridor with branches**: a straight path of platforms, bridges and gaps broken by crate stacks, with a branch for the bonus and for gem boxes.
- **Level kinds** (verified): forward, boulder escape, side scroll, boar ride.
- **Pacing**: each island starts with easy levels, gets a hazard theme (water, fire, saws), ends with a chase then a boss; later islands add reverse and vertical sections.
- **Each level**: 5-10 minutes (memory), 20-100 crates (memory), 1-3 checkpoints (memory), 0-1 bonus round.
- **Gates**: finish the level in order; gem paths and the key are optional (verified).
- **Run length**: 6-8 hours with all gems, 2-3 hours straight (memory).

**Scaled for our TV game (suggestion)**: 3 islands x 4 short levels (12) plus 1 boss each (3), 4 bonus rounds, 1 key level; each level 2-4 minutes.

picture wanted: a side-view sketch of a corridor level (platforms, crate stack, gap, checkpoint, bonus branch) in our style.

## 5. Everything with AI

The encyclopedia and listings name enemy kinds only loosely (turtles, penguins, crabs, plants, lab assistants, gangsters, slimes, boars); exact health and timings are from memory. Almost all small enemies die in one hit; bosses have a hit counter. Our replacements keep the one-hit rule and the patrol patterns, and become other creatures.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small walking critters (turtles, crabs, penguins) | One hit to kill by stomp or spin (verified for jump and spin on most enemies); patrol back and forth on a short line; touching the side kills Crash (memory) | **Pond snapper** [`crab`], **Ice waddler** [`snow_slider`], **Shell biter** [`snapping_clam`]: patrol, one-hit kills |
| E2 | Spiny or fire enemies | Cannot be stomped (hurt Crash from above); a spin works or avoiding (memory) | **Spike beetle** [`giant_beetle`, spiky tint]; **Fire sprite** [`fire_sprite`]: cannot be stomped |
| E3 | Man-eating plants | Fixed in the ground; snap when Crash is near; a spin kills (memory) | **Gulping bulb** [`carnivorous_plant`] |
| E4 | Lab assistants | Walk back and forth; a hit kills; some carry a flask (memory) | **Lab goblins** [`goblin`, white tint] |
| E5 | Gangsters with guns (a late level) | Stand and fire straight shots on a rhythm (memory) | **Dart gnomes** [`goblin`, tall hat, new tint]; **Pot sentry** [`turret`] |
| E6 | Slimes (yellow in the lab; green thrown by a boss) | Lumpy blobs that hop or slide; a stomp kills (memory) | **Bog slime** [`slime`] |
| E7 | Unkillable wild boars on bridges | Run across the bridge toward Crash; cannot be killed; must be jumped (verified: unkillable) | **Charging mud boar** [`boar`, striped tint]; the rideable boar is a **saddled boar** [`boar` with a saddle] |
| E8 | Snakes, bats and jungle critters (memory) | Flit or slither on a loop; one hit (memory) | [`snake`], [`bat`], [`rat`] |
| E9 | Boulder (chase hazard) | A huge rolling ball that chases Crash down the corridor at a rising speed, killing on contact (verified: boulder escape levels) | **Rolling stone** [`boulder_round`, huge] |
| E10 | Moving hazards (saws, crushers, fire jets, electric floors, spikes) | On fixed timers, a rhythm to be learnt (memory) | [`spike_trap`], [`spike_ball_swing`], [`boom_mic_arm` swing], [`pressure_plate`]-style plates |
| E11 | Boss 1: a tribal chief | Chases Crash around an arena; hurt by spinning him into a hazard three times (memory) | **Rubble chief** [`stone_golem`, painted]: slow giant whose arena has a stone hazard |
| E12 | Boss 2: a kangaroo | Boxes, throws a boomerang, jumps; hurt by being hit with the bounce of his own boomerang (memory) | **Spring hare** [`goat`, huge, springy]: leaps and throws a hoop |
| E13 | Boss 3: a big gorilla-like | Slams and fires a spin; hurt by dodging and hitting him from behind (memory) | **Hillside giant** [`yeti`, huge] |
| E14 | Boss 4: a sleek gangster-like animal | Fires a ranged weapon and runs; hurt by a hazard in the arena (memory) | **Slick fox** [`wolf`, tall, tinted] |
| E15 | Boss 5: a scientist with a mutating rig | Throws flasks of green slime; hurt by jumping on a platform control (memory) | **Tinker owl** [`s_wizard` body, new] throwing slime flasks |
| E16 | Boss 6: the mad scientist (final) | Fires blasts from a flying platform; hurt by returning his shots (memory) | **Sky tyrant** [`s_queen` body or `h_mage`, new hover platform `landing_pad`] |
| E17 | Jungle natives and other tribesmen (memory) | Patrol with a spear or a shield; some must be spun (memory) | [`h_hunter`, `s_ninja`] |
| E18 | Aku Aku (the helper mask) | Floats near the player; absorbs one hit; a third in a row grants brief invulnerability (verified) | **Sprite guardian** [`ghost` small mask, `fire_sprite` alt] |
| E19 | The girlfriend (tokens, bonus rounds) | Appears on tokens and in bonus rounds; no AI (verified token kinds) | **Rescue token** [`gem`]: three-of-a-kind tokens |

**Players in multiplayer**: none (single-player game).

## 6. Goals and achievements

- **Goal**: clear all levels, beat the six bosses, rescue the captive, and optionally collect all 26 gems for the extra ending.
- **Win**: the final boss falls. **Lose**: lives run out (game over; saves keep the progress).

Achievement kinds (our words):
1. Finish the first level.
2. Break every crate in a level.
3. Finish a level without dying.
4. Earn a gem.
5. Earn all gems of one island.
6. Collect 100 fruit for a life.
7. Beat the first boss.
8. Beat all six bosses.
9. Finish a bonus round.
10. Finish the hardest bonus round and win the key.
11. Escape a rolling boulder.
12. Ride a boar to the end.
13. Hold three masks and get the invulnerable burst.
14. Spin an enemy into another.
15. Blow up a TNT crate with a spin.
16. Finish a level in one go with a mask still on.
17. Find a hidden path with a coloured gem.
18. Clear a side-scroller level without a checkpoint.
19. Unlock the save.
20. Unlock the extra ending.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Crash Bandicoot" and its logo | Our own game name per record (`title`) |
| The hero (the orange marsupial with jeans, the spiky hair), his animations and voice | A different mascot body in our people kit (`h_critter`, `h_mascot`) with our own name |
| The villain, his lab, his henchmen, the girlfriend, the mask character, each boss (names, faces, voices) | Section 5 replacements (E11-E19) |
| Every level name, island name and order; the world map art | Our own names and map |
| Crates with their exact look (wooden slats, the "!" and TNT faces) | Our own crates: `crate`, `item_crate`, `cardboard_box`, `oil_drum` recoloured; our own icon marks |
| The fruit (the spotted fruit with the cartoon face) | Our own collectable: `fruit_apple` re-tinted |
| The gems (their colour set), the key, the tokens | Our own: `gem`, `key`, tokens with new icons |
| The soundtrack, spin and crate sounds | `music_walk`, `pickup` coin sounds, new loops |
| The boulder chase and the boar rides as exact scenarios | Style kept; our own levels (section 4) |
| Opening and ending cut-scenes, story | Our own short text |

**Not-allowed list for a building agent**: no orange marsupial in jeans, no pointy-hair mad scientist with an "N" on his forehead, no floating tiki mask, no spotted fruit with a face, no crate with the exact "TNT" lettering look, no original music, no copy of any named level. Report each one to the owner with the replacement and where it lives.

## 8. Match against what we already have

**Base it would run on**: the walking sim (`engine/game/game.cpp`, `worldgen.cpp`): third person, a jump (1 m), a body that plays clips, fixed levels of boxes and models, a goal, a `next` chain, pickups; the sandbox's creature AI and hearts would have to move over. WHAT_WE_HAVE says no combat, no health, no enemies, a world-relative WASD and a fixed camera in the walking sim; the base's `cam.offset` and `mover.lock` allow side-scroll and corridor views.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Rail camera | fixed follow `cam.offset` | 50 | Reverse and side views need a mode |
| 2 Fixed depth path | `mover.lock` x or z | 60 | Data |
| 3 Run in all directions | walking sim 4 m/s | 70 | Speed tune |
| 4 Jump and stomp | jump 1 m; no stomp | 40 | Landing-on-enemy rule |
| 5 Spin | none | 5 | Spin move and hit area |
| 6 Slide-and-jump | none | 5 | New move |
| 7 Ride a boar | `rideable` flag only | 5 | Mount and auto-run |
| 8 Hazard terrain | none | 15 | Missing planks, water kill, temp platforms |
| 9 Fall and restart at checkpoint | fall out of world puts you at last floor spot | 50 | Checkpoints |
| 10 One-hit death | none in walking sim | 15 | Health 1 |
| 11 Mask stack | none | 10 | Shield counter |
| 12 Stomp or spin rules | none | 5 | Per-enemy flags |
| 13 Boss pattern | `boss` code only in sandbox | 25 | Pattern boss rooms |
| 14 Fruit and life at 100 | pickups (coin, gem) | 40 | Counter and lives |
| 15 Crate kinds | `crate` prop; no breaking | 15 | Break, TNT fuse, checkpoint, metal toggle |
| 16 Checkpoint | `checkpoint` sound; none | 30 | Respawn spot |
| 17 Bonus tokens and rounds | none | 5 | Token counter, side level |
| 18 Lives and game over | none | 5 | Lives counter |
| 19 Gems for perfect runs | pickups only | 15 | Per-level crate counter |
| 20 Key | key items (sandbox) | 30 | Key to a secret level |
| 21 Save at a gate | levels.json | 40 | Progress and gem save |
| 22 Score screen | LEVEL CLEAR text | 35 | Crates broken panel |
| 23 World map | none | 5 | A level-pick map |
| 24 Thirty-two levels | `next` chain | 40 | Level data |
| 25 Level types | views only | 20 | Boulder, side and boar types |
| 26 Hazards | none (lava in sandbox) | 15 | Timed spikes, saws, fire |
| 27 No fall damage, no timer | walking sim has none | 100 | Matches |
| 28 No difficulty | none | 100 | Matches |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Small patrol critters | walking-sim creatures wander 1.5 m | 40 | Patrol and kill rules |
| E2 Spiny and fire | models only | 30 | Cannot-stomp flag |
| E3 Plants | `carnivorous_plant` model | 35 | Snap near |
| E4 Lab goblins | `goblin` | 40 | Patrol |
| E5 Gun enemies | sandbox `ranged` | 30 | Platformer version |
| E6 Slimes | `slime` blob hop | 45 | One-hit |
| E7 Mud boar | `boar` | 35 | Charge and unkillable |
| E8 Critters | models | 35 | Loop paths |
| E9 Rolling stone | none | 10 | Chase hazard |
| E10 Timed hazards | `spike_trap`, `spike_ball_swing` props | 20 | Timers |
| E11-E16 Bosses | `boss` code | 25 | Six pattern bosses |
| E17 Tribesmen | people bodies | 30 | Patrol |
| E18 Guardian | none | 15 | Floating helper that absorbs a hit |
| E19 Rescue token | `gem` | 55 | Counter and bonus trigger |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Corridor level building | level editor, level mode | 45 | Place crates, hazards, enemies |
| F2 Island sets of levels | `next` chain | 40 | Sets |
| F3 Chase levels | none | 10 | Reverse camera and boulder |
| F4 Side-scroller levels | `mover.lock` | 55 | No record uses it |
| F5 Bonus branches | none | 5 | Hidden branch |
| F6 Hub map | none | 5 | Map screen |
| F7 Look and colour | PS1 renderer | 85 | Brighter palette |
| F8 Sound and music | 54 sounds, two loops | 55 | More music |
| F9 Auto-player | walking-sim bot | 20 | Needs stomp, spin, crate, hazard play |
| F10 Cut-scenes | none | 5 | Text card |

**Counts**: mechanics 28 + AI 14 (rows E11-E16 grouped as one row) + features 10 = 52 rows. At 80 or more: mechanics 2 (rows 27, 28), AI 0, features 1 (F7) = 3 of 52 (6%).

## 9. To build (everything under 80)

**Code**
1. **Platformer combat and health core** (rows 4, 5, 6, 10-12; E1-E8, E17): stomp, spin, one-hit death, shield counter, patrol and cannot-stomp flags, kicked enemies hit others. The biggest block.
2. **Crates and collectibles** (rows 14-16, 19, 20; E19): break, fruit and lives, TNT fuse, checkpoint, metal toggle, bonus tokens, gems for perfect runs, key.
3. **Level kinds and hazards** (rows 1, 2, 7-9, 25, 26; E9, E10; F3-F5): reverse camera chase, side scroll, rideable boar, timed hazards, temporary platforms, water kill.
4. **Boss rooms** (rows 13; E11-E16).
5. **World map and save** (rows 21-24; F2, F6, F10).
6. **Bonus rounds, lives, score screen** (rows 17, 18, 22).
7. **Auto-player for the platformer** (F9).

**Model / art**
1. Retints in section 5; new: a mascot body, a floating guardian, a spotted fruit-like collectible in our own look, six boss bodies where `s_wizard`, `s_queen`, `h_mage` are not enough, crate set icons, a rolling stone, saddled boar.
picture wanted: a corridor-level side view with crate stack, gap, checkpoint, bonus branch, in our style.

## 10. Not verified

- **Looked up**: an encyclopedia page (32 levels, six boss names count, mask rules, crate kinds, TNT fuse 3 s, 100 fruit for a life, 26 gems, key, bonus rounds and difficulty order, save unlock, camera, level types, moves) and search listings (enemy kinds, hazards, unkillable boars, water kills, level-count disagreement of 30-33). Fandom and StrategyWiki not used.
- **Still from memory (not verified)**: jump heights and speeds, crate counts per level, enemy health and patrol timing, boss patterns and hits, starting lives, mask timer (about 20 s), slide-jump and glide moves, island count (three), level pacing, hazards list, run lengths, boss designs (placeholders only), crates beyond the five verified kinds, lives limit, game-over rule.
- **Conflict**: level count cited as 30-plus, 32 or 33; we use 32 as the encyclopedia states.
- **Read in our project**: `library/titles/WHAT_WE_HAVE.md` and template only; no code opened.
- **Trademark behaviours for the owner to decide**: the TNT countdown crate, the boulder chase, the mask that absorbs a hit, the spin attack; mechanics kept, look and name changed.
- **Row note**: section 8 groups the six bosses (E11-E16) as one row, giving 14 AI rows.
