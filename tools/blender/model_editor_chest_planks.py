"""Repaint the 70-point chest's boards without changing its ironwork."""

import json
import math
import sys
from functools import partial
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_finish import plank_coordinates
from model_editor_chest_ironwork import LEVEL
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "c_chest_ironwork/c_chest_ironwork.blend"
NAME = "c_chest_planks"


def board_color(point, lid):
    x, y, z = point
    side, along, cross = plank_coordinates(point, lid)
    index = math.floor(cross)
    fraction = cross - index
    board = hash_cell(index, 31 if lid else 19, 11 if side else 7) - 0.5
    grain = hash_cell(math.floor(along * 25),
                      math.floor(cross * 7.5 + 0.4 * math.sin(along * 23)), index) - 0.5
    fleck = hash_cell(math.floor(x * 61), math.floor(y * 61), math.floor(z * 61)) - 0.5
    tone = board * 0.125 + grain * 0.092 + fleck * 0.035
    # Give the joints enough width to read through the low-resolution renderer.
    tone -= 0.157 * max(0.0, 1.0 - fraction / 0.19)
    tone += 0.044 * max(0.0, (fraction - 0.84) / 0.16)
    tone -= max(0.0, 0.25 - z) * 0.12
    return (0.432 + tone, 0.235 + tone * 0.86, 0.126 + tone * 0.65, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name in ("wood", "lid"):
        obj = parts[name]
        bake(obj, obj.data.materials[0], sample=partial(board_color, lid=name == "lid"),
             tile=80 if name == "wood" else 64, image_name="Chest planks " + name)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["wood"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0,
                variant_of=meta["path"], describe="Darker planks with distinct joints and original ironwork")
    meta["parts"].update(wood="#bcbcbc", lid="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
