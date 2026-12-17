# Making a level

**COPYRIGHT STOP — ASK THE OWNER IMMEDIATELY.** If a copyright restriction blocks any part of a request, pause that part, report the exact issue and ask the owner how to proceed. Never independently rename, replace, redesign, reinterpret, retry through another worker or change the prompt to avoid the restriction. Keep the original brief intact. Wait for an explicit choice and any required source material. Apply only a permitted option. This overrides automatic fallback and minimal-change instructions for copyright cases, including in delegated and resumed work.

**Planning owns the complete 1:1 handoff.** For each model, including every roster entry, supply approved full-resolution views, dimensions, camera poses, precise contours, material and UV boundaries, occluded surfaces, scale, rig and attachment points, placement, collision and verification frames. Planning resolves missing information. Modelling reproduces the package exactly, checks the blockout first, then matches pixels without making new design decisions. Return incomplete packages to planning.


The one guide for building a game's level, map or puzzle. Written 30 Nov 2026 from the owner's decisions of that day.
Where another file disagrees with this one about levels, this one wins; fix the other file.

**The idea (owner, 30 Nov 2026):** the design worker briefs the level and characters. When Ore requests an image,
use the resulting build sheet to place pieces where the picture shows them. A script that draws boxes from
counts is not a level design and is never used alone.

