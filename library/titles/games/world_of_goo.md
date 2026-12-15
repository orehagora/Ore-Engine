# Breakdown: World of Goo (2008, single-player physics construction puzzle)

Facts looked up: Wikipedia (release, platforms, 48 levels, chapter structure, OCD, tower sandbox, physics engine, development) and web-search summaries (goo kinds named by walkthrough sites; chapter titles list). StrategyWiki and Fandom refuse reads; a magazine retrospective returned no body text. Our side from `library/titles/WHAT_WE_HAVE.md`.
"(memory)" marks numbers not confirmed. Edition: the first game only (the 2024 sequel is left out).

## 1. Core idea

Mouse-only 2D physics building. Loose balls of goo roam a landscape. You pick one up and drop it onto a structure; it links itself to nearby goo with springy strings, so you grow bridges, towers and cantilevers that wobble and sag. The goal is to bring a set number of balls to an exit pipe that sucks them in. Structures can collapse, hazards cut strings, and each ball kind behaves differently. Cannot be removed: soft-body goo that attaches by strings, real gravity and swinging, a required count to reach the pipe, and one-click building.

## 2. Mechanics

### Camera and view
- **Side view, 2D**: a flat scrolling scene; the camera pans and zooms to show the whole level (memory); a pointer cursor, no avatar.

### Movement
- **None for a character (no avatar)**. Free goo walks along the ground and over structures by itself (memory); the player drags balls.

### Combat
- None. Hazards: spikes, saws, fire, rotating blades, windmills (verified: spikes and windmills are obstacles).

### Resources and crafting
- **Goo balls (ball physics)**: the only resource; a level starts with a fixed number; a minimum count must reach the pipe (verified: required number); extra balls count toward the best score.
- **Strings (new mechanic)**: each placed ball links to 2 or more neighbours with springs; maximum link counts differ per kind (memory).
- **Kinds (new mechanic)** (some verified by name in walkthroughs, behaviours from memory): common (normal building, links to 2 nearby, cannot be moved once attached), ivy (can be picked and moved again and again, verified), balloon (floats up and lifts), bomb (explodes after a fuse, not to be touched at a certain point, verified), beauty (a decorative kind, verified named), albino (never-fail kind that can be reused), sticky/pokey (attaches along the ground), fire/matchstick (burns), water (extinguishes fire), bone, pixel (late chapter), and a facial-cream kind (verified: pixel in chapter 4, cream in chapter 2).
- **Time bug and help signs (training hints)**: a floating signboard gives hints (verified: an unseen sign painter); a time-bug item undoes moves (memory).

### World rules
- **Physics (physics objects)**: a rigid-and-spring physics world (verified: it uses a standard open-source physics engine); gravity, wind, moving platforms, gears, tracks.
- **Counts (new mechanic)**: required goo to pipe; OCD flag per level for stricter goals: more balls, a time limit, or fewer moves (verified).

### Saving and UI
- **Save (new mechanic)**: progress per level, best scores, OCD flags (memory).
- **UI (new mechanic)**: a counter of balls collected and required; a retry button; a hint panel; OCD criteria shown in the menu.

## 3. Themes and features

- Tone: dreamy dark whimsy, hand-drawn stage looks, sign-board jokes.
- Places: green hills, a spidery factory-like country, a power plant, a data highway with a spam bot, a final epilogue (verified from plot outline: season changes, a power plant, an information superhighway).
- Modes: a main story, the sandbox tower with leaderboards (verified: the top 50 towers and the top 10 players per level).

## 4. Level layout and count

- **Layout style**: a single screen or short scroll per level with one start cluster of balls, one exit pipe, a gap or hill to cross, and one new twist (a kind, a hazard or a mechanism).
- **Counts**: 48 levels including the tower sandbox (verified); four chapters plus an epilogue per one source, five per another (verified: the source contradicts itself).
- **Progression and gates**: levels in order inside a chapter; chapters unlock after the previous; the OCD flag unlocks extras (memory).
- **Run length**: about 6-8 hours to clear; 5-10 minutes per level (memory).
- **Pacing**: each chapter introduces one or two new kinds; the last level of a chapter is a set piece.

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Chapter 1, first level: grassy rolling hills (no kit place word fits), a short climb to a pipe overhead | one screen, a little scroll up (memory) | about 2-3 minutes (memory) | drag common goo onto a small start tower, build up to the pipe, the quota counter |
| 2 | Chapter 1, the other levels (about 11; memory): hills, pits and a windmill country | 1-3 screens each (memory) | 5-10 minutes each (memory) | bridges and towers, ivy and balloon kinds, spikes, wind, the time bugs, a set-piece last level |
| 3 | Chapter 2 (about 11 levels; memory): a land that changes season, snow and icy slopes late on (memory) | 1-4 screens (memory) | 5-10 minutes each (memory) | sticky and skittering kinds, the beauty kind, bomb-like set pieces, heavier loads |
| 4 | Chapter 3 (about 13 levels; memory): a factory and power-plant facility | 1-4 screens (memory) | 5-12 minutes each (memory) | fire and matchstick goo, gears, conveyors, crushers, bomb goo, moving machinery |
| 5 | Chapter 4 (about 9 levels; memory): a digital network world | 1-3 screens (memory) | 5-10 minutes each (memory) | the pixel kind, odd gravity and data-themed hazards |
| 6 | Epilogue (about 3 levels; memory) | 1-2 screens (memory) | 5-10 minutes each (memory) | the last set piece and the ending |
| 7 | Tower sandbox (open after the first levels; memory): an open plain | one tall scrolling column | open-ended | every spare ball from the levels builds one tall tower, height measured |

