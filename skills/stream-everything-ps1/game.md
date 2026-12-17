# Game prompt -> a playable game on the television

**COPYRIGHT STOP — ASK THE OWNER IMMEDIATELY.** If a copyright restriction blocks any part of a request, pause that part, report the exact issue and ask the owner how to proceed. Never independently rename, replace, redesign, reinterpret, retry through another worker or change the prompt to avoid the restriction. Keep the original brief intact. Wait for an explicit choice and any required source material. Apply only a permitted option. This overrides automatic fallback and minimal-change instructions for copyright cases, including in delegated and resumed work.

**Planning owns the complete 1:1 handoff.** For each model, including every roster entry, supply approved full-resolution views, dimensions, camera poses, precise contours, material and UV boundaries, occluded surfaces, scale, rig and attachment points, placement, collision and verification frames. Planning resolves missing information. Modelling reproduces the package exactly, checks the blockout first, then matches pixels without making new design decisions. Return incomplete packages to planning.


Author and review every new game at 640 × 480 (4:3). Check fixed-camera framing, aiming, HUD margins, menus and pointer hit areas in the embedded and game-only views. Fit the 4:3 scene on widescreen and measure text on the UI layer.

**Ore research pack first.** `python tools/ore_rag.py "<prompt>"` retrieves what we already know: the 446 game breakdowns, the per-title mechanic lists, rosters, areas, play times, achievement plans, answer keys, passed matches, built Ore games and every researched mechanic (about 21,600: the catalogue, library/mechanic_needs games, new ids and as-built atoms) with its status, code location and the games that use it. `tools/ore_judge.py` puts the pack in front of every game prompt and the `UserPromptSubmit` hook adds it to chat `game_prompt:` messages. Read it before Ore Matcher's output, reuse the mechanics it lists, and pass it to the blind matcher (`--blind` drops the title's own key and passed match). The index rebuilds itself when a source file changes.

