# Make a game by hand in Ore

## Start in Studio

Open **F2 → Game Builder → Open Game Builder** in Game engine mode. Name your game at the top. The name is a save key. Changing it to an unused name saves a copy. **Open** shows games saved from this builder. To work with older hand-authored games, use the Level and Prompts tabs described below.

### Build an ARPG encounter

1. Pick **ARPG** in **Genre**. You can also start with Adventure, Platformer, First person, Puzzle or Survival. **+ Custom** clears the global choices and lets you name your genre. Templates supply starting mechanics on Ore's Walking sim runtime. Use a new game name to save a variation.
2. Pick **Open world**, **Levels**, **Puzzle grid** or **Procedural**. Choose Rooms, Floors or Infinite for a procedural game. Choose **Levels → Build by hand** for a blank landing.
3. Drag **Monster** onto a floor. Clicking the tool and then the map also works. Set its model, count and radius on the right. Keep the circle on walkable ground. Multiple creatures spread around the drop point. Pick a group from the right dropdown or click its model with Move. Drag to relocate it.
4. Use the graph below the map or expand **Actor behaviours**. Try **Ally → Follow**, then enable **Melee**. Enemy AI and Attacking switch on, Ally and Follow switch off. Turn off Chase to keep a guard in place and turn off Roaming to stop wandering. Spells fires a ranged bolt. NPC starts friendly.
5. Switch Chase off on the monster. With it selected, drag **Trigger** onto the approach to its room. The flag marks the trigger in the editor. Select **On enter**, set the radius, check the target group and search for **Enable chase**. Click the action to add it. Play through the radius to wake the group. Enemy actions need an enemy target. Trigger enables last for the level. **Once** off repeats the event on re-entry.
6. **Open door** sets the door's named flag. Enter the same string as the door's flag. **Next level** takes a saved game key. Actions on one trigger share its target and text value. Split triggers if those values differ.

### Read the library

The checkbox beside a library name changes the game globally. Drag a name to the selected group's drop box for a local choice. Drag **Enemy AI**, **Melee**, **Spells**, **Chase** or **Roaming** to a trigger for the associated enable action. Unsupported local choices stay in the group's pending list until removed. Return to **Game & world** in the right dropdown for the global graph. Dropping a global mechanic includes its recorded requirements. Only explicit dependencies are followed. A related research ID does not establish a dependency.

Search by ID, name, description or associated research game. The default **List** scrolls through the complete library, including unverified and uncoded entries. **All** clears the search and filter. **Groups** and **Tree** retain category pages and dependencies. The selected actor appears beside its behaviours with a native model preview. Give it a name in the inspector. Renaming keeps trigger links intact. **Coded** means the catalogue records completed code or an as-built source. **Pending** in the code filter covers partial, explicitly uncoded and unverified entries. A coded row can still say **[pending]** when this project lacks a binding. Hover for code evidence and the reason. The [full code inventory](STUDIO_MECHANICS.csv) is generated with `python tools/studio_catalogue.py` after research changes.

### Queue missing mechanics

Tick a **Not coded**, **Unverified** or **Partial** mechanic in the global library to request it. A project-specific JSON override takes priority. Ticking a coded entry marked pending does not request new code. It may need game-specific content. Dragging a mechanic into the global selection uses the same queue. Dropping it on an actor or trigger only changes that placement.

With **Auto Generation** off, requests stay on disk. Turn it on to start processing. Sol works on one mechanic at a time in a separate copy of the game sources. Astra reviews the changes before compilation and judges the native check results before publication. Studio refreshes the library automatically. The normal game worker swaps at a safe moment. Use **Apply changes** if Live update is off, then **Save** to update the playable record. Unchecking a requested mechanic keeps it disabled in your game. The shared coding request remains queued.

Hover over a blocked or rejected status for the reason. **Retry job** submits another attempt. Turning Auto Generation off interrupts active generation. The queued request restarts when generation resumes. Logs and drafts are under `work/studio-mechanics/jobs`. Approved bindings live in `library/catalog/studio_approved.json`. The queue uses the signed-in Picture Maker CLI and the configured programmer and judge roles. It requires a working local Ore build and the cached CMake dependencies.

