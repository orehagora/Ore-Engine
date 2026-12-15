# Breakdown: Centipede (1981, single player or alternating two players, vertical single screen)

Facts from Wikipedia ("Centipede (video game)") and arcade-history.com; anything else is marked "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A small shooter sits in a strip at the bottom of one screen full of obstacles and shoots upward at a long chain that zig-zags down the screen. Each shot chain piece turns into an obstacle, so the field gets denser and steers the chain. Shooting a middle piece splits the chain in two, and each half has its own head. Three pests (a dropper, a diagonal zig-zagger and a side-crosser) wreck or poison the obstacles. Cannot be removed: the zig-zag drop-a-row movement, split-on-hit, obstacles that take four shots, a player confined to the bottom fifth, and the poison dive.

## 2. Mechanics

**Camera and view**
- **Fixed single screen**, no scroll, top-down view of a grid about 30 columns wide (memory: 30 x 30 cells).
- **HUD (new mechanic)**: score, high score, spare shooters in the top row (memory).

**Movement**
- **Shooter move (new mechanic)**: moves in both axes with a trackball, one fire button (arcade-history); vertical movement is limited to the lowest fifth of the field, about five obstacle rows high (arcade-history).
- **Chain move (new mechanic)**: travels sideways along a row; when it meets an obstacle or the screen edge it drops one row and reverses (arcade-history). Moves in single steps on a grid (memory).
- **Bottom bounce (new mechanic)**: a chain that reaches the bottom row turns back up inside the player's strip (memory).
- **Poison dive**: a chain touching a poisoned obstacle runs straight down to the bottom (arcade-history).

**Combat**
- **Shot (shooting)**: a dart straight up; one shot on screen at a time (memory), fast rate while held (memory).
- **Chain hit (new mechanic)**: the hit piece becomes an obstacle; a middle hit splits the chain in two and the rear half grows a new head (Wikipedia).
- **Obstacle hits (breakable props)**: each takes four shots to remove (arcade-history, Wikipedia); a damaged one shows its state by shape (memory).
- **Dropper pest (new mechanic)**: two shots to kill; the first makes it faster (arcade-history); leaves new obstacles behind as it falls; stops falling once five or more obstacles stand in the player strip (arcade-history); appears from the second wave on (arcade-history).
- **Zig-zag pest (new mechanic)**: moves diagonally or straight up and down, eats obstacles it crosses, kills the shooter on contact and dies with it (arcade-history); appears in the first wave (arcade-history).
- **Side-crosser pest (new mechanic)**: enters from either side when a chain has fewer than eleven pieces, poisons obstacles it crosses, speeds up as the score rises (arcade-history).
- **Contact (new mechanic)**: touching any chain piece or pest costs a shooter.

**Resources and scoring**
- **Points (score)**: obstacle 1; chain body piece 10; chain head 100; dropper 200; zig-zag pest 300 / 600 / 900 by how near it is when shot; side-crosser 1,000 (Wikipedia, arcade-history).
- **Restoring bonus (level bonus)**: after losing a shooter, damaged and poisoned obstacles are restored, 5 points each (Wikipedia, arcade-history).
- **Extra shooter (extra lives)**: every 12,000 points by default (Wikipedia); starting lives 3 (memory).

**World rules**
- **Wave loop (enemy waves)**: the first chain is 10 or 12 pieces including the head (Wikipedia); each later chain is one piece shorter and comes with one extra fast single head; when all pieces are single heads the cycle starts over at full length (Wikipedia). Endless.
- **Speed (new mechanic)**: the chain descends faster as the field fills with obstacles (Wikipedia); chain and pests speed up each wave (memory).
- **Two-player**: alternating turns (memory).

**Saving and UI**
- **High score**: kept while powered (memory). Sound: shot pip, chain footstep beat, pest buzzes, bonus chime (memory).

## 3. Themes and features

- Tone: tense, quick, buzzing garden of glowing obstacles on black.
- Modes: endless waves; two-player turns.
- No story. The screen is the whole game.

## 4. Level layout and count

- One screen layout reused forever: a field of randomly scattered obstacles (about 30 at the start, memory), a player strip at the bottom fifth (arcade-history).
- Counts: 1 chain of 10 or 12 pieces (Wikipedia), 3 pest kinds, 1 player; waves unlimited.
- Pacing: waves last 30-90 seconds (memory); the field is never reset between waves except by restoration after a death.
- Layout style: the obstacle field is random each game, not a fixed map, so no copy issue.

