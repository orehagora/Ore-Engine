# Level layouts

Two files per layout, saying the same thing: `<name>.json` (a level-building agent builds from it without the picture)
and `<name>.png` (the owner reads it at a glance). Since 30 Nov 2026 a layout is TRACED from picture-maker sheets, not invented by this script: the whole method is `.claude/skills/stream-everything-ps1/levels.md`. The 448 script-made layouts of 29 Nov are placeholders until their sheets exist. The plan picture itself is still drawn by code:

    python tools/level_layout.py render <layout.json> [out.png]   draw the picture
    python tools/level_layout.py check  <layout.json>             one line per problem, exit 1 if any
    python tools/level_layout.py sheet  <folder> [out.png]        contact sheet (<folder>/_sheet.png)
    python tests/level_layout_test.py                             RESULT PASS / FAIL

- `archetypes/`: one small example per layout archetype (`ARCHETYPES.md` lists them and the games in each).
- `games/<breakdown file stem>.{json,png}`: one starting-area layout of that game, a placeholder until the game's Planning phase lays out every area (see the [five phases](../../docs/PLAN_FAST_GAMES.md#the-five-phases)).
- `STATUS.md`: what is started and done, with times and the check result.

Set the [section's play-time target](../titles/PLAYTIME_TARGETS.md) before drawing its layout. The timing goes in the generation brief and the build guide.

**Originality (rule 6):** every layout is our own. It follows the breakdown's section 4 style rules (kinds of spaces,
counts, relative sizes, connections, gate and checkpoint order, pacing) and never traces or reconstructs a real map,
room order or landmark placement. What IS traced exactly is our own build sheet (`library/refs/level_<key>_ref.png` and `_top.png`); the named study sheet in `library/refs/study/` is for feel only. Labels are generic (START, GOAL, KEY A, DOOR A, CHECKPOINT, ARENA, SHOP, BOSS).
`check` fails a label holding a game-name alias (`genres.json`), a word of the game's title, or a proper name from the
breakdown's section 7.

## Grid Map Editor

Run `python tools/grid_map_editor.py` from the repository root. The editor uses Python with Tkinter and Pillow.
Choose **Sample** to open Switchyard, an original three-site layout with a gallery 3.5 m above the ground plan.
The editable sample and its exported sheet are in [grid_maps](grid_maps).

1. Enter the map dimensions and square size in metres. **Apply dimensions** creates a grid of whole square cells.
2. In **Top**, drag with **Paint** or **Erase**. Use **Cut** for a straight cut at any angle within one square. The highlight shows the area kept. Hold Shift to keep the opposite side. Use **Contour** to draw a loop around the area you want to remove. The editor closes and smooths the loop as one outline across the intersected cells. Repaint a cell to restore its full square.
3. **Add floor** creates a blank grid above the highest floor. Select an upper floor and use **Gap below** to adjust its distance from the floor underneath.
4. **Front** projects floor footprints along the width. **Side** projects them along the depth. Both show elevations in metres and use independent horizontal and vertical scales.
5. **Save** writes the editable grid-map JSON. **Export PNG** includes every floor plan and both elevation views.

Grid maps record occupied squares and trimmed polygons. They use a separate format from the engine room layouts described below.

### Edit in 2D and 3D in Ore Engine

In Ore Engine, open **F2 → Level**. To try the combined editor, choose **Load Switchyard**, wait for the level to load, then choose **Edit the game**. Use **3D**, **Top**, **Front**, or **Side** to switch views. The views share the level geometry, selected object, and undo history. **3D** returns to the previous fly-camera position.

For another game level, use **Enable grid** if needed. In **Top**, use **Paint cell** or **Erase cell** to edit 0.25 m floor tiles at the **Layer Y** setting. Select a block in any view to edit its size, height, or straight cuts in the Level panel.

To bring in saved floors and freehand contours from the desktop Grid Map Editor, expand **Import 2D grid map** and enter the JSON file path. The import replaces the current level’s grid blocks, including any block walls or ramps. Other objects stay in place. Undo restores the previous blocks.

## The JSON