A level is written in the Planning phase and built in the phases after it ([the phases](../../docs/PLAN_FAST_GAMES.md#the-five-phases)).
Start with [generation pre-production](../../docs/PLAN_FAST_GAMES.md#pre-production) for the world and genre choice,
comparable games, generation rules, and full-game schedule. Give every required area a build sheet and
an allocated part of the complete achievement route.
Use the [play-time targets](../../library/titles/PLAYTIME_TARGETS.md) and
[timing workflow](../../library/titles/PLAYTIME_WORKFLOW.md) before making the first build sheet or planning any later map.
Use the [achievement plans](../../library/titles/ACHIEVEMENT_PLANS.md) to allocate playable locations and required mechanics before drawing.
Then use the [actor rosters](../../library/titles/ACTOR_ROSTERS.md) to make sure the map has space for the entities those goals require.
Before drawing any playable area, look up its target in the
[area size guide](../../library/titles/GAME_AREA_SIZES.md) and put the footprint, course length, or playfield size in the brief.

## Map design brief

Include the [gap-width and catapult measurements](../../docs/PLAN_FAST_GAMES.md#gap-widths-and-catapult-landings) for every progression-sensitive crossing. Record the collision edges, available abilities, launch target and verified contact or miss in the map's build guide. Carry those measurements into the playable layout and its input tests.

For every map-based game, start the map-design agent’s brief with this prompt. Replace `insert prompt` with the original game and, when known, the specific map or level being studied. Use a separate brief for maps with different layout goals.

> Generate a set of rules to create a map in 'insert prompt' using the Ore engine map editor

This line belongs in the design agent’s brief. The Ore game prompt still identifies the playable record.

1. Start from the original map or level as the answer key and the passed matcher output describe it, and from the level's reference sheet. Record what the key settles and what the plan still has to decide.
2. Write the rules for this map from that comparison. Capture the objective structure, route choices, timing, sightlines, height, cover, and staging relevant to the game. For tactical shooters, also apply the [general tactical map rules](../../library/build_plans/TACTICAL_MAP_RULESET.md). Let the original mode determine which objective and setup rules apply.
3. Write a **Play-time target** section before laying out the map. Name the catalogue section, the time per pass, and the part of the 100% route it serves. For a competitive map include the match format, round timing and route timing. For a roguelike include the full run target and the portion allocated to this floor or stage. Divide the local target into traversal, objectives or encounters, optional routes and retry allowance. Carry these figures into the generation input and build guide.
   Include an **Achievement locations** list with the goal ID, its required mechanics, where its action happens, and where it is evaluated. Confirm access to prerequisite items, routes, or earlier stages before drawing.
4. After listing achievements, write the **Actor and object roster** for this section. Include enemies, allies, rivals, neutral mobs, NPCs and objects with their animations, mechanics and AI. Write **NA** when the title needs only player AI. Resolve each required achievement target to a roster slot, spawn or interaction site, and eligible section before laying out the map.
5. Before drawing or generating, write a **Shape and visual style** section. Describe the outline, orientation and proportions, the ordering of rooms and routes, the shape and elevation of sites, and the gaps or open areas players navigate around. Specify material, architectural and landmark choices. Include the text in the generation input and keep it in the finished guide.
6. Make an original Ore layout from those rules. In the comparison, mark what the reference does, where the new map differs, and how that difference affects play. Compare overheads side by side with the nearest layouts in the roster at the same scale. If rotation, reflection, scaling or a palette swap would make two plans read alike, revise the footprint or the routes that define it before handoff.
7. Use the map-design brief to produce the build sheet and coordinate guide. Before handoff, recheck the comparison against the built map, time each planned route at human pace, and label timing or balance claims that still need an Ore playtest.

For platform fighters, use the [Ore stage catalog](../../library/build_plans/PLATFORM_FIGHTER_STAGE_CATALOG.md#compare-before-generating) before producing the build sheet. Compare the playable side elevations at the same scale, including main-floor shape, ledges, platforms, and moving surfaces. Reserve the flat deck with matched lower shelves and one high middle shelf for its existing uses and explicitly requested variants, across all themes.

Plan more than one walkable floor elevation unless the brief explicitly specifies a flat map. Use stairs, ramps, raised platforms, terraces, or sunken areas where the height change serves traversal, pacing, or sightlines. Mark the floor heights and transitions on the build sheet and in the coordinate guide. Walk every required transition in Ore with the intended player controller.

Make a seeded Perlin height sheet for each unique spatial level. Pin the peaks, valleys, level thresholds,
playable flats and seam heights before sampling. Record amplitude and grade limits and use matching rendered
and collision heights. Vary the wall runs with turns, offsets, angled sections or changes in height while
keeping the required widths and enclosure.

Show every deliberate doorway cutout on the wall sheet with a front elevation and a depth section. Specify
the frame model and matching wall or infill profile, including both arch shoulders and the crown. A rectangular
cutout around an arched frame needs profile-cut infill or an integrated assembly. Walk it from both sides and
inspect head-on and oblique views in closed, moving and open states. The clear opening and its collision must
match the plan, and the wall around it must be visually closed.

Vary hallway widths within the plan. A straight hallway run, including its end joins, may be at most **40 m** long. Break a longer route with a real turn or a distinct room with different dimensions. List each run's length and nominal clear width in the coordinate guide, then verify gate seams and walking clearance on the finished map.

## Obstacle reference sheet

Plan the [obstacle and map sheets](../../library/titles/PRODUCTION_PLANNING_WORKFLOW.md#reference-sheets-per-category) before production. Give every distinct obstacle and variant a sheet. Give every occurrence a placement ID tied to its map, area, floor height, orientation and a numbered view pinned on the layout. Reuse close-up model views for identical obstacles. The Ore build sheet below records the assembly decisions.

For each map, link the obstacle references before modeling. Use the labelled views on the [shared game asset sheet](../../docs/PLAN_FAST_GAMES.md#inventory-assets-and-create-visual-references-before-modeling) wherever possible. Add map-specific views for placement and for angles that establish silhouette, footprint, height or orientation. Match the IDs in the overhead plan and coordinate guide.

Plan obstacle density before export. Mark several distinct cover positions in each objective or major contested space. Where a wide approach has no meaningful action between its ends, add offset cover, a place to regroup, or a landmark. Mix low cover, standing screens, and smaller obstacles. Review the full route overhead and at player eye height. Verify that players can still pass each obstacle, cross gates, use plant areas, and rotate.

1. Record each Ore obstacle's gameplay role, footprint and height in the build guide. Specify where it blocks movement or sight and where players can look or move around it. Link the reference sheet views used to set those requirements.
2. Use the reference sheet to find the closest existing model in `assets/index.json`. Match silhouette, width, depth, height and collision first. Use the asset's sidecar collision data and check the scaled and rotated placement in Ore. Prefer reuse of a model that preserves the intended gameplay.
3. Record the obstacle ID, chosen asset ID or path, position, yaw, scale, and any meaningful differences from the reference. If the closest model changes clearance or sightlines, tune the placement or use the best available stand-in and flag the difference. Geometry blocks can supply structural walls, floors, and prototype collision while the model gives the obstacle its visible form.
4. Include the sheet and asset matches with the build guide and preview. Recheck route clearance, collision and any objective sightline the obstacles are meant to block.

## The three files a level starts from

| # | File | Made by | Used for |
|---|---|---|---|
| 1 | **Study sheet** `library/refs/study/<key>_study.png` | picture queue, the game named in the prompt | Learning the FEEL of the original area. Study only. |
| 2 | **Feel notes** `library/refs/study/<key>_feel.md` | main session or an agent, from the study sheet (`FEEL_TEMPLATE.md`) | The measurable targets the level is judged against. |
| 3 | **Build sheet** `library/refs/level_<key>_ref.png` (+ `_top.png`, see below) | picture queue, the place described in our own words from the breakdown and the feel notes, no game named, "original designs only" | The thing we build. **Copied exactly.** |

Why two sheets and not one. Having a picture maker draw it does not make a copy ours: what counts is what is in the
picture, not who drew it. A sheet prompted with a game's name comes back with that game's hero, emblems and name on
it (the first one the owner made did). So the named sheet teaches the feel, and the sheet we copy exactly is the one
prompted without the name. That keeps the owner's rule simple for the builder: **the build sheet is the level; do not
redesign it.**

One check on every build sheet before it is used, and it is the only originality judgement the builder makes:
**does anything in it read as one existing game's character, emblem, name or landmark?** (Example found 30 Nov: red
white-spotted mushroom enemies.) If yes: fix the breakdown's description of that thing, regenerate the sheet, and
report it in the not-allowed list (SKILL.md rule 6). Never trace the study sheet.

## What a build sheet must contain

One wide sheet (the owner's two examples are the format; `tools/picture_queue.py` holds the prompt template):
1. **Hero view**: the start area as the player sees it (camera kind right for the game).
2. **Overview map**: the whole mapped area, main route drawn, START and GOAL marked, zones numbered, a legend.
3. **Zone thumbnails**: one per zone, labelled in plain words.
4. **Level-flow strip**: the zones in play order (when there are more than four).

And a second picture, because an angled painting cannot be measured:
5. **Top-down plan** `level_<key>_top.png`: straight down, the same zones and numbers, a square grid and a scale bar
   (one square = 2 m, the kit piece size), heights written on each area, every building, crate cluster, pickup,
   hazard, enemy spot, vendor, checkpoint and gate drawn as a symbol with a key.

Characters come the same way, one sheet per game: **character sheet** `chars_<key>_ref.png` (hero, each enemy kind,
the boss: front, side and back, flat colours). Models are made from it in the Modelling, HUD, Coding, Animation phase
(level-art.md, judged at 80); a slot that an existing model already fits reuses it.

## Steps (each has one owner and one "done")

| Step | Who | Done when |
|---|---|---|
| 0. Play time, achievements and roster set | main session | The title has a completion budget and the achievement targets resolve to reachable actors or objects with animation, AI and mechanic requirements before the layout is generated |
| 1. Sheets exist | picture queue (`library/pregen/PICTURE_QUEUE.md`); it must always be running | study, build and top-down sheets are DONE in the list |
| 2. Feel notes | main session | every heading of the template is filled with numbers, plus the not-carried-over list |
| 3. Look-alike check of the build sheet | main session | passed, or regenerated |
| 4. Trace | agent: `library/layouts/traced/<key>.json` from the top-down plan (`python tools/level_layout.py`) | zones are polygons with heights and edge kinds (`wall`, `drop`, `water`); every drawn thing is a prop at its drawn place; `level_layout.py check` ok; the redrawn plan laid over the sheet matches |
| 5. Level record | `tools/layout_to_level.py` -> `library/layouts/levels/<key>.json` | the planned models (reused or newly made); record names its `layout`, `layout_picture`, `refs` and `games`; `--check` passes |
| 6. Game record | agent: record in `library/prompts.json` with `level_file` | camera, every mechanic from the breakdown, the planned model in every slot (linked in Stitching) |
| 7. Loads and plays | agent, in a sim | player stands at START, reaches GOAL; the auto-player shows goal and plan and finishes without unplanned falls or stuck spots |
| 8. Judged | main session at 80 (the owner when he delegates directly) | engine pictures of each zone beside the build sheet; feel notes met; pass or a list of what to change |
| 9. Owner edits | owner, F2 > Level | the editor shows the sheets and the best-scoring assets for the level |

## Judging against the original: the difference report

Owner, 30 Nov 2026: The judge (the main session) compares what we built with the original game and drives the
difference down as far as it can go without copying what belongs to that game. Every scored unit gets a difference
report, `engine/judging/trials/<key>_<n>/DIFFERENCE.md`, written by the judge, never by the builder.

**Side A: match the original as closely as possible. A difference here is a defect.**

| What | Compared how |
|---|---|
| Every mechanic the unit has, and how each behaves | the breakdown's mechanic list against what the auto-player and a person can do; one line per mechanic: same / differs (how) / missing |
| Controls and feel | move and turn speed, jump height and air time, fall speed, camera distance and height, aim help, how fast weapons fire and reload, how many hits things take: as numbers, ours beside the original's |
| Pacing | minutes to cross the unit, minutes between fights, between pickups, between checkpoints, where the vendor and the boss fall |
| Size and shape of space | the feel notes: open or enclosed, path width against clearing size, sight lines, height changes, cover per zone |
| Structure | the order of beats (arrive, first fight, new tool, gate, set-piece, boss, exit), what each unit adds, what unlocks what |
| Difficulty | enemy counts per fight, damage in and out, how often a first-time player dies |
| Rewards and economy | how much currency a unit gives, what things cost, how fast upgrades come |
| What the screen tells you | which HUD elements exist and where the genre expects them, menus and their flow |
| Enemy roles | each enemy's job in a fight (rusher, shooter, turret, swarm, shielded, boss phases), not its look |

**Side B: must be ours. Being the same here is the defect.**

Names and titles. Characters and their likeness. Emblems and logos. The exact map of a level (where each room and
landmark sits). Signature designs: a creature, weapon, vehicle or building a player would name the game from.
Story, dialogue and text. Music and sounds. Textures and art taken or traced from the game. The test for a piece is
unchanged (SKILL.md rule 6): "would a player name the one game this came from, from this piece alone?" If yes, it is
redesigned: its role is kept (side A), its look and name are ours.

**How the report is made**

1. Sources for the original, in order of trust: measured or cited facts in the breakdown; the feel notes; the study
   sheet; the judge's own knowledge, marked "from memory". The judge cannot play the original: a number that is not
   sourced is written as a guess, and the owner's word overrides it.
2. One table per group on side A: original, ours, gap, and what closes the gap (a data change, a mechanic, a model).
   Gaps are ranked by how much a player would notice in the first five minutes.
3. A side B check: every character, name, emblem, landmark and level map compared with the study sheet; anything too
   close is listed with its replacement and where it lives, and goes in the not-allowed list for the owner.
4. A closeness number, 0 to 100, for side A only. It is reported beside the 80 score, not folded into it: the 80
   score is "matches our own sheet"; closeness is "plays like the original". A unit passes at 80; its gap list
   becomes the next jobs, biggest first, until closeness stops rising or the remaining gaps are all side B.
5. The judge never asks for a side B item to be made the same, and never lowers closeness for a side B difference.

## Rules for the trace and the build

- **Exactly means:** same zones in the same order and arrangement, same open-or-walled kind, same routes and
  connections, each drawn thing present at its drawn place (within 1 m), same counts, heights within 0.5 m. More
  things than the sheet shows are not added "to fill space".
- **Match the reference's exit behavior.** Use the appropriate interaction for the original level design, such as walking into a ship, following a road, crossing a finish line, using a switch, or completing an objective. On a walk-through exit, put an invisible exit volume at the opening. Place an original gate, door, flag, or other visible prop only when it serves the intended exit behavior and is drawn on the build sheet. Apply the same rule in briefs and generated levels. For a layout goal completed by the game rules, set `"completion": "game_rule"` on its goal point so the converter leaves the finish to the switch, race, boss, or other configured rule.
- **A fix goes into the data, and into the converter when the converter was wrong**, so the next level comes out
  right. Never a level built only in code.
- **Hand edits are kept.** A level record changed by hand (the owner in the editor, or an agent's fixes) is not
  overwritten by rerunning the converter: regenerate to a new file and merge, or mark the record `"hand": true`.
- **No model for a drawn thing:** the Planning phase lists it for the Modelling phase and adds it to the wanted list
  with the games that need it. Follow the [pink X rule](../../docs/PLAN_FAST_GAMES.md#plan-asset-matches-and-the-pink-x) for
  scores below 80. Schedule new models and mechanics in the full-game plan according to their gameplay dependencies.
- **Open-air levels:** edges are drops; set the record's fall height below the lowest ground and a checkpoint per
  zone; the auto-player needs `"traverse"` on.
- **Corridors** from the kit are sunk 0.2 m. **Ramps** rise towards the model's -z.
- **Player keys** in any level: [engine/judging/KEYS.md](../../engine/judging/KEYS.md) (Q W E R T, A S D F G,
  Z X C V B, 1-5, left Shift/Alt/Ctrl, plus the kept Space, Tab, Esc and mouse). The auto-player calls actions directly.
- **A mechanic marked "done" in `library/mechanics.json` may exist in one kind of world only.** Read its `where`
  and `notes` before relying on it; list it as missing if it does not work in this level's world.
- **Time it.** Note start and end of steps 4-7 in the level's row of `library/layouts/STATUS.md`. First level made
  this way, 30 Nov 2026: 38 minutes for steps 6-7 with the layout given.

## World structures and their build sheets

Use the [world structure rules](../../docs/PLAN_FAST_GAMES.md#choose-the-world-and-write-its-rules) for scope and
the [wave function collapse rules](../../docs/PLAN_FAST_GAMES.md#make-the-pieces-fit-with-wave-function-collapse)
for assembly. Include every section required by the game's complete achievement route.

| Kind | Scope | Sheets it needs | Built how |
|---|---|---|---|
| **Fixed level** (a stage, an arena, a tactical map) | every required stage or arena | study, build sheet, top-down plan, characters | assembled to match the original Ore build sheets |
| **Procedural levels** (a generated dungeon or sequence of floors) | the full run and its floor and room types | run rules and room rules with entrance, exit, and objective sockets | assemble compatible rooms and validate progression through every required floor |
| **Finite open world** (an open-world RPG, a city) | a set-piece such as a fort or town inside a bounded world | the same four sheets for the set-piece, plus a scaled world map and rules per region | fit the set-piece to the terrain and join its gates and roads to the region's connector rules |
| **Infinite world** (a block sandbox, an endless walk) | a spawn rule, not a place | a **world rules sheet**: each biome's look, terrain shapes, the kinds of structure and how often they appear | the generator is the level. The spawn rule says what must be near the start (flat ground, trees, a village and a cave within set distances). Feel notes are distributions: hill heights, tree density, metres to the first cave or village |
| **Single playfield** (a falling-block board) | the grid or play area | dimensions, boundaries and gameplay rules | define the board directly |

- **A new game always gets a random seed** (owner, 30 Nov 2026). The spawn rule, not a fixed seed, is what makes the first minutes good: the game searches the new world for a spot that meets the rule. Checks that need the same world every time pass their own seed.
- Not verified, 30 Nov 2026: whether the walking-sim world can hold a hand-placed set-piece inside generated ground with a clean seam. Check before promising a large-map start.
- Decided, owner, 30 Nov 2026: a large map DOES follow a world map sheet (regions, roads, town and landmark positions); the set-piece start is placed on it and each landmark gets its own build sheet later.
- The creature `mushroom_walker` is described everywhere as a slate-blue capped walker with pale gills and no spots (owner, 30 Nov 2026: reword and retint); never a red cap with white spots.

## Owner's answers, 30 Nov 2026

- **A look-alike in a build sheet:** regenerate with the description reworded, then tell the owner what was changed. The level is not held up.
- **Exactness:** tight. Every drawn thing at its drawn place within 1 m, same counts, heights within 0.5 m, nothing added to fill space.
- **When Ore image generation is unavailable:** leave the requested picture pending and continue work with existing approved sheets.
- **Size of the first area:** as large as the original's first area, not a cut-down sample. The feel notes give the size in metres and minutes; the build sheet is asked for that size.