Every new game starts with the [matching workflow](../../docs/PLAN_FAST_GAMES.md#the-matching-workflow-comes-first-owner-14-dec-2026): Ore Matcher (tools/ore_matcher/) routes the prompt as known or unseen, then answer key, blind match, score 100 (fun 80); only the passed output is built and retrained into Ore Matcher. Score a match with `python library/matching/score.py <title>`.

Then follow [game prompt intake](../../docs/PLAN_FAST_GAMES.md#game-prompt-intake) and [the five phases](../../docs/PLAN_FAST_GAMES.md#the-five-phases), in order: Pre plan -> Planning -> Modelling, HUD, Coding, Animation -> Stitching -> Fun and clean up. The game is playable only after Stitching and Fun and clean up; there is no early playable build.

- **Pre plan:** the [run length](../../docs/PLAN_FAST_GAMES.md#pre-plan-run-length) of the main mode only. The prompt
  is the title; one game; one mode unless the prompt asks for more. `python tools/game_plan.py resolve-title "<prompt>"`
  gives the catalogue slug; `steam-details "<title>"` gives store facts.
- **Planning:** choose the world structure first and write its rules, the achievement route, the asset plan, the
  menus, and the elapsed-time estimate for the complete game, from the passed matcher output and its answer key.
  Where the key names part of a set, generate the rest from the same pattern. Every asset gets a labelled PS1-style
  reference sheet from Picture Maker, made from the key and the plan. Put the entire
  game, its play-time target and its achievement route in the build brief. Tools: `python tools/game_plan.py check
  <plan.json>`, `python tools/build_plan.py make <stem>`, `python tools/production_plan.py --planning <plan>`. Level
  layouts: `python tools/level_layout.py render|check <layout.json>`, then `python tools/layout_to_level.py
  <layout.json>` for the record keys.
- **Modelling, HUD, Coding, Animation:** build exactly what the plan gives. Code the missing mechanics, model from the
  plan's reference sheets, make HUD art with Picture Maker (the ore-picture agent,
  [AGENTS.md](../../AGENTS.md#local-picture-maker-image-generation-for-all-2d-art)), and generate animation rigs in parallel
  with the models. Before coding, read `engine/judging/API_SHEET.md` (`python tools/api_sheet.py` rewrites it).
- **Stitching:** link animations to models, HUD buttons to actions, mechanics and AI to characters, levels and the
  player, physics and collisions to items.
- **Fun and clean up:** a sped-up auto-player run for bugs; forgiving triggers (jitter the auto-player's position and
  it still triggers; pixel-perfect jumps stay possible, but no gate or trigger is one tiny spot); human playability;
  game feel (squash and stretch, screen shake, hit stun). `python tools/game_check.py "<prompt>"` tries the game from
  data against a built exe.

The game-feel guide book (`library/titles/GUIDE_BOOK.md`) is used in Planning, Stitching and Fun and clean up; the fun monitor scores the plan
and the build against its checklists (pass: 80%, no unfixed **no** in chapter B) and the judge cites its rule codes. Accuracy to the original wins where they disagree.

## Part 1: mechanics

1. **Map the prompt** with `library/genres.json` (genre words and aliases -> mechanics) and `library/mechanics.json`. A named game maps to its genre and the values that give its feel; the content is original (SKILL.md rule 6). A niche game not in the list: look it up on the web, add one alias to `library/genres.json`, then map it.
2. **Every game is 3D.** A 2D game is the same world with the mover locked to a plane (`"lock": "z"` or `"x"`) and the camera to the side or above (`cam.offset`). Never write a separate 2D controller.
3. **Reuse first.** Read `engine/game/game.cpp`, `engine/judging/API_SHEET.md` and the records in `library/prompts.json`. Every mechanic exists once and is a per-game toggle ([AGENTS.md](../../AGENTS.md#mechanic-toggles-and-the-mechanic-tree); `python tools/mechanic_tree.py --check`). In order of preference:
   - only values change -> a new record, no code;
   - a mechanic is missing (`library/titles/MECHANICS_LEFT.md`, rewritten by `python tools/mechanics_left.py`) -> add that one module, as few lines as possible, driven by record values so the next game gets it free; log it in fixes.md with the genres it unlocks;
   - never fork `game.cpp` per game.
4. **Record** in `library/prompts.json` under `game`:
   ```json
   {"prompt": "...", "title": "ORIGINAL TITLE", "genre": "Walking sim", "tags": ["walk", "garden"],
    "mover": {"speed": 4, "accel": 30, "gravity": 22, "jump": 1.0, "lock": ""}, "cam": {"offset": [0, 4, 6.5]},
    "player": "res://assets/actors/cadet/cadet.glb", "start": [0, 0.1, 12], "goal": [4, 0, -17],
    "sky": "#8ab8e8", "ambient": "#b8c8d8", "sun": [-50, 40], "fog": 0.004,
    "items": [ ... same items as a room, "ghost": 1 = no collision ... ]}
   ```

What exists: `library/mechanics.json` has 711 mechanics (702 done, 8 partial, 1 not done); the 9 left are in `library/titles/MECHANICS_LEFT.md`. Game types are the 62 bases in `library/genres.json` `"bases"` (35 finished, 27 untested); each base's state is there. The template records (walking sim WANDERLANDS, block sandbox BLOCKWORKS, the "minecraft" record BLOCKWOOD RAMBLE) are in `library/catalog/mechanic_fixture_games.json`.

## World structures and existing world records

Choose from [fixed levels, procedural levels, finite open worlds, infinite procedural worlds, and single playfields](../../docs/PLAN_FAST_GAMES.md#choose-the-world-and-write-its-rules).

- **Existing endless world records** have a `"world"` spec. The generator (`engine/game/worldgen.cpp`) makes square chunks around the player and drops them behind. The same seed gives the same world. The spec can describe new biomes by ground colour, density, and weighted model lists.
  ```json
  "world": {"seed": 7, "chunk": 16, "radius": 3, "gate_every": 0, "biome_scale": 240, "trail": "#8a7650", "water": "#3a6a7a",
            "biomes": [{"name": "pine forest", "ground": "#4e5a30", "density": 1.1, "at": [-0.18, -0.3], "lift": 0.8,
                        "props": [{"glb": "res://assets/level/tree_pine/tree_pine.glb", "w": 4, "scale": [0.9, 1.6], "c": {"leaf": "#2a4e2a"}},
                                  {"glb": "res://assets/level/lily_pad/lily_pad.glb", "w": 4, "water": 1}]}]}
  ```
  `"fog_range": [22, 54]` hides the edge. `density` = things per 4 x 4 m on average; `"water": 1` = only on ponds.
- **The template walking sim is one endless forest** whose biomes are forest types (`tools/make_template_library.py`,
  which writes the template records into `library/catalog/mechanic_fixture_games.json` and refuses an enemy-kind
  model): pine forest, old pinewood, leafy wood, autumn wood, snowy pines (high ground), dead wood, mushroom hollow
  (low ground). Each has its own trees, props and notables.
- **The walking sim is calm: no enemies, chill relaxing vibes** (owner, 25 Nov 2026). One rule, `engine/core/library.cpp`
  `calm`: a `"genre": "Walking sim"` record never holds an `enemy`-kind model. It runs on the AI's adds and borrowed
  biomes (`from_ai`) and on every loaded record; the template tool refuses enemies, and `tools/ai_ask.py`
  offers CRITTERS instead of ENEMIES and tells the AI a scary theme keeps its places and mood, not its creatures.
  Harmless wildlife is kind `critter` (bird, fish, snow_slider; the files stay in `assets/enemies`); it is allowed and
  wanders gently, never towards the player (motion-sound-voice.md "Creature animation categories"). Mood: `intensity`
  stays 0 (only combat code raises it), so the story never stops for `focus` lines; reactions come only from `see`,
  `use` and `biome` of calm things; the template music and ambience are `music_walk` and `ambience_garden`.
- **Noise, never scatter** (`engine/game/worldgen.cpp`, all seeded from the world seed):
  - *temperature* (scale `biome_scale`, 240 m) and *moisture* (0.8 x that) are smooth single-octave fields. Each biome
    has a spot `"at": [t, m]` in them; a point's weight for a biome is `exp(-d^2 / 2 BLEND^2)` of its distance to that
    spot, normalised (BLEND 0.14). So each forest type has a core and fades into its neighbours over tens of metres
    (the largest weight change per 2 m along 400 m stays under 0.25). A biome without `at` is spread along
    temperature (old records).
  - *thicket* (36 m, 2 octaves) multiplies density from clearings (x0.1) to thickets (x1.6); the trail (|trail noise| <
    0.035) is a ground colour and thins the forest along it, so paths run through open ground.
  - *Blend rule:* ground colour, density and height are weight sums; each thing first draws WHICH biome it comes from by
    the weights, then a model by that biome's `w`, so a band between two forests mixes their trees in proportion.
  - *Placement:* a jittered 3.2 m grid (5 x 5 per chunk), every roll from the chunk's seed. Notables go first and keep
    a 1 m yard; solid things keep a 1.2 m gap between their footprints (body 0.6 m) and stay half that inside their own
    chunk, so nothing overlaps across chunk borders either. Nothing within 6 m of the start.
- **Height:** hills (110 m, 2 m up and down) + bumps (10 m, 15 cm) + each biome's `"lift"` (metres) weighted by the
  blend. Ground under -1.7 m is a flat pond (colour `water`, walkable). The ground sheet's 2 m corners take this
  height and its collision is the same triangles, so chunks meet with no crack. Things stand at the lowest ground
  under their footprint minus 4 cm (they sink a little on slopes, never float). Steepest ground stays under 18 degrees
  (99% under 12), so the player never needs to jump. The path-finder treats boxes relative to the ground under them
  (anything over 8 cm is an obstacle).
- **Old saved records** naming meadow, forest, ruins, village carry their own biomes. An AI answer naming a biome
  the current game lacks takes that biome from any saved game that has it (`Lib::from_ai`).
- **A walking sim has no goal.** No gates, no portals, no level clear (`"gate_every": 0`): walking around IS the game.
- **The auto-player explores, it does not potter.** It keeps a heading, picks something worth a look that lies ahead (10 to 70 m off, never back the way it came), walks there without stopping at everything on the way, then turns a little and picks the next; with nothing ahead it walks on. It only pauses (under a second) while something opens.
- **Things worth a look** are biome props with `"notable": "<what the streamer calls it>"`. Coming within a few metres emits `happened("see", name)`; passing close counts as a discovery, without stopping. The streamer may mention it and chat reacts.
- **Things that can be used** add `"use"`: `{"part": "lid", "rot": [-75, 0, 0], "sfx": "chest_open"}` turns a part of the model (a lid, a door, a lever), `{"take": 1, "sfx": "pickup_coin"}` picks it up. Reaching it emits `happened("use", name)`. Works for the human and the auto-player alike. Add interactions as data like this before writing code.
- Creatures (`assets/enemies`) and pickups (`assets/pickups`) are scattered the same way. Creatures move by their
  animation category (`engine/game/motion.cpp` `Motion::set_state`). In a walking sim only critters appear.
- Generated worlds can use recurring goal locations (`gate_every` above 0). They are invisible unless the record supplies a `world.gate` model. Fixed levels can use an invisible `goal` or `kind: exit` at an opening, or use a trigger or objective for other exit behaviors.
- **Fixed levels** (a room, an arena, a stage) list `items` and a `goal`. They can still use a `world` spec with no props just for the ground.

## Block sandbox (genre "Block sandbox")

An original first-person block-building sandbox. Code: `engine/game/voxel.cpp` (the world and its mesh),
`sandbox.cpp` (body, mining, placing, bag, day and night), `sandbox_bot.cpp` and `sandbox_bot_realm.cpp` (the
auto-player), `survival.cpp`, `creatures.cpp`, `crafting.cpp`, `sandbox_world.cpp` (saving, water, leaves, growth),
`village.cpp`, `realms.cpp`, `bow.cpp`, `hand.cpp`, and `hud.cpp` (`sandbox_ui`, `sandbox_pause`). Checks:
`OreEngine.exe --sim sandbox_checks` (`engine/game/sandbox_checks.cpp`; also the end of `--sim checks`). Pictures:
`OreEngine.exe --judge game <prompt>` (`engine/judging/JUDGING_SHOT.md`). Data, read at run time:
`game/sandbox/blocks.json`, `items.json`, `recipes.json`, `creatures.json`, `village.json`, `realms.json`. Nothing of
any named game is copied: our names, our own recipes and grid shapes (drawn from our own icons), the project's grey
textures tinted, the project's fonts and sounds, our own mark drawings (the bars sit over the hotbar in the genre's
usual places, owner's request).
- **Record:** like a walking sim, `"genre": "Block sandbox"` and a `"sandbox"` spec instead of `"world"`:
  `{"seed", "radius": 4, "biome_scale": 220, "water": 17, "snow": 34, "day": 600 (seconds a day), "day_start": 0.08,
  "palette": {block: colour}, "ores": [...] (optional), "give": [[item, n]] (optional), "biomes": [{"name", "at": [t, m],
  "top", "under" (block names), "tree": "broadleaf" | "pine" | "none", "trees": 0..1, "lift": metres}]}`. Template:
  "endless block world to mine, craft and build in" (BLOCKWORKS); the owner's "minecraft" is a record of the same kind
  (BLOCKWOOD RAMBLE, seed 23).
- **World:** 1 m blocks, chunks 16 x 16 x 48, kept 4 chunks round the player (data one ring further, so faces at chunk
  edges are culled), dropped behind; the fog (30-58 m) hides the edge. Same noise fields as the forest:
  temperature/moisture pick the biome (meadow, broadleaf wood, pine wood, snowfield, dunes, gravel hills), height =
  21 + hills (140 m, 3 octaves, 13 m) + rolls (26 m, 2.5 m) + a ridge field that throws up cliffs + the blended lift.
  Layers: deepstone (y 0, unbreakable), stone, 3 under-blocks, the top block; sand by water, snow over 34; still
  water to y 17 (walkable); ore pockets (3 x 3 x 3 blobs: copper 22 a chunk y 6-30, iron 12 y 3-22, crystal 2 y
  2-10); block trees kept 2 blocks inside their chunk. Edits (mined and placed) are kept per chunk and applied whenever
  the chunk is made again. Data and meshes are built on worker threads; the 5 x 5 chunks round the spawn are made
  before the loading screen goes.
- **Mesh:** only faces against air or see-through blocks, one quad each (no greedy merge: no T-junctions, no cracks
  under the PS1 vertex snap), one surface per chunk on one texture array of the grey textures (mipmapped, nearest),
  tinted by vertex colour with a fixed shade per side; a face under something solid is drawn at half light, so
  tunnels are dark and torches matter. The voxel shader also draws the looked-at block's outline and the mining
  cracks into the same surface (nothing laid on top: no flicker). Ores are stone with painted flecks; torches are
  small glowing boxes. New block shapes (blocks.json `box`, `off`, `cross`): any block can be a smaller box on its
  cell floor (torches, doors, ladders, crops, saplings). New blocks go at the end of blocks.json (ids are file order,
  and saves hold ids).
- **Body:** a 0.6 x 1.8 m box moved one axis at a time against the grid (no physics engine, so checks can step it):
  speed 4.3, jump 1.25 m (one block); a fall from more than 3.5 m costs 1 health a block past 3; out of the world =
  back on the ground.
- **Survival** (`survival.cpp`): health 20 (10 hearts, halves shown), hunger 20 (10 pips). The bars (owner, 25 Nov
  2026) sit in one row right above the hotbar, which stays centred at the bottom: health from the hotbar's left edge
  filling to the right, hunger ending at its right edge filling to the left (its half mark mirrored), each 10 marks
  of 9 px, a gap in the middle; armour plates in a row above health, only while worn. Hidden with the hotbar while the
  bag is open. No breath bar (water has no depth). Hunger drains 1 a minute standing, 1 per 50 m walked, 0.05 a
  jump, 0.025 a block mined, 0.08 a swing; at 18+ health comes back 1 every 3 s (0.5 hunger each); at 0 it costs 1
  health every 5 s, never the last point. Hurt = a red flash, the "hurt" sound, a knock back. Food (items.json
  `food`): raw meat 3, cooked meat 8, fruit 4 (leaves give one 15% of the time), bread 6; eaten by holding the use
  button 1.2 s. Death at 0: "KNOCKED OUT" for 3 s, everything carried left in one bundle where you fell (walk within
  1.6 m to take it back; a newer death replaces an older bundle), then you wake at home (the bed, else the record's
  start) with full health and hunger; `happened("died")`. No drowning.
- **Experience:** orbs from ore (blocks.json `xp`), creatures (creatures.json `xp`), 1 per furnace smelt; level L
  takes 10 + 5 L points; the level number sits on a thin green bar right above the hotbar; half the points go at a
  death; saved.
- **Weapons and wear:** the mine button swings at a creature under the crosshair when it is nearer than the block
  (reach 3.5 m, one swing per 0.45 s, the first at once): damage = the held item's `dmg` (hand 1, picks 2-3, axes 3-5,
  swords 4/5/6/7 for wood/stone/copper/iron). Every tool and sword has `uses` (wood 60, stone 130, copper 190, iron
  250); the slot shows a wear bar; at 0 it breaks ("broke" event). Repair: two tools of one kind, at least one worn,
  alone in any grid -> one tool with both uses + 10% of new (capped), costs 1 level.
- **Armour:** one suit worn, put on with the use button while in hand: hide 5 points, copper 8, iron 12, wingscale 16;
  each point takes 4% off a creature's hit or bolt (never under 1; falls and hunger ignore it); it wears by one a hit.
  No shield.
- **Mechanics:** crosshair in the middle; the block under it within 4.5 m is outlined. Hold to mine: time = hardness
  x 1.5 (x 5 when it will drop nothing) / the tool's speed when it is the right kind (wood 2, stone 4, copper 5, iron
  7); cracks grow in 5 stages; the drop flies into the bag. Stone drops nothing without a pick; copper ore needs a
  stone pick, iron ore a copper pick, crystal an iron pick. Place the held block on the face looked at, never inside
  the player. Bag: 9 hotbar slots + 27, stacks of 64 (tools 1). Progression: log -> planks -> sticks / workbench ->
  wood tools -> stone tools, furnace -> copper and iron ingots -> copper and iron tools; torches, crystal lamps (the
  nearest 6 get a real light).
- **Crafting grid** (`crafting.cpp`; owner, 25 Nov 2026): the bag screen (E) has the armour slot, a 2 x 2 grid, an
  arrow and the result; a workbench opens the same screen with a 3 x 3 grid; a furnace: input over a flame over fuel,
  a progress arrow, the result. Shaped recipes match their smallest bounding box anywhere in the grid, mirrored too;
  `shapeless` recipes match in any cells. A result click puts one on the cursor, shift + click makes all it can.
  Closing puts the grid and the cursor stack back in the bag. Furnace: one `smelt` every 3 s while fuel burns, working
  on with the screen shut; its slots and progress are saved. The recipe helper ("?"): recipes whose ingredients have
  all been in the bag (`seen`, saved); a click shows the pattern faintly in the grid. All recipes are ours, laid out as
  our icons draw the item. The auto-player shows the pattern, then `craft` takes the same ingredients from the bag.
- **Day and night:** a 10-minute day; night falls in a short dusk (`happened("night")`).
- **Creatures** (`creatures.cpp`, one shared AI; traits in `creatures.json`): steering on the blocks with the
  player's box rule, a hop up any one-block step, never a step towards a drop of more than 3 blocks. Spawning every
  2 s in a ring 18-34 m round the player, in groups; at most 12 alive (6 passive); gone past 56 m; no allocation per
  tick. Behaviours: **passive** wanders, flees 4 s when hit; **hostile** comes within 16 m and hits once a second
  (never through a block); **neutral** wanders, hostile for 20 s after a hit; **ranged** keeps its `range` and shoots
  a visible bolt every `reload` s. Flags: `burns_in_daylight`, `leaves_at_dawn`, `tameable` + `tame_food` + `feeds`
  (tamed, `happened("tamed")`), `follows_owner` (follows, defends within 10 m), `rideable` (a flag only). A hostile
  seen for the first time emits `happened("see", name)`.

  | Creature (model, anim) | behaviour | health | dmg | speed | spawn | flags | on | drops |
  |---|---|---|---|---|---|---|---|---|
  | goat (quadruped) | passive | 8 | 1 | 1.3 | day | tame_food fruit x2 (when tameable) | grass, snow | 1-2 raw meat, 0-1 hide |
  | boar (quadruped; pig-like) | passive | 10 | 2 | 1.2 | day | as goat | grass | 1-3 raw meat, 0-1 hide |
  | fleeceback (woolly quadruped: round fleece, dark face and legs, no horns) | passive | 8 | 1 | 1.1 | day, groups of 2-3 | tame_food wheat x2 (when tameable) | grass | 1-2 wool, 1-2 raw meat |
  | wolf (quadruped) | neutral | 14 | 3 | 2.4 | day | tameable: raw meat x3, follows | grass, snow | 0-1 hide |
  | dusk walker (zombie, humanoid) | hostile | 16 | 4 | 1.5 | night | burns in daylight | grass, dirt, sand, snow, gravel | 0-1 copper ore |
  | bone archer (skeleton_warrior, humanoid) | ranged 6-11 m, reload 2.4 s | 12 | 3 | 1.6 | night | leaves at dawn | as above | 1-2 sticks |
  | bog slime (slime, blob) | neutral | 10 | 2 | 1.8 | night | leaves at dawn | grass, sand, dirt | 0-2 fruit |
  | dusk beetle (giant_beetle, quadruped) | hostile | 10 | 2 | 2.6 | night | leaves at dawn, climbs | grass, dirt, sand, gravel, snow | 0-1 hide |

  Original, not copies (owner's rule): no creature explodes, splits, teleports, carries blocks or climbs walls by
  default; the dusk walker smoulders (flames, not a burst) at dawn; the archer walks off at dawn; the slime is
  neutral; the beetle is a plain fast biter. **The dusk beetle climbs** (owner, 25 Nov 2026): `"climb": true`; its
  model turns its feet to the face it presses on and stands upright again on top; no ceiling walking. The
  auto-player's roofed hut with its shut door keeps it out. **Per-game override** (the record's `sandbox.creatures`,
  `Mobs::apply_override`): `{"tameable": "all" | "none" | "default", "hostile": "none" | "default", "boss": "none",
  "<name>": {trait: value}}`; "hostile": "none" is a peaceful world (neutral ones become passive); a per-name value is
  taken only for a trait the creature already has with the same type, or a yes/no flag.
- **Creature abilities** (`creatures.cpp`; all off: no creature of ours has one; set them by hand in
  `game/sandbox/creatures.json`):

  | Key | Values | What it does |
  |---|---|---|
  | `attacks` | list of entries (below); a hostile creature with it uses these instead of its plain `damage` | the first entry whose `range` fits and whose `every` wait is over is used |
  | ... `range` | [near, far] metres, default [0, 1.7] | when the entry can be used |
  | ... `every` | seconds, default 1 | wait before the entry is used again |
  | ... `damage` | number | health taken (armour counts) |
  | ... `lethal` | true / false (default false) | true: the hit ends it whatever the health or armour |
  | ... `shape` | "target" (default) or "area" | target: the player in reach (or a bolt with `ranged`); area: everything within `radius` of the creature |
  | ... `radius` | metres (area) | the area's size; blocks are broken only within 4 |
  | ... `breaks_blocks` | true / false (default false) | area: breaks blocks in reach (never deepstone, veils, lava, bells); a chest's things are dropped |
  | ... `self_destruct` | true / false (default false) | area: the creature is gone after the hit |
  | ... `windup` | seconds (default 0) | the creature stops and pulses in size, then the hit lands |
  | ... `ranged` | true / false | target: a visible bolt instead of a hit in reach |
  | `teleport` | {"range": m, "cooldown": s, "when": ["hit", "far", "looked_at", "random"], "liquids": false} | jumps to a standing cell within range, a puff at both ends; hit: away from the hit; far: next to the player; looked_at: when under the crosshair; random: now and then |
  | `carry` + `takes_blocks` + `takes` | true, true, ["block", ...] | lifts exactly one allowed block next to it (never a chest or anything in the player's bag), shows it over its head, drops it when it falls |
  | `climb` | true | goes straight up any solid face it walks into (not a shut door), over walls and roofs, and down drops |
  | `angered_by` | list of "hit", "looked_at", "near" (default ["hit"]); neutral creatures | looked_at: the crosshair rests on it within `look_range` m (24) for `look_time` s (0.3); near: within `near_range` m (3) |
  | `calms_after` | seconds (default 20) | how long without seeing the player before an angered neutral creature calms |
  | `model`, `tint`, `c`, `scale` | see below | which model, its colours, its size per axis |

  Any entry may have `"model"` (an index model or the built-in `"blocky_human"`, six boxes made in code in
  `engine/game/motion.cpp`, moving as a quadruped-category creature with swinging arms), `"tint"`, `"c"` ({part:
  colour}) and `"scale"` (a number or [x, y, z]). `drops` entries take an optional fourth value, a chance 0..1. The
  loader warns (never fails) on a missing model or an unknown item. The owner's `boomer` uses blocky_human tinted
  #3fae3f; `gun_powder` and `rotten_meat` (food 2) are items for the owner's drops.
- **Darkness** (`Mobs::light_level`; owner bug fix, 25 Nov 2026): light at a cell is 0-15: block light (8 minus the
  distance to a torch, lamp, glowshard, veil or bell) and sky light (the sun's share of 15, less two a step from the
  nearest cell open to the sky, through air, plants, glass, water or leaves: under a tree is lit by day). Night
  creatures appear only at 0: on the surface only at night, under ground only in unlit caves or shut unlit rooms,
  never near a light. By day a night creature in any light for 30 s is gone (burners burn first, leavers walk off).
  Realms keep their own rule: their creatures appear at any light and are never cleared at dawn. The bug it fixed:
  the day spawner took any floor under the top block (often leaves), so creatures appeared in tree shade by day.
- **Bed and home:** pine needles drop fibre half the time; 4 fibre = cloth; 3 cloth (or 3 wool) + 3 planks = a bed,
  drawn by the `sandbox_bed` model (`assets/props/sandbox_bed`), turned so the head end points away from the player
  (saved as `"facing"`); collision stays the full block. The use button makes it home ("HOME SET: YOU WAKE HERE"); at
  night, with nothing hostile within 8 m, the screen goes dark 1.5 s and it is morning (refused: "YOU CANNOT SLEEP:
  SOMETHING IS NEAR").
- **World and building** (`sandbox_world.cpp`):
  - **Saving** per record: one JSON per prompt in the user folder (checks and judging runs keep it off) with the
    edits, the bag (worn tools keep their wear), the armour, chests, furnaces, growth, position and look, time of
    day, health, hunger, home and bed; written every 60 s of play and on leaving. Over 4 MB the farthest chunks'
    edits are left out. A save of another seed is ignored. Every slot is checked on load. Creatures are not saved.
  - **Doors** (6 planks): two high; the use button opens and shuts both halves (not with anyone in the doorway);
    creatures cannot pass a shut door; either half breaks the whole door.
  - **Ladders** (7 sticks -> 3): walking into one or jumping climbs 2.6 m/s, else it holds you; no fall damage.
  - **Glass** (sand + a stick at the furnace): solid; drawn as a frame and two streaks (no transparency sorting).
    Creatures' reach and bolts stop at it.
  - **Chests** (8 planks): 27 slots beside the bag; a broken chest gives back what it held.
  - **Falling:** sand and gravel drop a cell every 0.05 s while the cell under them is air (never into the player).
  - **Leaf decay:** breaking a log queues the leaves within 4 blocks; one with no log within 4 goes and gives its
    extras (fruit 15%, sapling 8%; needles fibre 50%, sapling 5%).
  - **Farming:** a hoe on grass or dirt -> farmland; seeds (12% from grass) -> wheat in 4 stages; ripe wheat ->
    wheat + seeds; 3 wheat = bread. Saplings grow into a small broadleaf tree when there is room.
  - **Flowing water** (blocks.json `spring`, `rill_3..1`): a spring feeds rills of strength 3, 2, 1 one step out each
    on the flat; water spreads sideways only from a cell resting on something solid or a spring; falls keep their
    strength; an unfed rill sinks and goes. Drawn at its strength's height, faces only where they show (no flicker).
    One chunk in five may have a 3 x 3 spring pond (`"ponds": false` turns them off). In flowing water: speed x0.55,
    the jump swims up, no fall damage. The sea stays still and walkable.
  - **Pail:** empty, the use button scoops the spring looked at (or fills from the sea, which stays); full, it pours
    a spring.
  - **Slabs and stairs** (blocks.json `of` + `form` + `face`): one block -> 2 slabs, 3 slabs -> 2 stairs. Look,
    hardness, tool and tier come from the `of` block. Collision box by box; the body steps up half a block without a
    jump. Drawn box by box, opposite faces only, so nothing flickers.
  - **Bow** (`bow.cpp`): 2 sticks + 2 fibre, 120 uses; arrows x4 = a stick, a cobble and a fibre. Hold the use button
    to draw (full at 1 s), let go to shoot: speed 12-38 m/s and damage 2-8 by the draw; a tap under 0.15 s shoots
    nothing. Arrows fly on an arc and stick in blocks for 20 s. **Burst arrow** (arrow + gunpowder): every creature
    within 3 m is hurt 6; it never breaks a block and never hurts the player. No explosive block.
- **Caves, village, realms, the dragon:**
  - **Caves** (`Voxel::_caves`): two 3D noise fields near 0 make winding tunnels, a third a few chambers, from y 3 up
    to 5 under the top and never above y 12 (spec `cave_top`; `"caves": false` turns them off). 5% of cave floor
    cells are copper or iron ore.
  - **Village** (`village.cpp`, `village.json`): planned from the seed 40-64 m from the start on the flattest dry spot;
    3-5 huts (stone-brick walls, plank roof, open door, glass window, torch, bed), a wheat field, a loot chest.
    Villagers (h_farmer, h_builder, h_healer) one per hut within 50 m: they stroll by day and go in at night; they
    never fight; the use button opens their trades.
  - **Realms** (`realms.cpp`, `realms.json`): each realm is part of the same world far out along x. A gateway is built
    by hand and woken with a key item; its veil takes you to the realm's middle (a safe 7 x 7 patch with a way home).
    Sky, ambient, fog and light are the realm's own. The cavern realm (slag, still lava that burns, glowshards, ember
    ore only there) needs a copper arch + lamp; the Hollow Steppe (dark slate under a deep-blue sky, raised so the
    black dragon reads against it; three bell stones) needs a plate of ember blocks + a steppe sigil, so the cavern
    realm is a required step.
  - **The dragon** (creatures.json `dragon_red`, "the ashwing"): circles the middle, breathes a fan of 5 embers every
    5 s and dives every 11 s (attacks in data). In the air a hit does 30%; ring a bell and it lands beside it to rest
    for 8 s. Its name and a red bar at the top while within 40 m. It drops 3-4 wingscales and 100 experience; a way
    home opens; it never comes back (saved).
  - **Overrides** (record sandbox spec): `"caves": false`, `"village": false`, `"realms": false`,
    `"creatures": {"boss": "none"}` (no dragon; the steppe's way home is there from the start).
- **Auto-player** (`sandbox_bot.cpp`, the same controls as the human): chop a tree -> planks, sticks, workbench, wood
  pick and axe -> a staircase down (never a shaft) -> stone pick -> a tunnel mining every ore it can harvest -> back
  up -> furnace, torches, ingots, copper pick -> a hut from day 0.14 (with 30 blocks) -> walks 30-50 m on and starts
  again. Survival first in each plan: back to its bundle after a death, eat at hunger 14 or less, hunt a passive
  animal when it carries under 3 food, cook at its furnace, make swords after picks, remake a broken tool. Night:
  anything hostile within 14 m that can reach it is fought (or fled without a 4-damage weapon and 10+ health gone)
  unless it is sheltered. Evening: with a bed it sleeps; else the night in its hut within 100 m; else it digs down
  three blocks, roofs over, lights a torch and waits. It gathers fibre for a bed, makes cloth, hide armour, tames a
  wolf when it has spare meat, stops its stairs at a cave's edge and lights it, walks through the village once a day,
  and with a bow shoots at a dragon on the wing. It never breaks what it built, never builds a gateway or seeks the
  dragon, never uses sand or gravel for a hut, and does not make bows, pails, slabs or stairs or farm. A station it
  cannot place sends it a few steps on; any job that fails 30 plans in a row without it moving sends it a few steps on
  and counts a stuck wait. A hut is never put on sand. Emits `see`, `made`, `night`, `stuck`.
- **The auto-player's hut** (built for a watchable night): 5 x 5 on a level spot holding nothing it built before.
  Everything is placed from inside, against a face the eyes can see: floor, walls (corners first), then the roof from
  a pillar in the middle, closing the rest from below. Short of blocks it digs some from the ground. Inside: a torch,
  a workbench, a furnace and a chest in the corners, the door, glass in the back wall when it can. Night: from day
  0.42 it walks in, shuts the door, and until morning crafts, sorts spare blocks into the chest, looks out of the
  window; out only to eat; it fights only what gets in. Usable while at most 3 of its 25 roof blocks are missing.
- **Controls (human, after + or in game-only view):** WASD walk, space jump, mouse look; hold left = mine or hit
  the creature under the crosshair; right = use: feed a creature its taming food, talk to a villager (trades),
  ring a bell stone, sleep in a bed, open a chest, a door, a workbench or a furnace, wake a gateway, put on armour,
  till with a hoe, else place the block in hand; hold right with food in hand = eat; hold right with a bow = draw;
  wheel or 1-9 = hotbar; E = bag with the 2 x 2 grid (E or Escape again shuts it). In the screen: left click picks
  up / puts down / swaps a stack, right click picks up half / puts down one, shift + left moves a stack (and on the
  result makes all it can); "?" opens the recipe helper; trades: click, or up/down + Enter. Player keys follow the
  fixed set in `engine/judging/KEYS.md`. The mouse: captured while the human plays with no screen open, freed by any
  screen, taken back when a screen shuts by any route and when the window regains focus (`Sandbox::_mouse_sync`).
  No controls hint is drawn over the game view (owner, 25 Nov 2026).
- **Slot icons:** every box block is a small cube icon (top and two sides, shaded 1 / 0.8 / 0.6), made once at start
  (`Sandbox::_cube_icon`); torches, doors, ladders, crops, saplings, veils and glass keep a flat picture.
- **First-person hand** (`hand.cpp`; owner, 25 Nov 2026): a sleeve and a fist of boxes at the bottom right, coloured
  from the player's own body (its `player_tints`), or the item in hand (a block: a small cube; tools, swords, the
  torch and the bow: small 3D models from items.json `held`, coloured by the item's `ic`; anything else: its icon). A
  jab on each swing, a bob while walking, a kick back when hurt, raised to the mouth while eating. Drawn over the
  world (never inside a block), lit by the light where the player stands, so it darkens at night and in caves; in a
  realm the dark end is the realm's own ambient. Hidden while a screen is open, on the title, dead or asleep.
- **Not done:** fences, item throwing, breeding, drowning (no breath), keys and locks, the auto-player farming.

## Pause menu

Escape while the human plays with no screen open opens the pause menu in every game type (owner, 25-26 Nov 2026;
`engine/game/game.cpp` `set_pause`, drawn by `hud.cpp` `pause_menu`, or `sandbox_pause` in the block sandbox). Escape
with a screen open shuts that screen first. The game stops (nothing moves); the stream around the TV goes on. Our own
plain panel: RESUME, CONTROLS, OPTIONS (mouse speed 0.25-3, invert Y, volume; the block sandbox also view distance
2-6 chunks), SAVE NOW (says SAVING IS OFF in checks and in games that do not save), AUTO-PLAYER (hands back). Options
are kept in `sandbox_options.json` in the user folder, never in library data. The auto-player never opens it; it
shuts when the auto-player takes over or the game leaves play. On the title or loading screen Escape only frees the
mouse.

## Loading screen

Every `load_record` (a new prompt, a saved one, an AI or desk answer, the start) shows a loading screen on the TV
(`engine/game/game.cpp` `Game::_loading_screen`): the record's sky colour darkened, the game's name large in its font,
the record's title small under it when different, LOADING with dots and a bar, then a 0.3 s fade. The name is the
prompt the owner typed (stored censored, max 150 characters) in title case, wrapped to three lines with the font
shrunk to fit (`hud.cpp` `fit_size`); a record with no prompt shows its title (`game_name`, also used on the title
screen). It stays `LOAD_MIN` = 1.6 s, longer until the block sandbox's start chunks have meshes (15 s cap). The game
takes no input while it shows; the stream keeps talking.

## Game only (numpad -)

Numpad minus (`engine/core/stream.cpp` `Stream::set_game_only`): the TV's view fills the window (the same 1/3
resolution, so the PS1 look is kept), the room, streamer, chat, prompt boxes, hint and status lines are hidden, the
human gets control with the mouse captured, the simulated chat pauses and the streamer's voice stops (the story
carries on from where it was afterwards). "Game only: numpad - to return" shows for two seconds. Pressed again: the
layout comes back, the mouse is freed and the auto-player plays. + still swaps control and Escape opens the pause
menu inside it as outside. The game's own HUD stays.

## No flicker

- **One ground surface.** Grass, path, water and biome are colours at the corners of one sheet per chunk. Never a path or pond laid on top of the ground: two flat surfaces a few centimetres apart shimmer.
- **Pieces of a few metres.** The PS1 vertex wobble moves every corner by up to a pixel; on a 40 m polygon that swims. The ground is 2 m cells.
- **Mipmaps on every texture** (`engine/core/ps1.cpp` `texture_create`): pixels stay sharp close up and stop sparkling far away.
- Camera near 0.2 and far 120, so close surfaces do not fight.
- Decals that must sit on a wall or floor are painted into that surface's texture, or stand at least 3 cm proud of it.

## The auto-player

- Lives in `engine/game/game.cpp` (block world: `engine/game/sandbox_bot.cpp`). No machine learning, no AI, and it moves through the same `Game::_move` the human uses. Second player is always AI.
- **It never follows a fixed route.** Three times a second it finds a path (`Game::_map`, a 1 m grid 96 m around the player) from where the player is NOW to the goal, round every solid box in the level. So it cannot be left facing a wall, and it carries on correctly after the human hands back anywhere in the world. The map is rebuilt when the player has moved far or chunks changed.
- **Solid things need a collision box** (a model's sidecar `"solid": [w, h, d]`) or the path-finder cannot see them. Things you walk through have none.
- **Safety net** (should never fire; `stuck_waits` counts it and the check demands 0): no progress for `stuck_timeout` -> tries `jump`, `left`, `right`, `back`, remembers what worked at that spot; after `max_tries` it steps to the next open cell on its path and writes the spot to `library/bot_log.json`.
- **The human cannot get stuck either:** levels are generated with gaps wider than the body, and falling out of the world puts the player back on the last ground stood on.
- **Who plays at start** (owner, 25 Nov 2026; `engine/game/main.cpp`, `ORE_START_CONTROL`): the owner plays from the
  first frame in every game (the title waits for Enter), the mouse captured in first person once the game view is
  ready and the window has focus, never while a prompt or chat box has the cursor; "auto" starts with the
  auto-player. Checks and judging runs set it explicitly. A new game prompt keeps whoever was playing. The label
  under the TV says who plays.
- **How the streamer takes game events** (`engine/core/stream.cpp` `Stream::REACTS`): died -> rage (both fists slam the
  desk twice with a room-camera jolt and the `hit_heavy` sound, head down, then leaning back with the arms thrown
  up; made from the seated pose and arm IK, there is no rage clip: wanted), win / boss_down / level_up -> the cheer
  clip, hurt -> a flinch of the hands. Chat's death lines: NOOO, F, L, unlucky, LMAO, KEKW, rip...
- **Menus:** it presses start after `menu_wait` seconds. A game with more menu steps lists them in the record; the bot walks the list.
- **Bosses:** it never wins a boss fight first try (personas.md).
- **+** swaps auto-player and human at any moment: numpad + always, the main-row +/= key when no prompt box has the cursor (that one types). Human keys are the fixed set in `engine/judging/KEYS.md`; they are ignored while a prompt box has the cursor. Handing back, the auto-player carries on from where the player stands, heading where the human looked.

## Camera

- **A walking sim and a block sandbox are first person.** The camera sits at eye height (1.6 m) on the player, field of view 70, near 0.2 / far 120; the player's body is hidden. A record's `cam.offset` is ignored there; every other game keeps the follow camera at `cam.offset`. No head-bob (it would add to the vertex wobble).
- **Auto-player's eyes** (`Game::_aim`): turn towards where it walks, or to a thing worth a look within 7 m that is not behind it, eased and never faster than 2 rad/s; pitch follows the slope 4 m ahead, or tips to the thing it looks at. Never a roll: the horizon stays level.
- **Mouse look** (`engine/game/main.cpp` event, `Game::look`): taking over in first person captures the mouse; raw motion x `look_speed` turns yaw, pitch is clamped to +-80 degrees, applied at once. WASD walks where you look. While captured, mouse events never reach the stream UI and focus is taken out of the prompt boxes. The mouse is freed by + (which also hands back), Escape (the pause menu), the window losing focus, or a prompt box taking the cursor. Mouse speed and invert Y come from the pause menu's options. The hint line under the TV says "Mouse look on: press + to get the mouse back".
- No camera needs trees hidden in first person. A future endless world with a follow camera will need the crown-hiding back (fixes.md 26 Nov 2026).

## When the auto-player (or the human) cannot get past something

1. Read `library/bot_log.json`: game, position, goal.
2. Usual causes: a solid model with no `solid` box in its sidecar, a goal placed inside something, a gap narrower than the body (0.6 m), an obstacle that needs a mechanic the mover does not have.
3. Fix with the smallest change, in this order: a number in `library/tune.json` (applies in a second, game still running) -> the record or the model's sidecar -> the generator spec -> new code.
4. Write what failed and what fixed it in fixes.md. A fault that survives two correction rounds goes on the "Parked for the owner" list.

## Mechanics and genres (keyword system, no AI)

- **Where:** `library/mechanics.json` (every mechanic: `id`, `name`, `category`, clash `group`, `needs`, `status` done /
  partial / not done, `where` it is built, `bot` = can the auto-player use it, `notes`, extra prompt `words`, its
  `toggle`); `library/genres.json` (genre words with other spellings -> mechanics in priority order; `aliases` = game
  names -> a genre word only, never any content of that game, rule 6; `ignore` = filler words; `bases` = game types);
  learned words in `library/words_learned.json` `"genres"`. Owner's lists: `library/catalog/mechanics.md`
  (`python tools/make_catalog.py`), `library/MECHANIC_TREE.md` (`python tools/mechanic_tree.py`), and
  `library/titles/MECHANICS_LEFT.md` (`python tools/mechanics_left.py`).
- **The rule** (`engine/core/mechanics.cpp` `Mech::resolve`; checks `engine/tests/ore_tests.cpp` `mechanics_checks`):
  read the genre words left to right (longest match first, so "open-world crime sandbox" and "grand theft auto" are
  one word each); the first word's mechanics go in; each later word adds each of its mechanics unless one of the same
  clash group is already there (the earlier word wins; the loser goes to `dropped` with who beat it); a mechanic with
  no group is added once.
  "gta fps" -> third person, stealing cars, open world, missions, shooting (first person dropped);
  "fps gta" -> first person, shooting, stealing cars, open world, missions (third person dropped).
  Returns `mechanics`, split into `done` / `partial` / `not_done`, plus `dropped`, `unknown` words and `from`.
- **Clash groups:** camera (first-person, third-person, over-the-shoulder, top-down, side-scroller, isometric,
  fixed-camera, chase-camera, cockpit-view, free-pan), movement (walking, vehicle-only, flight-only, underwater,
  on-rails, grid-step, auto-run, click-to-move, no-avatar, ball-rolling), world-shape (endless-world, open-world,
  level-based, voxel-world, arena, single-screen, hub-world, room-graph, overworld-map, interconnected-map,
  race-track, board-world), time (real-time, turn-based, real-time-pause, active-time), health (hit-points,
  one-hit-death, percent-damage), death (lives, permadeath, instant-retry), gravity (low, zero), handling (arcade,
  sim). Everything else has no group and simply adds up.
- **Not-done mechanics:** `Mech::status_line` says in plain words what is not built, partly built or left out by a
  clash; `Mech::queue` adds each not-built mechanic ONCE to `library/requests.json` as `{"area": "mechanic",
  "mechanic", "name", "words", "prompts", "time"}` (later prompts only add words and prompts).
  `python tools/mechanic_requests.py` lists them.
- **Play no longer uses it** (owner, 8 Dec 2026: "no close connections anymore"): an unseen game prompt builds
  nothing, keeps the game on screen, is listed once in `library/requests.json` and goes to the generation queue
  (SKILL.md "What happens to a prompt"). The keyword engine is kept only for `--sim`, the judge, Studio's simulator and
  its checks (`engine/core/boxes.h` `keyword`). There:
  1. an exact record loads unchanged;
  2. else, if any genre word, game name or mechanic word is known, the game is rebuilt from the words every time and
     never saved (`"by": "keywords"`, status "composed"; `Mech::game`, `Lib::resolve`). The game type is a base in
     `genres.json` `"bases"` (`has` = the built mechanics that type really plays with the auto-player; `set` = record
     values a kept mechanic puts on). The earlier word picks the type too. The record is that type's closest saved
     record by prompt and tags (`Lib::_closest`, two words at least), else its template (`Lib::_game_base`). The
     loading title stays the typed prompt; the record's title, levels and art are the base's own (rule 6). A mechanic
     that is built but not in the chosen type's `has` is left out and named ("Not in the ... yet"): that is how a
     combination the auto-player cannot play is refused.
  3. known words but nothing built fits: the closest record, the whole prompt queued, and the status line says what
     is not built. No known word: the closest record, queued.
  A mechanic joins a base's `has` only once it plays there with the auto-player; `OreEngine.exe --sim checks` loads
  one game of each kind built from the genre words and lets the auto-player walk 4 s with no stuck wait.
- **The AI is asked only for a word that is no genre, game name or mechanic** (`unknown`). Contract for
  `tools/ai_ask.py`: system text = the genre words and mechanic ids with names; the answer is ONE of
  `{"means": "<genre word>"}`, `{"mechanics": ["<id>", ...]}` (at most 8), or
  `{"new": {"id": "kebab-case", "name": "plain words", "group": "<existing group or empty>", "notes": "one line"}}`.
  `Mech::learn(word, answer)` refuses anything else, learns (a) into words_learned.json `"genres"`, and for (b)
  appends a "not done" mechanic to mechanics.json. Never code, never a game's content.
- **Marking a mechanic done:** build it as record-driven code behind its toggle (step 3 above), set `status` to "done"
  (or "partial" with a note saying what is missing), fill `where` with the file and function and `bot` with whether
  the auto-player can use it, add its check, rerun `python tools/make_catalog.py`, `python tools/mechanic_tree.py
  --check` and `python tools/mechanics_left.py`, log it in fixes.md. Done means proven in every mode that uses it.
  Its mechanic `needs` must be done first; its `asset:` / `creature:` needs are the catalog's wanted lists.

## Frame rate

`engine/core/worker.cpp` (the frame-rate watchdog) pauses the game after two seconds under `tune.json` `min_fps` and writes draw calls, triangles and node count to `library/perf_log.json`. Fix order: fewer draw calls (static boxes are already one mesh; merge models, instance repeats) -> fewer triangles in view -> less work per frame.