**Units in play order** (the original's own units; sources in section 10). A screen game: one black field of scattered obstacles, no kind of place; the units are its waves:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Wave 1 (one screen, fresh random obstacle field) | one chain of full length, about 30 obstacles (memory) | about 1-2 minutes (memory) | chain march, split, shot, obstacles, zig-zag pest, side-crosser once the chain is short |
| 2 | Waves 2 to the end of the first cycle | chain one piece shorter each wave plus one more fast single head | about 1-2 minutes each (memory) | dropper pest from wave 2; more heads; faster pests |
| 3 | Later cycles | full-length chain again, faster (memory) | about 1 minute each (memory) | denser field kept from earlier waves; no new things |

**Unit 1 for our build**: wave 1, the single screen with one full chain and a random obstacle field, about 1-2 minutes.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Chain body pieces (9-11 per chain) | Travel as one line; each piece follows the one ahead; reverse and drop a row at obstacles and edges; 10 points; hit turns into an obstacle and splits the chain | **Bead worm** body pieces (new model: a glowing round bead on short legs, one per piece) |
| E2 | Chain head | Leads the line, 1 hit, 100 points; a new head grows on the rear half after a split; extra single heads are faster | **Bead worm head** (new model: a bead with two lamp eyes) |
| E3 | Dropper pest | Falls straight down from the top at random columns, 2 hits (first speeds it), 200 points, drops new obstacles while the strip holds fewer than 5, from wave 2 | **Glass jelly** [`jellyfish`] |
| E4 | Zig-zag pest | Crosses diagonally and up/down changing direction, eats obstacles it touches, kills the shooter on contact, 300/600/900 by distance, from wave 1 | **Rock crab** [`crab`] (scuttles sideways in 45-degree steps) |
| E5 | Side-crosser pest | Enters from a side when a chain has under 11 pieces, walks straight across, poisons obstacles it crosses (poison sends chain pieces straight down), 1,000 points, faster with score | **Burrow rat** [`rat`] |
| E6 | The wave manager | Chain length, extra heads, pest timing and speed per wave | wave manager (no model) |

The player's shooter is not AI. In two-player mode the other player only takes turns (no live opponent).

## 6. Goals and achievements

- **Goal**: score as high as possible.
- **Win**: no ending; each chain cleared is a wave won.
- **Lose**: all shooters are lost.

**Unit 1 must-complete** (each one a check can tell is done):
- Shoot every chain piece of wave 1, heads from splits included.
- Split the chain at least once.
- Shoot at least one pest.
- Keep at least one shooter to the end of wave 1.

- Achievement kinds (our words): first chain piece shot; first head shot; split a chain; clear wave 1; clear wave 5; clear wave 10; kill a dropper; kill a zig-zag pest at its highest tier (900); kill a side-crosser; let a poison dive reach the bottom and survive; clear a wave without the strip ever holding more than 3 obstacles; clear a wave without shooting an obstacle; reach 12,000 (extra shooter); reach 50,000; reach 100,000; lose a shooter to a pest; clear a wave with no lost shooter; shoot ten chain pieces in one wave without a miss.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Centipede", "Bug Blaster", "Millipede" | Typed prompt title; a **Bead Garden** game name (`library/prompts.json`) |
| The chain's centipede look, the flea, spider and scorpion looks | Bead worm, glass jelly, rock crab, burrow rat (section 5) |
| The mushroom look (colours, shape, damage frames) | **Glow stones** or barrel cacti [`cactus_barrel`] in 4 damage states |
| The shooter's look | Turret [`turret`] |
| Music, sound effects, pixel art, colour scheme | Our own sounds from `assets/sounds`; our palette |

Not allowed: the name, the segment-and-head silhouettes, the three pest silhouettes, the mushroom shape, the shooter silhouette, the sounds, pasted pixel art. Generic words (chain, dart, poison) may stay.

## 8. Match against what we already have

Base it would run on: walking sim as a fixed level with `cam.offset` straight above and a locked view; the sandbox's creature bolts are the only projectile AI but are first-person, voxel based. No grid or turn-step movement exists.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed single screen top-down | `cam.offset` straight above | 50 | Locked camera, field size; test it |
| M2 HUD (score, spares) | one text label | 30 | Counters in 2D layer |
| M3 Shooter move, 2 axes, bottom strip | walking sim `mover`, no strip limit | 40 | Bound box on the mover |
| M4 Chain move: row steps, drop, reverse | wander legs only | 10 | New grid-step snake |
| M5 Chain split and new head | none | 0 | New |
| M6 Poison dive | none | 0 | Rule on the chain |
| M7 Dart, one on screen | bow arrows, first person | 25 | Straight shot with cap |
| M8 Obstacles with 4 hits | block mining cracks (blocks only) | 30 | Placed props with hit counts |
| M9 Pest rules (dropper, zig-zag, side-crosser) | creature data attacks | 20 | Scripted paths |
| M10 Contact kills shooter | creature `damage` | 40 | One-hit life loss |
| M11 Points table, 3-tier score | stat counters | 25 | Data |
| M12 Restore obstacles bonus | none | 0 | Rule |
| M13 Extra shooter per 12,000 | player health only | 10 | Lives counter |
| M14 Wave loop, shorter chain plus fast head | `next` chain | 15 | Endless wave data |
| M15 Speed rise with density | none | 0 | Rule |
| M16 Sound | `shoot`, `explosion`, `enemy_die`, `hurt`, `game_over`, music | 70 | Beat sound new |
| M17 High score | `user://achievements.json` | 30 | New field |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Chain body pieces | none (no linked bodies) | 5 | New chain entity |
| E2 Chain head | `giant_beetle` model for look only | 5 | New |
| E3 Dropper | `jellyfish`, `flyer` motion set | 30 | Vertical path, 2 hits |
| E4 Zig-zag pest | `crab` model | 30 | Diagonal path data |
| E5 Side-crosser | `rat` model | 30 | Straight path, poison |
| E6 Wave manager | none | 0 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Single-screen layout | fixed level, TV picture 276 x 191 | 55 | Adjust ratio |
| F2 Random obstacle field | `worldgen.cpp` prop jitter | 40 | Small grid scatter |
| F3 Obstacle models | `cactus_barrel`, `boulder_round` | 80 | Four damage states as retints |
| F4 Shooter model | `turret` | 90 | As is |
| F5 Main menu | `game.cpp _menu` | 90 | Title only |
| F6 Achievements | `achievements.cpp` | 45 | New counters |
| F7 Pause and options | `hud.cpp pause_menu` | 85 | Reuse |
| F8 Auto-player | walking-sim bot | 5 | Aim-and-dodge brain |

Counts: mechanics 17 + AI 6 + features 8 = 31 rows. At 80 or more: 4 of 31 (13%) (F3, F4, F5, F7).

## 9. To build (everything under 80)

**Code**
1. Grid-step chain with split, head regrowth, drop-and-reverse and poison dive (lifts M4, M5, M6, E1, E2).
2. Wave manager: chain length, extra heads, pest timing, speed rise (lifts M14, M15, E6).
3. Pest paths and rules (lifts M9, E3, E4, E5, M12).
4. Shot with cap, obstacle hit counts, contact loss, lives and points, high score (lifts M2, M7, M8, M10, M11, M13, M17, F2).
5. Camera lock and strip bound (lifts M1, M3, F1).
6. Aim-and-dodge bot (lifts F8).

**Model / art**
- New: bead worm body and head (E1, E2). Retints for four obstacle damage states.
- picture wanted: a full screen at 276 x 191 with one chain and an obstacle field, to check pieces stay readable.

## 10. Not verified

- Looked up: Wikipedia "Centipede (video game)" (segment points, 10 or 12 pieces, shorter chain plus fast head cycle, four hits per obstacle, pest points and notes, 12,000 extra life, 5-point restoration); arcade-history.com (trackball and one button, bottom-fifth strip, flea stops at five obstacles in the strip, flea from wave 2, spider in wave 1, scorpion when fewer than eleven pieces, poison dive); web-search summaries agreeing.
- Still from memory: starting lives 3; grid size 30 x 30; initial obstacle count 30; one dart on screen; bottom bounce; wave durations; speed rise rules; two-player turns; HUD layout; sounds.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the chain split-on-hit is the trademark behaviour; kept with a new bead-worm look and name.
- Deepen pass 30 Nov 2026: no new lookup; the unit table follows the chain-length cycle already sourced from Wikipedia. New (memory): minutes per wave, faster chain in later cycles.