Metres. x right, z towards the viewer (the engine's -z is "forward" and is drawn up), y up. `grid` is 2 m, the size of
the kit pieces (`assets/level/kit_<floor|wall|corridor|ramp|platform|track>_<skin>/`).

| Field | What |
|---|---|
| `key` | the breakdown file stem (`dark_souls`), or `archetype:<id>` |
| `title` | what the layout is; say how many more levels the breakdown lists |
| `archetype` | an id from `ARCHETYPES.md` |
| `grid`, `speed` | 2; m/s the player covers ground (4 walking, ~25 a car), used for the minutes estimate |
| `floors` | `[{"id": "f0", "y": 0, "label": "ground"}, ...]`; stacked floors are drawn as side-by-side panels |
| `rooms` | `{"id", "floor", "kind", "label", "rect": [x, z, w, d]}` (min corner and size) or `"poly": [[x, z], ...]`; corners on the grid. Kinds: room corridor area arena hub boss safe shop water track pit building |
| `links` | `{"from", "to", "kind", "at": [x, z]}`; kinds door opening corridor ramp stairs lift gap one_way warp. `"oneway": true` = from -> to only. Locks: `"key": "A".."D"`, `"flag": "<switch id>"`, `"needs": "<ability>"` |
| `points` | `{"kind", "at": [x, z], "floor"?, "label"?, "count"?, "key"?, "id"?, "gives"?, "completion"?}`; kinds start goal key switch upgrade checkpoint pickup hazard npc shop landmark boss spawn. On the 1 m half grid. A goal point with `"completion": "game_rule"` leaves completion to the record's own logic. Other goal points convert to invisible walk-through exits. |
| `zones` | `{"room", "enemies": [{"kind": "melee", "count": 4}], "label"?}`: generic enemy kinds |
| `route` | the main route: room ids in order, ending in the GOAL's room (numbered dashed line) |
| `optional` | side routes, each a list of room ids (dotted line) |
| `notes`, `mechanics`, `kit` | pacing and what is taught where; ids from `library/mechanics.json`; `{"skin", "pieces"}` |
| `banned` | extra words a label may not hold |
| `props` (v2) | things in the level: `{"kind", "type"?, "at": [x, z] (centre), "size": [w, d] (footprint m), "yaw" (deg; 0 faces -z, 90 faces -x), "h" (m: object height; platform/stairs/ramp top above the floor; gap depth, negative), "room"}`. Kinds: crate crate_stack pillar wall hazard (type spikes saw fire mine pit pendulum) pickup (health ammo coin) vendor checkpoint deco (tree rock bush barrels) platform ramp stairs gap spawn (type = enemy kind, yaw = facing). `check` fails a prop outside its room, two props overlapping, and a route room whose way in and out is cut by solid props (a platform up to 0.6 m is stepped on, a gap up to 2.5 m is jumped) |

| `edge`, room `y`, `refs` (v2) | a room's (or the whole layout's) edge: `wall` (kit walls), `drop` (a cliff, no walls; a fall respawns at the last checkpoint, the engine's fixed fall height is 8 m under y 0) or `water`; a room's `y` is its plateau height in metres (links between heights become kit ramps); drop and water rooms may have corners on the 1 m half grid. Room kind `bridge` (rails drawn and built along its long sides). `refs`: the reference pictures the layout was traced from, shown with it |

**Open air (traced):** `traced/<key>.json` is a layout traced by hand from its reference pictures (`library/refs/layout_<key>_top.png`
and `_view.png`, made by Picture Maker, our own invented level): plateau polygons, heights, edges, hand-placed props
(`"hand": true`: buildings, pad, arch, outcrops). `level_layout.py v2 traced/<key>.json games/<key>.v2.json` keeps them
and adds the generated props around them. **Open-air option:** `level_layout.py v2 games/<key>.json --open-air` turns
any rect layout into cliff-edged plateaus (corners cut to diagonals, heights rising 4 m along the route, ramps where
the height steps); sample: `crash_bandicoot.v2`.

**v2 pictures:** `python tools/level_layout.py v2 games/<key>.json` writes `games/<key>.v2.json` and `.v2.png`: each rect
room gets an outline by its kind (bending paths, arenas with rounded corners and alcoves, an eight-sided boss ring,
wandering open ground; never cut on a side shared with another room or near a link or point) and props placed by room
kind, room size and what the breakdown says the game has (crates, hazards, pickups, vendor), seeded from the key.
`tools/layout_to_level.py games/<key>.v2.json` writes `levels/<key>.v2.json` with the props as items on existing models
(`MODEL` in `tools/level_layout.py`) and the record's `layout`, `layout_picture` and `games`. Samples so far:
ratchet_and_clank, dead_space, a_short_hike.

Keys: A red, B blue, C yellow, D green, the engine's key colours (`game/level_parts.json` `colours`).

## Turning a layout into a walking-sim record (`library/prompts.json` game record)

- Each room on floor y: a floor item `{"p": [x + w/2, y - 0.25, z + d/2], "s": [w, 0.5, d]}` (or kit floor tiles every
  2 m), walls of 3 m on its edges except where a link's `at` lies.
- A link: `door` -> `{"kind": "door"}` at `at`; with `key` -> `{"kind": "locked_door", "key": "red"}`; `flag` ->
  `{"kind": "door", "flag": "<id>"}`; `lift` -> `{"kind": "lift"}`; `ramp`/`stairs` -> a kit ramp; `one_way` ->
  `{"kind": "one_way"}`.
- Points: start -> the record's `start` `[x, y + 0.1, z]`; goal -> `{"kind": "exit"}`; key -> `{"kind": "key",
  "key": "red"}`; switch -> `{"kind": "switch", "sets": "<id>"}`; hazard -> `{"kind": "hazard"}`; zone enemies ->
  `{"kind": "creature"}` items spread in the room.

## What the JSON cannot express yet

Heights inside one floor (slopes, cliffs, a climb inside an area), moving things' paths (platforms, patrols), timed or
wave pacing beyond notes, curved tracks (polygons only), and per-cell terrain kinds inside a big area.
