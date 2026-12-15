# Breakdown: Larax & Zaco (1996, DOS, one or two players)

**INSUFFICIENT INFORMATION.** Enough is public to describe the loop and the controls, not enough to list the enemies,
bonus kinds or most mechanics honestly. This file records what is known, what is not, and a rough match. The depth
floor does not apply.

Facts came from the public decompilation project's docs (`Hubert-Rybak/lezac-decompilation`, written about the v1.0
shareware release) and the DOSGames.com page for the game. A web search found no review or manual text mentioning
enemies. Nothing was played.

## 1. Core idea (known)

A side-view platform game in which you carry bombs and bring down buildings. Each level is finished by reaching two
targets: a set number of one kind of collectable bonus, and a set percentage of the structures destroyed. Buildings fall
apart into many small pieces and rubble. Your own bombs hurt you, so placing them is the skill. Without the
"blow up the structures" part it would be an ordinary collect-and-jump game.

## 2. Mechanics (known)

- **Side view, scrolling playfield (side scrolling)**: parallax backgrounds, a switch for the backdrop, a key to make the playfield narrower or wider (one player), 320 x 200, 16-colour-ish VGA art with a 768-byte palette; 250 sprites in the shareware data.
- **Controls (new mechanic)**: left, right, down (drops through one-way platforms and works special platforms), jump, fire; second player has own keys; a key to change bomb type; Esc to abandon.
- **Four bomb types (explosives)**: the new-game counts were read from the code as 200, 20, 6 and 0; the HUD shows blue as 99 for 200. Range from small and harmless to strong (website). Names of the types beyond colours blue and green are unknown.
- **Throwing**: a thrown bomb takes 1.5 times your sideways speed plus an upward kick, so a standing throw goes straight up and falls on you.
- **Blasts (explosives)**: push structure tiles and debris; tiles fall as boulders and small pieces (11-byte debris records and 15-byte moving group records exist).
- **Destruction percentage (new mechanic)**: each level has a target (observed: level 1 starts at 50, level 2 at 60); the HUD counts it down to 00.
- **Bonus objective (collectibles)**: collect N of one bonus tile kind (observed: level 1 needs 1, level 2 needs 3). Some bonuses can appear from settled debris (random tile 107 to 111); a falling bonus can shatter.
- **Energy and lives**: monster contact and your own bombs drain energy; at zero a life icon is lost; with the objective still intact you return at the level start, with it destroyed the level restarts.
- **Special platforms and telepods (new mechanic)**: implied by the help text and a tile id used only in levels 3 to 6 (not confirmed).
- **Score and hall of fame**: 32-bit score; seven stored records (starting at 10,000 each); a records screen.
- **Level complete tally (level bonus)**: shows destruction and bomb bonuses, then a "get ready" screen.
- **Two players (split screen)**: split screen, red character on the left, blonde on the right, each with own energy, score, lives and bombs; shared objective box.
- **Menu (new mechanic)**: one player, two players, info, instructions, records, language toggle Italian or English.
- **Timing (new mechanic)**: the game times 30-frame blocks and adapts its speed.
- **Sound (new mechanic)**: PC speaker only (no sound card).

## 3. Themes (known)

Night-city backdrop (observed), buildings, pillars, platforms and boulders. Tone: cartoon destruction. Two characters.
Italian author, Italian and English text.

## 4. Level layout and count