**Unit 1 for our build**: the first level of the first chapter, grassy rolling hills one screen wide with a short climb to the pipe, common goo only, about 2-3 minutes.

## 5. Everything with AI

There are no enemies. Goo balls have simple AI; hazards are mechanisms. Replacement: our own "goo" is a new kind of blob; any model reuse must be from WHAT_WE_HAVE.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| G1 | Common goo (free) | Wanders on the ground in a loose group; when grabbed and dropped within a link range (about 1.5 body widths, memory) it joins up to 2-3 nearby nodes. | `slime` (small, new recolour: a jelly bead) |
| G2 | Ivy goo | Can be pulled off and re-placed unlimited times. | `spore_puff` |
| G3 | Balloon goo | Pulls up with a floating force; can be popped. | `jellyfish` |
| G4 | Bomb goo | A fuse on contact, blasts nearby nodes and breaks strings. | `hover_mine` |
| G5 | Fire and water goo | Fire burns strings and goo; water puts it out. | `fire_sprite` and `slime` (blue) |
| G6 | Sticky/pokey goo | Moves along surfaces and clings. | `snail` (new model: spiral shell blob) |
| G7 | Albino and special goo | Unbreakable or one-use kinds. | `crystal` (pickup-like) |
| G8 | Fleeing/skittering goo | Runs away from the cursor (memory). | `rat` |
| G9 | Beauty and pixel goo | Decorative or story-linked, used in set pieces. | new model: jewel bead |
| H1 | Spike, saw, blade hazards | Spin or stand; cut strings or pop goo. | `spike_ball_swing`, `spike_trap` |
| H2 | Windmill, gears, platforms | Rotate at a fixed speed, move bodies. | `windmill` |
| H3 | Exit pipe | Suction within a radius; counts goo. | new prop: a drain funnel |
| H4 | Sign painter | Text only. | text only |

## 6. Goals and achievements

- **Goal**: bring the quota of goo to the pipe in each level, then the next.
- **Win**: a level is won when the pipe has taken in at least its quota of goo.
- **Lose**: too few balls left to meet the quota; you retry the level. No game over.

**Unit 1 must-complete** (each one a check can tell is done):
- drop at least one free goo ball onto the start tower so it links with strings;
- the structure's top reaches within the pipe's suction radius;
- at least the quota of goo balls is sucked into the pipe;
- the level-end panel shows the collected count against the quota.
- **Achievement kinds**: 1. finish level 1; 2. finish a chapter; 3. use every goo kind; 4. build a tower of a given height; 5. use fewer than a set number of moves; 6. finish in a time; 7. keep every ball; 8. earn an OCD flag; 9. earn all OCD flags in a chapter; 10. build the tallest tower in the sandbox; 11. blow up a structure on purpose; 12. save a collapsing bridge; 13. cross a gap with only one ball type; 14. use a balloon to lift a load; 15. beat the final level; 16. find a hidden item; 17. finish the first level with spare goo over the quota; 18. build one tower that touches the pipe in a level.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the corporation and its sandbox name | Our own title; "the tower sandbox" |
| Every goo kind name and look | The kinds in section 5, our own names |
| The chapter names, level names and level layouts | Our own levels as style, rules and counts |
| The sign-painter character, the spam-bot and story | Our own story and signs |
| Music and sounds | `sounds.json` |
| Hand-drawn dark look | Our PS1 palette |

Not-allowed list for a building agent: no copy of a level layout, puzzle chain, goo list with the exact behaviours as a set, signs, story, music or art; keep the mechanic: attachable soft-body balls, a quota to a pipe, counters.

## 8. Match against what we already have

