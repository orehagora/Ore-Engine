# Breakdown: Super Meat Boy (2010, single player, original release)

Facts looked up on Wikipedia and web-search summaries of a game database wiki, a walkthrough and a retro guide
(fan wikis that block automated reads were not opened). Counts differ between sources; noted where. Our side comes
from `WHAT_WE_HAVE.md`.

## 1. Core idea

A one-screen precision platformer: run, jump and wall-jump to a goal through a small room full of instant-death
hazards. You die constantly and restart in under a second, and each room is tiny so a try takes seconds. Your past
runs are drawn as a ghost replay at the end. What cannot be removed: the instant restart with unlimited tries, a
run-and-wall-jump body that stays momentum-based, hazards that kill at a touch, rooms that fit one screen (or a short
scroll), and a par time that unlocks a harder twin.

## 2. Mechanics

### Camera and view
- **Fixed side view (side scrolling)**: each level is one screen or a small scroll of it (memory: some levels scroll vertically or sideways).
- **Blood trail (blood and gore)**: the red mark you leave on walls and floors stays for the whole try, showing your path.

### Movement
- **Run (sprint)**: ground speed climbs the longer you hold the button; sprint button held (memory) gives top speed.
- **Variable jump**: tap for low, hold for high (memory).
- **Wall jump and wall slide**: stick to a wall slowly sliding down and kick off it; the central skill.
- **Air control (new mechanic)**: steer in the air, with momentum kept (memory).
- **Special characters (character select)**: unlocked characters change movement (one floats briefly in mid-air) and some levels can only be played by a certain character.

### Hazards
- **Spinning saw blades (hazards)**: kill on touch; fixed, moving on rails, or spawning in sets.
- **Crumbling blocks (crumbling floor)**: fall away a moment after being stood on.
- **Other (hazards)**: salt, lava, missiles that home on you, pits and spikes (memory for the full list).
- **Moving platforms and rails**.

### Progress and rules
- **Unlimited attempts, instant restart**: dying restarts the level at once.
- **Replay (replay ghost)**: after clearing, all attempts are shown at once as overlapping runs.
- **Par time (time trial)**: clearing under it gives an A+ and unlocks the dark-world twin of that level.
- **Collectibles**: bandages, one per level in some levels; they unlock characters (memory 1 per bandage rule); 20 per chapter in the first five chapters.
- **Warp zones (bonus stage)**: hidden portals in a level lead to bonus stages, either in an 8-bit look with a three-life limit or a theme of another indie game.
- **Level unlocks**: levels can be played in any order but a set number must be cleared to open a chapter's boss; boss unlock is 17 of 20 light levels (one source).
- **Levels counted**: over 300 levels in total (Wikipedia); 20 light plus 20 dark per chapter for 5 chapters (sources differ; one source says forty per chapter).
- **Level editor and community levels**: released May 2011; not the base release (left out of scope).
- **Saves (save and load)**: automatic per level.

## 3. Themes and features

- Bright cartoonish handmade look with grotesque but light-hearted gore; chapter themes (forest, hospital, salt factory, hell, a final lab).
- Light and dark versions of each chapter: the dark one is harder, same layout style, tilted palette.
- Chiptune-flavoured fast soundtrack that changes by chapter.
- Cutscenes between chapters; a plot of a rescue (replaced entirely).
- Old-game cameos in warp zones (not copied).

## 4. Level layout and count

- Layout style: each level is one flat room, solid blocks and hazards, start left, goal right-ish (memory); 15-30 s clear time expected.
- Count: 5 main chapters each with 20 light and 20 dark levels, plus boss, warp zones (3 levels each, 2-4 per chapter, sources differ), a chapter 6 of secret levels, a bonus alley chapter after it, and a last chapter of 5 levels that only the main character plays followed by a two-part final boss (sources: game database wiki, retro guide, Wikipedia).
- Progression order: clear n of 20 to open the boss; boss opens next chapter; secret chapters open after.
- Run length: a few hours for the main route, far more for A+ on everything (memory).
- Never copied: any specific level.