### General controls

1. Search **Mechanics** by name or ID. Use **Groups** to browse categories or **Tree** to follow prerequisites. The [core binding table](BUILDER_MECHANICS.csv) lists the 722 original entries and missing requirements. Check Dash freeze, then uncheck Dash to see the dependent choices clear. A partial tick means another choice needs that mechanic. Hover a row for requirements. A conflicting choice is held back while the newer selection is active. A pending choice is remembered but has no active preset for this game.
2. Choose **Puzzle grid** for connected grid rooms, **Open world** for streamed terrain, **Levels** for a finite course, or **Procedural** for **Infinite**, **Rooms** or **Floors**. Floors are linked by ramps. Infinite streams terrain around a starting layout. Use the same seed and settings to reproduce a layout. **Roll** picks a new seed.
3. To start from a single landing, choose **Levels → Build by hand**. Use **Paint → Floor tile** or **Wall** and click in the preview. Floor tiles snap to a two-metre grid. Use the brush list for models and interactive pieces. Place a **Start** and a **Goal**. Save another stage under a separate name and enter its saved key in **Exit** to connect the two.
4. Right-drag to orbit, middle-drag to pan and scroll to zoom. **Move** selects an object. Drag it horizontally, holding Shift for whole metres, or edit its coordinates in **Selection**. **Rotate** turns it 90 degrees. **Erase** removes it. Set a lever's `sets` field to the door's `flag` value to link them.
5. Click a generated piece, then **Pin room** and **Regenerate**. The pin keeps the unit's seed and density. Changing the room count can change its connections. Manual edits are stored separately from generation settings. An override for a missing generated piece stays dormant until its ID returns. **Undo** and **Redo** cover settings and placement changes. With **Live update** off, press **Apply changes** to preview and save.
6. **Save** writes the project and its playable record to the game library. **Play from here** saves and loads the game at its authored start. The preview renders geometry. Test gameplay, interactions, collision and controls in Play. If a separate editor has changed a saved record, use a new name to preserve both versions.

**Advanced bindings.** Right-click a mechanic to replace its preset for this project with a JSON object. For example, bind Dash freeze to `{"platformer":{"dash_freeze":0.09}}` and enable it for a 90 ms pause. **Restore default** removes the override. Supply supported game fields with their correct types. A custom binding cannot implement missing C++ code or turn a fighter-only system into a Walking sim feature. Keep geometry in the World pane.

## Work directly with game records

Each saved **game record** tells Ore which shared C++ systems to run. Changing game data needs no C++ build.

This walkthrough uses the **Walking sim** genre because it supports fixed 3D levels, platformer moves and linked interactive pieces. Other genres have their own switches. The [full mechanic tree](../library/MECHANIC_TREE.md) covers all of them.

## 1. Pick your moves

Open [movement.html](movement.html) from the local `docs` folder in a browser. Try checking **Refill crystals**, then uncheck **Dash**. The child switches go inactive, the crystal drops out of the placement list and the JSON updates. Turn Dash back on to restore your choices. **Copy JSON** copies a fragment for one record. The page runs offline and has no connection to a running game.

To read the same branch by hand, search the tree for `dash-freeze` and follow the indentation up to `dash` and `walking`. Look up each ID in [mechanics.json](../library/mechanics.json) for its prerequisites (`needs`) and setting (`toggle`). A dotted path means nested JSON. For example, `platformer.dash` goes inside the `platformer` object.

| Choice | Inside `platformer` | How to see it |
|---|---|---|
| Dash | `"dash": true` | Move and press Left Alt |
| Pause at dash start | `"dash_freeze": 0.05` | 50 ms pause. Set to `0` to remove it |
| Restore a spent dash | `"refills": true` | Place a `refill_crystal` and touch it after dashing in the air |
| Dash through a special block | `"dream_blocks": true` | Place a `dream_block` |
| Climb | `"grip": true` | Hold Z against a wall |
| Extra jump | `"jumps": 2` | Jump again before landing. Set to `1` for a single jump |