Base it would run on: **walking sim** screen only (side view via `cam.offset`), but it has no physics. WHAT_WE_HAVE: no rigid bodies, no rolling, no throwing, no springs; turn-based or cursor-only play none outside the sandbox screens; the only cursor play is the crafting screens. (30 Nov 2026: stale. The walking sim now has the side view base, cursor_world_picking and rigid_body_and_ball_physics with balls, ropes and rods; rows rescored below.)

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 2D side view | side view base (`"side"`, bounds) | 60 | Side camera with no avatar; zoom to fit new |
| M2 Mouse pick-up and drop | cursor_world_picking; physics G pick up | 40 | Pointer drag of a body new |
| M3 Spring/rope physics | ball physics `joints` (ropes, rods, `breaks`) | 50 | Springy stretch and sag new |
| M4 Gravity, collisions of balls | rigid_body_and_ball_physics (balls, bounce, friction, sub-steps) | 60 | On the side plane; many balls cost to check |
| M5 Attach by strings | `joints` made by hand in the record | 35 | Auto-link to the nearest 2-3 on drop new |
| M6 Quota to pipe | physics `goals` zones (event `scored`) | 55 | Count to a quota, suction pull new |
| M7 Goo kinds (10+) | creatures.json traits | 5 | Data per kind with physics |
| M8 Hazards (spikes, fire) | `harms` blocks | 20 | Cut/pop on contact |
| M9 Explosions | guns base `explosives` (walking sim) | 50 | Fuse kind; blast breaks joints new |
| M10 Moving platforms, windmills | level pieces' moving platforms | 35 | Turning wheels and gears new |
| M11 Move and time counters | HUD widgets (`counter`, `timer`) | 70 | Vars raised by drops |
| M12 Level chain, 48 levels | `next` | 45 | Records per level |
| M13 Tower sandbox, leaderboard | none | 5 | Height measure and local best |
| M14 Hints | text label | 40 | Sign text |
| M15 Save per level | `levels.json` | 55 | Per-level data |
| M16 Achievements, OCD flags | `achievements.cpp` | 65 | Data |
| M17 Pause and options | `pause_menu` | 85 | Data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| G1-G3, G5-G9 goo kinds | creatures wander (1.5 m) | 15 | Walk on structures needs physics |
| G4 Bomb goo | boomer blast | 40 | Fuse and area |
| H1 Hazards | `spike_trap` prop | 20 | Cutting |
| H2 Windmill | `windmill` model | 30 | Rotation, physics |
| H3 Pipe | physics `goals` zone, `goal_arch` | 50 | Suction pull and counter |
| H4 Sign text | HUD text | 60 | Pointer-over text |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Level quota and exit | physics `goals` zone, HUD results panel | 55 | Quota rule |
| F2 Chapters of ~10 | `next` | 40 | Data |
| F3 Whimsical look | PS1 | 40 | Palette |
| F4 Sandbox tower | none | 5 | Height meter |
| F5 Music, sounds | sound ids | 50 | New tracks |
| F6 Unit 1: one-screen hill level, common goo to a pipe | side view, ball physics, goals zone | 45 | Needs M3 and M5 first |

Counts: mechanics 17, AI 6, features 6 = 29 rows. At 80 or more: 1 of 29 (3%).

## 9. To build (everything under 80)

### Code
1. A 2D soft-body physics world: nodes, springs, gravity, collisions with fixed terrain, built on the ball physics base's bodies and joints (lifts M3 50, M4 60, M5 35, M7, M10, G1-G9, F1, F6 45).
2. Cursor pick-and-drop with attach rules and link limits (M2, M5).
3. Quota and pipe suction with counters, retry, move and time counts (M6, M11, H3).
4. Kind table in data: balloon, bomb, fire, water, sticky, reusable (M7, G2-G7).
5. Hazards and moving mechanisms (M8, M10, H1, H2).
6. Tower sandbox with height measure (M13, F4).
7. Level set loader for 48 levels (M12, F2).

### Model / art
- A goo bead model in several tints, a funnel pipe prop, hazard props (spike wheel, saw), a snail model.
- picture wanted: a flat side-view level frame with a gap, for scale.

## 10. Not verified

- Looked up: Wikipedia (release, 48 levels, OCD, tower sandbox, physics engine), search summaries (kind names, chapter title list).
- From memory: every ball kind's exact behaviour, link counts, hazard list, run length, quota per level, camera zoom, save details.
- The source disagrees on four versus five chapters; counted as four plus an epilogue.
- Our project: `WHAT_WE_HAVE.md` only.
- 30 Nov 2026 deepen pass: one web search (Wikipedia, GamesRadar and walkthrough-index summaries): four chapters plus an epilogue, 48 levels with the sandbox, no per-chapter count found. Added the unit table, unit 1 line and must-complete list, Win line, achievements 17-18, catalogue words on section 2 names, row F6. New (memory): levels per chapter (about 11, 11, 13, 9, 3), every unit's size and minutes, chapter place kinds, when the sandbox opens. Rescored against WHAT_WE_HAVE (side view, cursor picking, ball physics, HUD widgets now exist): M1 40 -> 60, M2 15 -> 40, M3 0 -> 50, M4 5 -> 60, M5 0 -> 35, M6 15 -> 55, M9 35 -> 50, M10 0 -> 35, M11 20 -> 70, H3 30 -> 50, F1 40 -> 55; share at 80+ stays 1 row (4% -> 3% with F6 added). Unit 1's place (grassy hills) has no kit word; the plan tool treats this game as a screen game, so no place is read.
