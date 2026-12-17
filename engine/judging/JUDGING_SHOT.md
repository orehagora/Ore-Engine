# The judging shot: pictures of models, presets, rooms and games for judging

`OreEngine.exe --judge` writes PNG pictures drawn by the engine's own PS1 renderer, without opening a play. It runs as
`--sim` does: a scratch copy of the library (the real one is never written), the silent audio driver, hidden windows
(no focus stealing), and exits. It replaces the Godot scripts removed in stage 6 (`judge_shot.gd`, `pregen_shots.gd`,
`creature_parade.gd`, `shot_mix.gd`, `_p_shots.gd`). Code: `engine/room/judge.cpp` (inside `ore_room.exe`), the
pass-through in `engine/shell/main.cpp`.

Run from `engine/` in Git Bash. Output goes to `library/pregen/sheets/` unless `--out <file.png>` is given.

```
build/bin/RelWithDebInfo/OreEngine.exe --judge model wolf                         # front, three-quarter, side
build/bin/RelWithDebInfo/OreEngine.exe --judge side ../library/refs/x.png ore     # reference left, engine right
build/bin/RelWithDebInfo/OreEngine.exe --judge side ref.png ore --view 3q         # the engine side turned 35 degrees
build/bin/RelWithDebInfo/OreEngine.exe --judge sheet @creatures                   # contact sheet, each labelled
build/bin/RelWithDebInfo/OreEngine.exe --judge sheet wolf boar goat --cols 3 --out ../library/pregen/sheets/three.png
build/bin/RelWithDebInfo/OreEngine.exe --judge room "barn"                        # a room record from its own camera
build/bin/RelWithDebInfo/OreEngine.exe --judge room-registered scene.json --out front.png
build/bin/RelWithDebInfo/OreEngine.exe --judge game "walking simulator"           # a game record 5 s in (past its menu), HUD on
build/bin/RelWithDebInfo/OreEngine.exe --judge check                              # the test: RESULT PASS / FAIL
build/bin/RelWithDebInfo/OreEngine.exe --judge model ore --clip capoeira --at 1.2  # a body 1.2 s into any clip (default idle at 0)
```

### Registered orthographic room capture

Use a shell with the registered-capable `ore_room.exe` beside it. The explicit command requires a scene JSON and an output path.

```powershell
& $oreShell --data $dataRoot --judge room-registered $scenePath --out $pngPath
```

The scene uses the normal room environment and item records, with this camera in render-space XYZ and metres.

```json
{
  "cam": {
    "mode": "registered_raw",
    "projection": "orthographic",
    "eye": [0, 0.95, 4],
    "target": [0, 0.95, 0],
    "up": [0, 1, 0],
    "frame_px": [724, 724],
    "px_per_m": 300
  },
  "sky": "#383349",
  "ambient": "#cbcbcb",
  "sun": [-40, -35],
  "items": [{"glb": "res://assets/props/study/model.glb", "p": [0, 0, 0]}]
}
```

Use the reviewed pose and up vector directly. The Sentinel register specifies T/Y/N, so convert each vector to XYZ as `(-T, Y, N)` before submitting it. The actor-left camera becomes `eye: [4, 0.95, 0]` with the same target and up as front. The overhead camera is `eye: [0, 4, 0]`, `target: [0, 0, 0]`, `up: [0, 0, -1]`.

The output is a top-row-first RGBA PNG at the requested framebuffer dimensions. Each axis spans its frame dimension divided by pixels per metre. The target projects to the continuous frame centre and pixel `(i, j)` samples `(i + 0.5, j + 0.5)`. The depth range is 0.05 to 4000 m from the eye. Registered frames bypass vertex snapping and panel composition.

Require a zero exit code and the requested PNG dimensions before using a capture. Use a fresh output path and treat any existing image as stale on failure. The registered command fails on invalid camera fields, unsupported framebuffer dimensions or a native render error. Ordinary `--judge room` continues to use `cam.p`, `cam.look` and optional `cam.fov` for its captioned perspective preview.

Run the native calibration with `python engine/tests/judge_registered_test.py <isolated-OreEngine.exe> <new-evidence-directory>`.

## What a name can be
- a creature in `game/sandbox/creatures.json` (`wolf`, `tallerman`): its model with the tint, colours and scale the
  block sandbox gives it (rest pose; `blocky_human` is the built-in box figure);
- a model name in `assets/index.json` (`b_dress`, any prop, enemy or level piece); an `actor` is set up as a streamer
  body (idle clip, its own colours);
- a streamer preset in `library/prompts.json` (`ore`, `80s guy`), or `streamer:<any prompt>` (resolved as the streamer
  box would, keyword-built ones too);
- `room:<prompt>`, or a record file `<path>.json` (a streamer record has `actor`, a room record has `cam`);
- a picture `<path>.png` / `.jpg` already made (for `side`: compare a reference with a `--judge game` picture).

Groups for `sheet`: `@creatures` (creatures.json), `@streamers` (every preset in prompts.json), `@<index kind>`
(`@actor` = every streamer body, `@enemy`, `@critter`, `@prop`, `@level_piece`, `@pickup`).

## Fixed camera and light
The camera and the sun never move: the model turns (`--view front|3q|side|back`; yaw 0 is the model's own front, so a
model that faces away shows its back in the front panel). Grey sky `#4a4e57`, ambient `#c4c4c4`, one sun from the upper
left, a grey slab as the stand under the feet. Every model is framed to fit, so its height in metres is printed under
it: that, not its size on the page, is the scale check. A model picture is 320 x 240 (PS1 size) shown 2x
nearest-neighbour; a room 120 x 82 (the webcam) shown 4x; a sheet cell 160 x 200; a game view 276 x 191 (the TV), taken by the game's own `--sim pic` 5 s after start (the
auto-player has left the title menu), so the game's file is `game_<prompt>.png` with no caption.
A name that does not resolve, or a model that draws nothing, is drawn as a red ERROR cell and the command exits 1.

## Speed
About a second per model picture (most of it the first load of each .glb); a sheet of 126 bodies takes a few seconds.

## Samples
`engine/judging/shot_samples/`: `creatures.png` and `creatures_3q.png` (every creatures.json creature),
`enemies.png` (every `enemy` and `critter` model), `streamer_bodies.png` and `streamer_bodies_3q.png` (every `actor`),
`model_wolf.png`, `model_tallerman.png`, `side_wolf.png`, `room_barn.png`, `game_walking_simulator.png`.