[Plat::make](../engine/game/platformer.cpp) loads [movement defaults](../game/platformer.json), applies record overrides and disables aim, freeze, refills and dream blocks when dash is off. Omit the whole `platformer` member for the ordinary Walking sim mover. An empty object still activates platformer movement. A separate top-level `air_jump` can override the jump count.

**Tree limits.** `NONE` means the catalogue gives no switch for that entry. Some features still have specific settings in code. Other entries point to numbers, arrays or objects. Check the consuming code for the expected type. Listing IDs in `mechanics` alone does not activate them. The offline page covers a subset of movement, and the tree document itself is generated.

## 2. Give the game its own record

Already have a fixed Walking sim game you own? In **F2 → Prompts**, choose **game**, select its saved name, click **Edit record**, and edit the JSON. Merge the fields inside your existing `platformer` object once. Keep the other fields, including your level. Click **Save record**, then load the saved game again.

For a fresh entry, back up [library/prompts.json](../library/prompts.json) and use a text editor while no one else is saving the library. Inside the existing top-level `"game": { ... }` object, insert the following **member** before the first game, with a comma after its closing brace. Use a unique lowercase key and the same prompt. Leave `current`, other games, rooms and streamers alone.

```json
"my movement lab": {
  "prompt": "my movement lab",
  "genre": "Walking sim",
  "player": "res://assets/actors/cadet/cadet.glb",
  "cam": {"offset": [0, 4, 6.5]},
  "mover": {"speed": 4, "accel": 30, "gravity": 22, "jump": 1, "lock": ""},
  "platformer": {"dash": true, "dash_freeze": 0.05, "jumps": 2},
  "keys": {"dash": "V"},
  "start": [0, 0.1, 0],
  "items": []
}
```

This is an empty authoring record. **Add a floor before playing.** The example binds dash to **V**. Remove that binding to use Left Alt. To use the browser output, take the `"platformer": { ... }` member inside the outer braces and merge it here. Keep `"jumps": 2` if you like the extra jump.

