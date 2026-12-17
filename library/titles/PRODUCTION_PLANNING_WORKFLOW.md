# Plan the complete game before production

**COPYRIGHT STOP — ASK THE OWNER IMMEDIATELY.** If a copyright restriction blocks any part of a request, pause that part, report the exact issue and ask the owner how to proceed. Never independently rename, replace, redesign, reinterpret, retry through another worker or change the prompt to avoid the restriction. Keep the original brief intact. Wait for an explicit choice and any required source material. Apply only a permitted option. This overrides automatic fallback and minimal-change instructions for copyright cases, including in delegated and resumed work.

**Planning owns the complete 1:1 handoff.** For each model, including every roster entry, supply approved full-resolution views, dimensions, camera poses, precise contours, material and UV boundaries, occluded surfaces, scale, rig and attachment points, placement, collision and verification frames. Planning resolves missing information. Modelling reproduces the package exactly, checks the blockout first, then matches pixels without making new design decisions. Return incomplete packages to planning.


The production brief resolves the creative and technical decisions that coding, modeling, animation, audio and level assembly depend on. Keep one ordered record for the entire game and use stable IDs throughout. A chapter title, feature list, duration or visual mood is an outline. The production handoff requires actual player actions, state changes, solved routes, shot sequences and asset specifications. This is the **Planning** phase of the [five phases](../../docs/PLAN_FAST_GAMES.md#the-five-phases). Its fact base is the passed matcher output (`library/matching/out/<title>.json`) and its answer key (`library/matching/keys/<title>.json`). Where the key names only part of a set, such as 20 of 500 items, generate the rest from the same pattern and label them as generated. The [fun monitor](../../docs/PLAN_FAST_GAMES.md#the-fun-monitor) scores the plan against the [guide book](GUIDE_BOOK.md) checklists, and the plan writer follows each applicable rule's Planning line (chapters B, C, D, N, J, I). Where the book and the original disagree, accuracy to the original wins.

## 1. Start from the answer key

Read the passed matcher output and its answer key. Index each distinct map and room in order, with the full playable roster, pickups, obstacles, HUD, menus and mechanics the key lists. Separate a scene transition from a map change. Mark anything the key does not settle as unknown, then decide it in the plan and label the decision.

Plan only the main mode unless the prompt asks for more, and fit the section budgets to the Pre plan's [run length](../../docs/PLAN_FAST_GAMES.md#pre-plan-run-length).

## 2. Lock whole-game scope and make a row for every room

Start with the [timing workflow](PLAYTIME_WORKFLOW.md), [achievement workflow](ACHIEVEMENT_WORKFLOW.md) and [actor roster](ACTOR_ROSTER_WORKFLOW.md). Fix the complete ordered route per mode, first-clear and all-achievement time budgets, control scheme, save points, endings, and any optional paths. Enumerate every room or other playable unit, even within a single map file. Assign a stable `level_id` and links to its entrance, exits and full walkthrough. For a catalogued title, `python tools/game_plan.py requirements <slug>` lists its audited mechanic needs (`library/title_mechanic_requirements.json`); `library/titles/MECHANICS_LEFT.md` (`python tools/mechanics_left.py`) lists the mechanics still not built.

### Map planning order

Complete these steps in order during Phase 2. Use diagrams and written records to plan the game. Wait for approval of the complete plan before creating playable maps, including temporary blockouts, test rooms, generated layouts, collision geometry and scripted placements.

1. **Draw the overall map.** Show the starting point, every area, connections between areas, one-way passages, gates, shortcuts, checkpoints, return paths and endings. Distinguish required routes from optional branches. Give each area and connection a stable ID.
2. **Place everything the player can collect.** List each item, ability, key, upgrade, collectible and reward. Record its source, area, room ID, location, acquisition conditions, earliest possible visit, persistence or consumption, and what it unlocks. Include shops, drops, quest rewards and optional pickups. For variable placements, specify the eligible locations and rules that guarantee required access. Mark rooms with no pickups explicitly.
3. **Draw each area map.** Expand the overall map into connected rooms. Match each entrance to its destination and mark the pickups, gates, shortcuts, checkpoints and revisits from the collection plan. Reconcile every boundary with the neighboring area.
4. **Plan each room from its area map.** Link the room's `level_id` to its area, connections and collection entries. Record the entry view, available actions, intended decision, changes to inventory and world state, visible feedback and recovery after a mistake. Complete the room checklist below for every room before production starts.

For procedural games, apply the same order to the world structure, placement rules, area connections and room or chunk templates. Explain how each permitted arrangement preserves required routes before implementing the generator.

### Clickable grid review

For a continuous world, establish one seamless world-space plan before taking cell views. Use one terrain registration, one origin, one scale and one set of paths. Treat grid lines as a removable review overlay. Zoom and pan across boundaries without changing images. A cell must show the part of the master plan within its bounds, including every route through it. Never assemble a continuous level from independently composed cell illustrations. Keep isolated camera studies separate from the world map.

Trace each route between its endpoints in both directions. Derive the cell list from the actual intersections, including exact grid-corner transitions. Verify matching coordinates, tangents, surface detail and collision on both sides of every seam. Compare overlapping native views at the same scale. A single centre frame cannot establish cell coverage.

In Phase 2 publish a complete selectable grid for each map or level, including interiors and procedural layouts. Assign each cell a stable ID, coordinates, world bounds, scale, camera pose, neighbours and shared edge records. Save the original plan at full resolution. Record the seed and revision for generated layouts. Preserve earlier revisions for video and review.

Use `python tools/ore_map_review.py path/to/manifest.json` and open the local report from Ore Studio with **Ctrl+Shift+G**. Link the report directly in the owner review. During Planning mark each absent game view pending. On each blockout, painted and stitched pass, select every cell and verify that the correct planning and native Ore frames open side by side at matching scale and pose. Retain the original images, synchronized magnification and full-size links. Include a separate playable camera view when different. Identify mockups, maquettes, fixtures and overlays explicitly. Never fill a missing capture with the reference or another cell.

Verify every shared edge in both directions, including height, collision and route continuity. Record missing frames, unmatched pixels and disagreements. Keep visual sign-off pending for incomplete coverage. The map diagram, a minimap and a successful traversal each provide separate evidence.

### One-to-one modelling handoff

The approved planning images define the modelling target. Preserve the original pixels, version, image dimensions, camera projection and pose, world bounds, scale, anchors and overlay layers. Supply enough views to resolve depth. Mark inferred surfaces and missing views. For a level, divide the entire reference into indexed cells with shared world and image boundaries. Include the perimeter, empty cells and both sides of every seam.

1. Reproduce the exact blockout first. Capture the actual geometry in Ore from the planned camera and a second angle. Verify footprints, heights, contacts, openings, walkable widths, routes and seam alignment. Resolve shape differences before locking geometry.
2. Match surface pixels 1:1 on the locked model. Capture at the original dimensions with the same framing. Measure exact RGB agreement, mean absolute channel error and maximum channel error by cell. Preserve both full frames, difference views, source mappings and a separate account of labels, HUD, lighting and other overlays. Report any exclusions. Never substitute the planning frame for the render.
3. Iterate on each discrepancy and retain the closest verified version. Only an all-pixel match is pixel-exact. Keep remaining differences open. Check gameplay scale and a second angle for depth and collision. For procedural levels, verify the complete reference layout before deriving growth rules, then retest its seed and neighboring sizes.

### Room checklist

For each level, include the following before producing it.

- State at entry for every player, including tools, control, prior knowledge, inventory and checkpoints. State required at each exit, where it goes, and which state persists.
- An overhead layout or editable layout brief with a distinct room silhouette. Identify routes, floor heights, sightlines, safe practice space, checkpoints, landmarks and how each obstacle changes movement or access. Give every placed asset an ID, site, orientation and collision role.
- A time budget covering travel, teaching, solving, story gates and likely retries, plus incremental revisit time. Count dialogue over movement once.
- An ordered timeline with a record each time a mechanic is **demonstrated**, **practiced**, **required**, **combined**, or used **optionally**. Each record names its trigger, player or actor, target, resulting state and feedback. It references the exact puzzle step, scene, UI cue, asset or achievement that uses it. Keep a global first-use index generated from these rows and check the introduction order independently in each mode.
- A scene checklist that accounts for opening, handoff, input interruption, transitions, endings, and dialogue while playing. Use an explicit empty scene list for a level with no planned scene.
- A measurable completion condition, failure/recovery test, and Ore check for each required level objective. Identify alternate solutions as accepted, compensated for, or impossible in the recorded state model.

## 3. Generate and verify puzzle candidates

Work backward from a player insight and a verifiable end state. Generate multiple proposed solutions from the available mechanics, Ore route metrics, levels' learning position and asset constraints. Use a fixed seed for any randomized generation. Store the selected candidate with its seed or derivation and the reason it won.

For each puzzle store a finite state model with the initial state, goal, controllable roles, interactable asset or zone IDs, legal actions, action prerequisites and effects. Save the intended solution as ordered actions, each tied to an entry in the level's mechanic timeline. A solution row says who acts, what they target, what feedback they see and which state changes. In co-op (the partner is always an AI seat), include both role paths, role visibility, the reason both players are needed, synchronization window, and recovery after one acts early or loses the shared object. Record representative wrong moves as failure states and show how reset or recovery reopens a valid solution.

Evaluate each candidate against the section's learning goal, dependency order, player comprehension and estimated effort. For finite puzzles, search the legal state transitions when practical to expose shortcuts and deadlocks. For continuous puzzles, replay the abstract solution in the checker, then verify actual reach, momentum, timings, sightlines and reverse traversal at player speed in Ore. A passing abstract replay proves only the recorded action sequence in its state model. Keep hallway lengths, elevations, trap checks and timings grounded in the actual controller and layout.

Compare the order and dependency of player decisions, available information, movement constraints and role handoffs against the brief. For an original puzzle, design a distinct chain of decisions and explain any repetition used for practice. For a requested recreation, preserve the documented chamber order, puzzle dependencies and solution sequence. Check that the Ore player learns each mechanic at the same point and can use it to reach the corresponding exit. If a prerequisite, timing or recovery check fails, revise the implementation and replay that sequence.

## 4. Lay out every cutscene and dialogue cue

For each scene give a stable ID, level and trigger beat, preconditions, camera blocking, actor and prop positions, input state, skip behavior and precise moment and state at return to play. Lay out the complete sequence as timed shots, including a held gameplay camera where dialogue plays over action. For every shot record its start and end, camera position or follow target, framing, actor and prop action, and cues for lights, effects and sound. Include the camera transition into gameplay. Define how a co-op scene starts and skips for the player and the AI partner, and what happens if one arrives early.

At planning review, give each cue its speaker, purpose, start offset and target duration. Include dialogue while moving, interruptions and replay behavior. After approval the sound agent supplies the original line, matching caption, audio path and measured duration. Review audibility, pronunciation and caption timing before final assembly. Listen to each exchange with the shots playing. Check the pauses within each line and measure the silence from the previous speaker's last word to the reply's first word, including any silence already in the clips. The reply must allow its scripted reaction gap and wait for its scene cue. For a deliberate interruption, mark the word or action where the second voice enters. If the recorded delivery misses the beat, revise the line, delivery or shot timing and replay the exchange. Reconcile the shot track, dialogue track and room time budget.

Give each character a distinct, stable Voice Tool identity and each cue its own performance direction. Give a request, idle reminder and action acknowledgment separate IDs and recordings. Specify the actual gameplay completion event or state and the reaction gap after the preceding recording. A timer or cue end belongs to the speech sequence and cannot satisfy the completion condition. Plan immediate completion, continued idling, partial completion, and completion during a reminder. Carry these cases into the [dialogue route and audio acceptance checks](../../docs/PLAN_FAST_GAMES.md#write-and-produce-cutscene-dialogue-in-the-build-brief). The production builders supply measured playback windows from installed WAVs.

## 5. Specify the visual target before modeling

Every asset brief identifies its gameplay role and all rooms and states in which it appears. Attach its full-resolution reference sheet, a labelled PS1-style image generated with [Picture Maker](../../AGENTS.md#local-picture-maker-image-generation-for-all-2d-art) from the answer key and the plan, with a caption for each observable attribute: silhouette and proportion, dominant color and finish, materials, mechanical construction and moving parts, held or equipped view, interaction feedback, and relative scale. For each attribute explicitly say which visual traits the Ore asset should preserve and which parts are independently designed. Include a measurable footprint, scale, pivot, collision, material slots and animation states, along with an editable-source path and a runtime export path. A room brief does the same for spatial silhouette, depth, architecture, elevation and functional landmarks.

Treat the reference sheet as the visual benchmark. Put it beside a capture of the new Ore asset at a comparable view angle and scale. Capture the Ore asset under neutral light to inspect its geometry and again in the actual room to check gameplay readability. Choose explicit rejection criteria from the source attributes. Review palette alignment, material separation, silhouette readability, state indication and transitions.

Give each sheet front, side, rear and three-quarter views as well as the relevant gameplay states. Use the views to inspect material boundaries, fit and moving parts. Check the dominant color against the sheet in neutral light, then confirm that the relative tones and signal colors still read under Ore’s gameplay lighting. Log missing views and retain matched Ore screenshots with each visual review.

- **Characters.** Review at comparable screen height with ability effects disabled, then capture the equipped and active states. Judge role readability, palette, equipment and motion against the approved Ore roster style. Keep an accepted roster sheet as the quality baseline when one exists.
- **Room layout.** Review an overhead route drawing and standing eye-height Ore captures at the entry, beside the main obstacle and on approach to the exit. Use equivalent viewpoints from the level's reference sheet. At entry, identify the first meaningful movement choice and the landmark that helps the player orient. At the obstacle, show how its shape and position change the route, sightline or puzzle. At the exit approach, show the destination and how the room leads the player there. Mark the floor heights, openings and route branches on the overhead. Compare rooms side by side and revise interchangeable views or routes at the geometry stage.
- **Room finish.** Verify distinct wall, floor and equipment materials, foreground-to-background depth and readable landmarks under gameplay lighting. Temporary solids fail finished-room review. Record the missed trait, revise the geometry, material or lighting responsible, and capture the same view again. Palette and lighting can pass this check while the layout still requires revision.

For example, a handheld spatial tool brief would show the pale protective housing, exposed dark mechanism, illuminated channel indicator, front aperture and the amount visible at the player's normal field of view. For a close recreation, check that the modeled housing wraps around the core as pictured, that the gaps remain visible, and that the aperture reads from the pickup and held angles. A solid box with a painted dot fails even if its overall size and palette match. Review the held pose, pickup view, both channel states and firing response. Once a representative asset passes, use its measured palette and rendering settings across the related family. This asset review belongs to the full-game plan.

### In-game text

Follow the [minimal in-game text rule](../../docs/PLAN_FAST_GAMES.md#minimal-in-game-text) for every game. List only owner-specified or explicitly approved text and values per state. An empty list means no text. Keep production labels, diagram legends and review captions outside the playable presentation. Check generated lettering and live text against the list before handoff.

### Show the illustrated plan to the owner

During Phase 2, show a visual walkthrough before handing work to modeling or HUD production. Use Picture Maker for the images. Present several distinct images for each complex area so the owner can judge how it looks and the workers can build it without guessing. A prompt list, a single overview or a text inventory leaves this step pending.

1. Start with the whole environment and the normal gameplay camera. Show routes, entrances, focal interactions and exits in order. For variable layouts, compare small and large cases and show how a repeated section connects to its neighbors.
2. Show the actors, props and structures in context and on separate multi-view sheets. Caption the scale, materials, moving parts and identity cues the modeler must preserve. Flag conflicting angles for correction.
3. Walk through complete menu and HUD images at the target resolution, including navigation, selection, representative values and important state changes. Identify which interaction leads to the next view. Follow the [screen approval sequence](../../docs/PLAN_FAST_GAMES.md#design-menu-and-hud-art-before-implementation) before producing individual elements.
4. Embed representative images in the review and link every full-resolution image in an indexed gallery. Record its plan entry, intended worker, generation source, workflow, job ID, revision and approval status. Label concepts and native captures separately. Keep missing or unreadable views pending and request review of corrected versions.

Record the owner's review before production. Pass the same reviewed images and captions to the relevant workers. A gallery-level decision does not approve individual interface images.

### Reference sheets per category

Plan a sheet for every asset in scope. Every view has a stable ID and names the asset, state and angle it shows.

| Category | What the sheets cover |
| --- | --- |
| Individual items | One item at a time: tools, pickups, collectibles, quest items, puzzle pieces, consumables and incidental objects. A location view and an isolated close view, an opposite-side or three-quarter view, an in-hand or equipped view where applicable, and each visibly different interaction state. Record the item ID, name, first appearance, every location, function and states. |
| Guns and equipment | One entry for every gun model. A clear profile, an opposite-side or three-quarter view, and the first-person view if the player holds it. Extra views for moving parts, materials and poses such as reload or aim. |
| Obstacles and props | Every distinct obstacle and structural variant: cover, containers, rails, doors, barriers, openings, ramps, stairs, moving objects and distinctive fixtures, with footprint, depth and height. Functional states when the geometry changes. Every placement gets a map ID, area, floor, position on the layout, orientation and asset ID. |
| Characters | Every playable character's full body, front, back and side or three-quarter views, gear details, and the poses needed for animation and first-person use. |
| Abilities | Every ability and passive under its character, with its icon, description and every visible model or effect: held and deployed devices, summons, projectiles, persistent volumes, impact and expiry. |
| HUD and menus | Each screen, overlay and state, including focus, empty, active, transition and outcome states, paired with the action that leads to the next screen. |
| Maps | Each map's overhead layout and a numbered route: spawns, routes, connectors, objective sites, landmarks, height changes and alternate routes, with eye-level views into and out of each connection. Link obstacle placements to these views. Mark measurements as planned, estimated or unknown. |

Keep each sheet in one category, with as many sheets per category as the detail needs. Organize character and ability sheets by character ID. Give each map its own group: layout first, then numbered area views and the placement inventory, cross-linked to the obstacle sheets. Keep an index that links every category and sheet.

### Character models and visual effects

The character modeller owns the body, hair, clothing, armor and gear physically worn or held in the pictured pose. Export and review the character with that equipment alone. Give effects such as particles, halos, trails, projected shields and energy ribbons to a separate effects modeller. The ability or prop handoff covers free-floating devices, companions and summons according to the asset inventory.

Draw the character sheet in a neutral or idle pose with the body, clothing and equipment attachments visible and no effects in front of them. Put effects on a separate sheet keyed by character and ability, with the origin or attachment point and the timing, and give that sheet to the effects modeller.

### Animation records per actor

Keep an animation record for every playable character, NPC, enemy and boss, indexed by actor ID. List each applicable idle, walk and run cycle, turn, attack tell, attack, recovery, ability, hit reaction, transformation, spawn or summon, defeat or death, and boss phase change. For each give its trigger, direction, loop or transition, and length. Link a shared animation to every actor that uses it and record variant or phase differences. Mark an animation **NA** only when the answer key says the actor does not have it. Include the records in the modeling and animation handoffs.

### Collision and physics per asset

For every asset, record how the player, other actors, movable props and relevant attacks or devices interact with it. Cover terrain, obstacles, foreground and background scenery, pickups, hazards, puzzle devices and actor bodies. Follow distinct states such as open and closed, held and dropped, intact and broken, or alive and defeated. Reuse one rule for placements with shared behavior and record exceptions by placement ID.

| Asset and placement IDs | State | Contact pair and result | Motion or state change | Status |
| --- | --- | --- | --- | --- |
| Link to the asset, map and placement | Name the condition | Both participants and whether they block, overlap, trigger, deal damage or pass through | Whether the object stays fixed, moves on a script, responds to forces, breaks or ragdolls | Planned, Unknown or NA |

For a portal puzzler, typical rules are whether a rail stops the player, whether a held prop clears a doorway, and whether a dropped prop falls, passes through a portal or activates a plate. For a Hollow Knight-style platformer, plan foreground plants, background architecture, ledge tops and undersides, breakable scenery and hazard overlaps separately.

## 6. Run readiness checks and prepare the two handoffs

**Map approval before dispatch.** Judge traces the planned route from the initial inventory to each ending and separately checks the collection route for all optional rewards. At every gate, show where the player obtained each prerequisite and whether it is still available. Check one-way travel, return visits, spent keys, death and checkpoint reloads. Resolve circular dependencies, inaccessible pickups, mismatched exits and missing room plans. For example, a key behind its own locked door fails review unless the plan proves another accessible route to it.

Record the reviewed revision, links to the maps, collection list, room plans and route checks, and Judge's decision in the production brief. A passing checker alone does not establish approval. Each map assignment must cite the approved revision and its room IDs. On resume, refresh or repair, verify those links before dispatch. If a route, placement or room changes, update the affected plans and recheck dependent routes before Judge approves the revision. Keep unaffected approved work.

Before dispatch, review the approved physics scope against the [collision and physics records](#collision-and-physics-per-asset). Record in the brief which systems the game uses, including controller and static collision, overlap events and hitboxes, scripted movers, dynamic rigid bodies, breakables and ragdolls as applicable. For each placement use its existing `collision` record to specify the intended contact by state or link to that decision. Record what can block, pass through, trigger or deal damage, and to which actor, prop or projectile. Give repeated placements a shared rule and document exceptions. Specify the intended collider footprint or absence. Include gravity, carrying and release, impact behavior, or reset rules when those affect play.

Give modelers the required collision footprint and state changes. Give programmers the contact pairs, motion and reset rules, and expected results. Resolve any unknown that could change a puzzle, route, hazard or modeled fit before dispatch. If the answer key leaves a detail open, record the Ore decision and label it as decided in the plan. Check these decisions in the brief review alongside the JSON checker, which checks presence of the placement's collision description.

In Ore, replay each distinct contact rule using ordinary player inputs. Cover deliberate blocking and pass-through, movement over edges and through openings, overlap triggers, scripted motion, dynamic props and ragdoll transitions where applicable. Exercise the fastest relevant motion against thin surfaces and test state changes and resets. Verify repeated placements through their shared rule and test exceptions at their actual locations. Run affected room solutions and progression again and record the placement, action, expected result and observed result.

Keep the human-readable brief and its linked JSON production record synchronized. Use the checker below and the existing checks: `python tools/game_plan.py check <plan.json>`, `python tools/title_playtime.py check`, `python tools/build_title_achievements.py --check` and `python tools/build_title_rosters.py --check`. Read the output, correct the identified source records, and rerun. The checker fails on empty records, unresolved IDs and files, missing rooms, inconsistent time totals, required mechanics used before practice or demonstration, failed puzzle solutions or resets, repeated decision sequences without an explanation, missing shot spans, and audio extending past the scene. A clean result still requires checking coverage of the answer key, layout and reference sheets, authored originality, and continuous movement in Ore.

```powershell
python tools/production_plan.py path/to/production_plan.json --planning --json
```

For planning, a cue can use `purpose` and `target_ms` with its ID, speaker and start offset. Run the same command without `--planning` before final assembly to check the finished cue fields below.

### Production record fields

IDs are unique within each array. All relative files resolve from the JSON file's directory. Required prose fields describe actual design decisions. Use explicit empty arrays for unused scenes, achievements, or puzzles. A voiced scene has cues. A silent scene has timed shots and an empty cue list.

| Record | Fields consumed by the checker |
| --- | --- |
| Plan | `title`, `menu_entry`, `source_review`, plus arrays `modes`, `levels`, `mechanics`, `assets`, `scenes`, `achievements` |
| Mode | `id`, `start`, `ending`, ordered `route` of level IDs, `level_count`, `clear_minutes`, `completion_minutes` |
| Level | `id`, `entry`, `exit`, `shape`, `palette`, `difficulty`, `layout`, `clear_minutes`, `completion_minutes`, `scene_plan`, `mechanic_timeline`, `placements`, `puzzles`, `scene_ids`, `achievement_ids` |
| Mechanic and timeline beat | Mechanic has `id`, `input`, `rule`, `feedback`, `failure`, `persistence`, `implementation`. A level beat has `id`, `mechanic`, `phase`, `trigger`, `use`. |
| Puzzle and solution step | Puzzle has `id`, `insight`, `decision_group`, `variation`, `recovery`, `initial_state`, `goal_state`, ordered `solution` and `failure_trials`. Step has `id`, `beat`, `actor`, `action`, `feedback`, `requires`, `sets`. State maps use boolean, integer or string values. A failure trial has `id`, `failed_state`, `reset_sets`. The optional `repeat_reason` explains an intentional rehearsal. |
| Scene, shot and cue | Scene has `id`, `level`, `beat`, `trigger`, `camera`, `blocking`, `control`, `skip`, `resume`, `duration_ms`, ordered `shots` and `cues`. Shot has `id`, `start_ms`, `end_ms`, `camera`, `subject`, `action`. Cue has `id`, `speaker`, `line`, `caption`, `start_ms`, `measured_ms`, `audio`. |
| Asset and placement | Asset has `id`, `purpose`, `fit`, `palette`, `silhouette`, `states`, `references`, `must_preserve`, `reject_if`, `output`, `preview`. Placement has `id`, `asset`, `site`, `orientation`, `collision`. |
| Achievement | `id`, `condition`, `verification`; each is bound to the eligible room lists. |

**Mechanics handoff.** Give the implementer the complete ordered room and mechanic matrix, input and state contract, intended action witnesses and failures, timing and feedback, persistence rules, exact scene/achievement triggers, and Ore acceptance checks. List every feature of the shared code the game builds on and whether this game turns it on or off ([mechanic toggles](../../AGENTS.md#mechanic-toggles-and-the-mechanic-tree)). A coding decision that changes any recorded solution, state or timing has to update the plan and rerun the checks. A built level is tried from data only with `python tools/game_check.py "<prompt>"` against the gated build in `engine/release/`.

**Modeling handoff.** Give the modeler only the assigned asset and room IDs, reference sheets and checked visual notes, exact named preset prompt where required, world dimensions, transforms and states, material targets, paths and review criteria. Compare the rendered result to the reference sheet at the written angles before accepting it. If the appearance fails, revise the asset and rerun that check. Carry implementation through the full game and use complete routes for pacing and release verification.

## Send the build brief in a new coding agent session

When the user requests a separate build chat, finish and save the entire written plan first. Include the full walkthrough, room briefs and views, events and cutscene timings, achievements, asset inventory, the full-resolution reference sheets, and the answer key and matcher output paths. Check that every required sheet exists before opening a modeling chat.

Make opening that the coding agent session the final action of pre-production. Send the completed handoff as its first message, then report that the build chat has started. Begin generation in the new chat.

Use the template below. Replace `{inserted prompt}` with the user's game prompt or the wording they approved for the build. Replace `{written plan path}` with the absolute path to the finished Markdown plan. Include the user's deadline if they give one. Include the [supplied game title and saved main-menu selection](../../docs/PLAN_FAST_GAMES.md#use-the-supplied-game-title-and-its-saved-main-menu).

> Build the following game in the PS1 style using the Ore engine.
>
> {inserted prompt}
>
> Use the game title from the user's prompt as the display title and the Ore Game entry. If that title already has a generated main menu, reuse it and connect New Game to the updated route.
>
> Use the supplied reference sheets and their location and state labels. Keep any remaining unknowns visible in the plan.
>
> Read the entire written plan at {written plan path}. Follow its ordered gameplay and transitions through each mode in scope. When the user requests the closest possible recreation, rebuild the planned room relationships, puzzle decisions and solutions, encounter order, scene beats and timing in Ore. Build meshes and materials from the reference sheets and write fresh dialogue for each cue. Play each route and compare matched sheet and Ore views before accepting the result. Report remaining differences. For an original game, follow the approved original designs in the build brief.