- 7 levels in the shareware data (tile sizes 60x33, 100x53, 150x60, 100x58, 110x62, 180x64, 140x52); played in order; above 7 the game ends.
- Destruction targets in the headers: 50, 60, 20, 70, 65, 40, 10 (the project reads a header byte that matched the HUD in levels 1 and 2 only, so the rest are unconfirmed).
- Bonus counts: 1, 3, 7, 3, 8, 8, 1.
- Level 7 loads a different sprite set and a different monster file.
- Layouts are not recorded here (never copied).
- Time: no source gives play times; a level of this size is about 3-8 minutes (memory), the 7 levels about 30-50 minutes (memory).

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Level 1: a night city block of buildings and platforms (city) | 60 x 33 tiles | about 3-5 minutes (memory) | walking, jumping, dropping through platforms, the first bomb kinds, a 50% destruction target, 1 bonus |
| 2 | Levels 2-3: bigger city blocks (city) (memory for level 3's look) | 100 x 53 and 150 x 60 tiles | about 4-8 minutes each (memory) | higher targets, more bonuses, special platforms from level 3 (unconfirmed) |
| 3 | Levels 4-6: city blocks with special platforms and telepods (city) (memory) | 100 x 58 to 180 x 64 tiles | about 5-8 minutes each (memory) | 8-bonus levels, the widest level |
| 4 | Level 7: a different look and monster set (kind of place unknown) | 140 x 52 tiles | about 4-6 minutes (memory) | its own sprites and monsters, then the end |

**Unit 1 for our build**: unit 1, level 1: a night city block of buildings and platforms, 60 x 33 tiles (about 60 x 33 m at 1 m a tile), about 3-5 minutes (memory).

## 5. Everything with AI

Not known. The code has up to 30 extra actors at once, 38-byte actor records, spawner records that create actors on a
timer and replenish them when one dies, and a monster file with 7 actors in one inspected case. The kinds, their speed,
health and attacks were not documented in anything readable. A single "monster contact drains energy" rule was observed.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Monsters (kinds unknown, timed spawners, contact damage) | contact drains energy; spawn count capped at 30 actors; counters per spawner | any of our enemy models, e.g. `slime`, `spore_puff`, `rat`; walkers that drain 1 energy on touch; behaviour to be confirmed from play |

## 6. Goals and achievements

- **Goal**: in each level, bring down the set share of the structures and collect the set number of one bonus kind, without blowing yourself up.
- **Win**: clear all 7 levels.
- **Lose**: lose all lives.

**Unit 1 must-complete** (each one a check can tell is done):
- Bring the level 1 destruction counter from 50 down to 00.
- Collect the 1 bonus level 1 asks for.
- Throw a bomb of the second kind.
- Reach the level complete tally with at least one life left.

Own achievement kinds: first building down; whole building in one blast;
level cleared with 100 % destruction; no energy lost; all four bomb types used; bonus found in rubble; two-player clear;
beat the top record.

## 7. What must be renamed or redesigned

| The original's own | Our replacement |
|---|---|
| Title and the two character names; both characters' looks | new names and new bodies from the finished people models |
| The seven levels and their building layouts | our own rule-built levels, 7 sizes in the same range |
| Bomb colours and names | invented names |
| Italian text | our own text |

Not-allowed list: no level copies, no sprites, no character names, no hall-of-fame names.

## 8. Match against what we already have

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Side view scrolling | side_view_mode camera with `bounds` | 80 | no parallax layers |
| Walk, jump, drop through platforms | platformer move set; side view `thin` platforms (S drops through) | 90 | as is |
| Throwing bombs | guns `throwing` (frag, 2.2 s fuse), `lobber` | 75 | 1.5 x walking speed plus a kick as data |
| Four bomb types | guns kinds as data, switching keys | 70 | counts per kind as `ammo` |
| Destroyable buildings in many pieces | physics bodies with `breaks`; guns blast | 40 | structure tiles that fall apart |
| Debris physics | rigid_body_and_ball_physics boxes that stack and fall | 50 | boxes never turn |
| Destruction percentage goal | none | 10 | a share-of-structures counter |
| Collect N of one bonus | `collectibles` n/N | 85 | as is |
| Energy and lives | walking-sim combat health; HUD `icons` | 50 | a lives counter is new |
| Two-player split screen | `seats` split view (the second seat is always the auto-player) | 70 | extra seats do not fight or throw |
| Monsters | walking-sim combat creatures held to the plane (`mover.lock`) | 60 | kinds unknown |
| Hall of fame, score | `high_scores` table, `score_counter` | 85 | as is |
| Menu and level chain | main menu and `next` chain | 75 | |
| Level complete tally | `level_tally` | 80 | as is |

14 rows, 5 at 80 or more (36%) (was 13 rows, 0 at 80 or more, 0%, before the 30 Nov 2026 rescore). Biggest builds: breakable structures with debris, bomb throwing, destruction goal.

## 9. To build

Code: breakable structure tiles and debris (lifts destroyable buildings 40, debris 50); destruction percentage counter (10); lives counter (energy and lives 50); throwing tuned to the original's arc (75); seats that throw (70). Model / art: new characters, 7 levels worth of building pieces. Picture wanted: none.

## 10. Not verified

- 30 Nov 2026 deepen pass: one web search (summaries of dosgames.com and myabandonware.com): developer and publisher Zanobi Software, DOS 1996, needs a 386 and VGA, two players at once, parallax, hall of fame, Italian and English; no review describes enemies. Added: the time line and unit table (levels grouped, minutes all (memory), unit 1 a night city block), unit 1 line, Goal/Win/Lose and the unit 1 must-complete list, numbered section 5 row, bracket ids on 12 section 2 names, the level tally row. Rescored 13 section 8 rows (0% -> 36%). The file stays INSUFFICIENT INFORMATION (enemies, bomb effects and bonus kinds unknown), so it is short on purpose.
- Read: the decompilation project's emulator-baseline, analysis and layout docs (GitHub raw), the DOSGames.com page, one web-search summary.
- Unknown: enemy kinds and behaviour, the four bomb effects, bonus kinds, health numbers, level 3 to 7 play, the manual's text, the two-player claim is contradicted on one site (the project observed two-player mode directly, so it exists).
- Opaque header bytes: the destruction percentages for levels 3 to 7 are inferred.
- Our project read through WHAT_WE_HAVE only.
- Page text addressing me: none seen.