In this repository, plan the route, pickups, unlocks and rooms first and get [Judge's map approval](../library/titles/PRODUCTION_PLANNING_WORKFLOW.md#map-planning-order) before making playable layouts. The following steps describe how to implement your approved design.

## 3. Build your level

1. Put a supporting surface beneath the start. For example, replace the empty `items` array with the array below. This existing [stone tile](../assets/level/kit_floor_stone_fit4/kit_floor_stone_fit4.json) has a 2 × 2 m footprint and 0.2 m thickness. Its base at −0.2 puts its top at zero. Coordinates are `[x, y, z]` in metres, with Y up. `res://` starts at the project root.

   ```json
   [
     {"glb": "res://assets/level/kit_floor_stone_fit4/kit_floor_stone_fit4.glb", "p": [0, -0.2, 0]}
   ]
   ```

2. Save the file and check the syntax from the repository root with `python -m json.tool library/prompts.json > $null` in PowerShell. Fix any line and column errors before loading. Open Ore with `scripts/Start Ore Engine.cmd` if needed. Load the exact saved name from the game picker. Avoid **Refresh** when opening hand edits.
3. Press **F2 → Level → Edit the game**. Select the tile in the view or list. **Duplicate** it and move the copy two metres along one horizontal axis to meet its neighbour. Extend the floor to fit your route before testing movement. **Add where the view looks** inserts a palette item. Use **Undo** and **Redo** to correct placements.
4. Add pieces from the [palette](../game/level_parts.json). Select each piece and fill in **level piece links**. Save, then **Play from here**. Also reload from the normal start to catch spawn errors. Numpad **+** switches between human control and the auto-player.

| In the perspective editor | Control |
|---|---|
| Look and fly | Hold right mouse and move, WASD, Q/E down/up |
| Frame selection | F |
| Move selection horizontally | Arrow keys along the closest camera-aligned world axes |
| Move vertically | Page Up / Page Down |
| Change step | Default 0.1 m, Shift 1 m, Alt 0.01 m |
| Rotate | [ and ] |

### Connect objects without writing C++

| Put this in the level | Set these fields | Check |
|---|---|---|
| Key and locked door | Both `key` fields set to `red` | Approach before and after collecting the key |
| Lever and ordinary door | Lever `sets` = `gate_a`, door `flag` = `gate_a` | Walk into the lever and watch the door |
| Pressure plate and door | Plate `sets` matches door `flag` | Step off, then leave a pushable on the plate |
| Moving platform | `"to": [0, 3, 0]` in item JSON | It travels 3 m up relative to its start |
| Exit | `next` = exact second game key | Reach it and wait for the win transition |

Give pieces unique `id` values. Keep matching link names identical. A door needs adjacent walls if it must block the route. Test that the player cannot walk around it. See [pieces.h](../engine/game/pieces.h) for trigger behaviour and [world.cpp](../engine/core/world.cpp) for model collision.

## 4. Add another level

Copy your own game member under a second key such as `my movement lab 02`. Change its `prompt`, start and items. Point the first exit's `next` at that key. Clear any copied `next` links on the final stage. A missing target can replay the current stage. [Game::record_of](../engine/game/game.cpp) looks up a saved game key, so a file path here will fail.

**Optional external levels.** Studio's Level save writes to the game record in `prompts.json`. For file-based editing, move the level fields to a file such as `library/layouts/levels/lab02.json` under a top-level `level` object. The file structure is shown here with an empty list for you to fill.

```json
{"level": {"start": [0, 0.1, 0], "items": []}}
```

Add `"level_file": "res://library/layouts/levels/lab02.json"` to the second game record. Remove inline `start` and `items` after moving them. [with_level_file](../engine/game/game.cpp) only fills missing keys. Even `"items": []` hides the whole external list. If you later save from Studio, check for inline overrides before editing the file again.

## 5. Test one change at a time

From the repository root in PowerShell, with a built release, inspect resolution first. Run the longer check once the route has a goal.

```powershell
& .\engine\release\OreEngine.exe --data "$PWD" --sim where "my movement lab"
python tools/game_check.py "my movement lab" --seconds 60
```

Check the resolved prompt and level, then inspect the logs and pictures under `engine/judging/trials/`. The automated walk tests the auto-player's route. Play the level yourself too.

- **On** — with room to move, press V while walking. Expect a burst and brief pause.
- **Off** — set `dash` to `false`, save and reload. V should do nothing. Walking and the extra jump should still work. The Dash key hint can remain because [the binding](../engine/game/game.cpp) checks for a platformer mover.
- **Route** — try the gate without its key, collect it, then approach from both sides. Check the exit from a normal start and verify the second spawn.

## 6. When you need a new rule

For example, to change dash distance, first try `"dash_speed": 10, "dash_time": 0.2` inside `platformer`. That gives about 2 m during the burst before collision and carry-over. No shared default needs editing.

For genuinely new behaviour, follow a small existing feature like `dash_freeze` through the code.

1. Add an off default in [platformer.json](../game/platformer.json). In [platformer.cpp](../engine/game/platformer.cpp), use `on("your_switch")` for a flag or `num("your_setting")` for a quantity. Gate the child on its parent in `Plat::make`. Check input, simulation, drawing, hints and auto-play as applicable.
2. For an interactive item, follow the matching `kind` from [level_parts.json](../game/level_parts.json) into [climb_parts.cpp](../engine/game/units/climb_parts.cpp). A palette entry supplies data. Its runtime handler implements the effect.
3. Register the ID, `needs` and `toggle` in [mechanics.json](../library/mechanics.json). Run `python tools/mechanic_tree.py` and then `python tools/mechanic_tree.py --check`.
4. Add on and off checks alongside [platformer_checks.cpp](../engine/game/platformer_checks.cpp). Verify that disabling a parent leaves unrelated moves usable. Batch the edits, then follow the [build and test instructions](../README.md#tests-the-checks). Leave running Ore processes alone.