**Units in play order** (the original's own units; sources in section 10). Chapter themes from section 3; level counts as sourced there; minutes are memory:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Chapter 1: a forest of rooms among the trees | 20 light levels, the boss after 17 of them (one source), dark twins, warp zones | about 30-45 minutes for the light levels and boss (memory) | Run, variable jump, wall jump and slide, saws fixed and on rails, crumbling blocks, bandages, the first chase boss |
| 2 | Chapter 2: a hospital | 20 light levels, a boss | about 45-60 minutes (memory) | Thrown and spawned saws, needles and pits, the light-vulnerable boss |
| 3 | Chapter 3: a salt factory | 20 light levels, a boss | about 60 minutes (memory) | Salt hazards, rhythm turrets, conveyor and moving rails, the mirror boss |
| 4 | Chapter 4: hell, among lava | 20 light levels, a boss | about 60-90 minutes (memory) | Lava, homing missiles, the corpse-golem boss lured into a spike wall |
| 5 | Chapter 5 (theme memory) | 20 light levels, a boss of three worms | about 60-90 minutes (memory) | The hardest light levels, worms on tracks |
| 6 | The last chapter in a laboratory, then the secret and bonus chapters | 5 levels for the main character, a two-part final boss; secret and bonus chapters after (sources in section 10) | about 30-60 minutes, far more for the secret chapters (memory) | The rocket mech and the collapsing bridge |

**Unit 1 for our build**: chapter 1 as a forest of one-screen rooms among the trees (kind of place: a forest), 20 light levels of 15-30 s each and its boss, about 30-45 minutes (memory).

## 5. Everything with AI

There are almost no AI creatures; the hazards are timed machines. Bosses are scripted chase or avoid rooms.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Spinning saw blades (fixed, rail, thrown) | Move on a fixed path at constant speed; touch kills; some launch from a spawner. | **Whirl disc**: new model, rusted toothed ring on an arm. |
| E2 | Homing missiles | Chase the player along a slow turn arc, explode on touch or wall. | **Hover mine** [`hover_mine`] with a homing path (new behaviour). |
| E3 | Turrets or cannons that fire in a rhythm | Fixed positions, shoot at a fixed interval, projectile kills. | **Turret** [`turret`]. |
| E4 | Falling crumbling blocks | Drop a short time after you touch them. | **Spore plate** (new block). |
| E5 | Mech boss piloted by the villain | Chases the player through a scripted room; defeated by luring it into hazards. | **Rust crab** [`crab`], re-tinted, big; lured into saws. |
| E6 | Blood monster boss | Chases; evaporates in light when you open a roof. | **Ember-slime** [`slime`] melts when light flips on. |
| E7 | Clone boss | Copies your path with a delay; defeated by floods. | New model **Mirror lump**, repeats your moves. |
| E8 | Golem made of corpses | Chases; defeats itself by hitting a spike wall. | **Stone golem** [`stone_golem`]. |
| E9 | Three worms (final chapter boss in groups) | Move on set tracks; lured into saws. | **Sand worm** [`sand_worm`] x3. |
| E10 | Final boss: rocket launcher mech and a collapsing bridge | Fires rockets in a rhythm; destroy the bridge under him; scripted. | **Mech walker** [`mech_walker`], retinted. |

Boss pattern coverage: chase, lure into hazard, delayed mirror, rocket rhythm, environment collapse.

## 6. Goals and achievements

- **Goal**: clear every chapter and its boss, then A+ the levels for the dark twins.
- **Win**: clear a chapter's levels, beat its boss, reach the final one.
- **Lose**: none; death is a restart.

**Unit 1 must-complete** (each one a check can tell is done):
- Reach the goal of chapter 1's first level.
- Clear 17 of chapter 1's 20 light levels to open its boss.
- Beat chapter 1's chase boss.
- Clear one level under its par time to open its dark twin.
- Pick up one bandage.
- Achievement kinds: 1 clear the first level; 2 A+ the first n levels; 3 clear a chapter; 4 beat each boss; 5 find a warp zone; 6 finish a warp zone; 7 collect n bandages; 8 unlock a special character; 9 clear a level in under half the par; 10 die n times; 11 clear a level on the first try; 12 clear n levels in a row without dying; 13 beat a dark twin; 14 clear a chapter on the dark side; 15 find a secret chapter; 16 clear the last chapter; 17 collect every bandage of a chapter; 18 finish a boss without dying.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The hero, his partner and the villain | New characters; the hero is a block of jelly or similar; `h_critter` or a new model |
| Boss names and mechs | Per section 5 |
| Chapter themes and every level | Written fresh from the layout rules |
| The special unlockable characters from other games | Our own: new bodies with one ability each |
| Bandage items and warp-zone nods | A new pickup (use `heart` or `coin`) and our own bonus stages |
| Soundtrack | Our `music_walk` |

Not allowed for a building agent: any level, chapter or boss name, the plot, the characters from other games, the music.

## 8. Match against what we already have

Base (corrected 30 Nov 2026): the **walking sim** in **side view** (finished) with the **platformer move set** (variable jump, wall jump, coyote time, speed-fading acceleration; finished), **level pieces** (moving platforms, spike hazards, exits), `falling_platforms` (timer or flag movers; walking sim only), `collectibles`, the HUD `timer`, **walking-sim combat** and **boss phases** for the chase bosses. Missing: saws that move along rails as hazards, the attempts replay (replay-ghost logic is not wired), the blood trail, par ranks and dark twins.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side view | side view mode (finished) | 85 | Follow camera for scrolling rooms |
| M2 Blood trail | mining crack overlay | 5 | Paint-on marks |
| M3 Run with ramp-up speed | platformer acceleration fading with speed; sprint | 60 | Longer ramp to top speed |
| M4 Variable jump | platformer variable jump | 85 | Use |
| M5 Wall jump and slide | platformer `wall-jump` | 80 | Wall slide speed as data |
| M6 Air control | platformer air control | 70 | Momentum tuning |
| M7 Special characters | character-select logic (extras_a, not wired) | 30 | One ability per body |
| M8 Saw hazards | `hazard` pieces; moving `platform` pieces | 50 | A moving killer on a rail new |
| M9 Crumbling blocks | `falling_platforms` (timers or flags) | 70 | Fall a moment after a touch |
| M10 Other hazards | `hazard` spikes: a death without combat | 70 | Lava and salt as hazard kinds |
| M11 Moving platforms | level pieces moving `platform` (loop, ride) | 90 | Use |
| M12 Instant restart | hazard death to the start; `instant_retry` (needs combat) | 70 | Under-1 s restart |
| M13 Replay of attempts | replay-ghost logic (not wired) | 30 | All attempts at once |
| M14 Par time and A+ | HUD `timer`; level bonus tally (time under par) | 50 | A+ rank and twin unlock new |
| M15 Collectibles | `collectibles` count (drawn with combat) | 80 | Bandage as a placed thing |
| M16 Warp zones | `next` links; nothing hidden | 30 | Hidden link to a bonus stage |
| M17 Level order and unlock gates | `next` chain and level select | 50 | Clear 17 of 20 gate |
| M18 Save per level | save slots and level progress | 70 | Per-level best |
### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Saws | moving `platform` with a hazard | 50 | Saw on a rail |
| E2 Homing missiles | bolts | 25 | Turning projectile |
| E3 Rhythm turrets | `turret` ranged kind in combat | 70 | Interval as data |
| E4 Crumbling plate | `falling_platforms` | 70 | Plate look |
| E5 Mech boss chase | boss phases; walking-sim chase | 50 | Lure into hazards script |
| E6 Light-vulnerable boss | triggers and boss phases | 50 | Light flips on as a trigger |
| E7 Mirror boss | replay-ghost logic (not wired) | 30 | Delayed copy of the player |
| E8 Golem boss | `stone_golem`, chase, boss phases | 60 | Lure script |
| E9 Worm trio | boss phases; level movers | 40 | Track movers |
| E10 Final boss | boss phases; guns projectiles | 50 | Rocket rhythm, bridge collapse |
### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One-screen rooms | fixed level boxes in side view (finished) | 80 | Rooms in the level editor |
| F2 Chapter structure | `next` chain and level select | 50 | Chapter records |
| F3 Light and dark twins | none | 5 | Tinted copies |
| F4 Level HUD (timer, deaths) | HUD `timer` and `counter` widgets | 75 | Time and deaths |
| F5 Bright cartoon look | PS1 look | 40 | Palettes |
| F6 Sounds | `jump`, `hit`, `level_clear` | 70 | A few more |
| F7 Achievements | `achievements.cpp` | 75 | New list |
| F8 Level editor | level editor: pieces, hazards, creatures | 60 | Saws on rails new |
| F9 Unit 1: a forest chapter of 20 one-screen rooms and a boss | side view, platformer set, level pieces, HUD timer | 70 | Moving saws and the boss chase script new |

**Counts:** 18 mechanics, 10 AI things, 9 features = 37 rows. At 80 or more (after the 30 Nov 2026 rescore): 6 (M1, M4, M5, M11, M15, F1) of 37 (16%; was 0 of 36).

## 9. To build (everything under 80)

### Code
1. **Run ramp and air control tuning** on the platformer set (wall jump and variable jump exist) (M3, M6).
2. **Instant restart without combat, kill on touch from moving things** (M8, M12).
3. **Moving hazards on paths** (M8, M11, E1, E9, E3).
4. **Level select, par timer, rank, chapter unlock** (M14, M17, M18, F2, F3, F4).
5. **Attempt replay** (M13).
6. **Boss scripts** (E5-E10).
7. **Warp links, special-body abilities** (M7, M16).
8. **Crumbling plates and homing mines** (M9, E2, E4).

### Model / art
- Whirl disc, jelly hero, spore plate, mirror lump, bright cartoon palette (F5).
- picture wanted: a one-room level with saw and wall-jump gaps, for tone.

## 10. Not verified

- Looked up: Wikipedia (more than 300 levels, par time to A+ to dark world, warp zones, boss list, releases, characters); a game database wiki and retro guide summaries (5 chapters, 20 light levels, boss at 17 of 20, 7th chapter, last chapter of 5 levels); a walkthrough (20 bandages in each of the first five chapters).
- Level and warp zone counts conflict between sources (40 per chapter vs 20+20; warp zones 3-4 per chapter); numbers here are best fits.
- Still from memory: run speed behaviour, variable jump, sprint button, hazard list beyond saws and crumble blocks, scroll behaviour, run length, controller details.
- Edition: original 2010 release only; the later level editor and extra characters are out.
- Our project: only WHAT_WE_HAVE read.
- Owner decision: wall-jump plus instant restart is the trademark; kept.
- Deepen pass (30 Nov 2026): no new lookup (section 3's chapter themes and section 4's sourced counts give the units). From memory: chapter 5's theme, the hazards named per chapter, every minute figure. Added the unit table (6 rows by chapter), the unit 1 line (a forest), bold Goal/Win/Lose, unit 1 must-complete, row F9; tagged 12 section 2 names (11 mapped, 1 new mechanic). Rescored 30 stale rows against WHAT_WE_HAVE (side view mode, platformer move set, level pieces, falling platforms, instant retry, `collectibles`, HUD timer, level tally, level select, save slots, boss phases, walking-sim combat, replay-ghost and character-select logic, level editor): 0% -> 16%; corrected the section 8 base line and section 9 items 1-2.
