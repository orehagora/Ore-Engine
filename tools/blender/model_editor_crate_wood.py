"""Define the crate's side boards and give its frame and top matching grain."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL
from model_editor_crate_top import OPENING, wood as top_wood
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "c_crate_top/c_crate_top.blend"
NAME = "c_crate_wood"


def side_coordinate(point):
    x, y, _ = point
    return y if abs(x) > abs(y) else x


def planks(point):
    x, y, z = point
    u = side_coordinate(point)
    along = (u + 0.39) / 0.136
    board = math.floor(along)
    fraction = along - board
    variation = (hash_cell(board, 22, 3) - 0.5) * 0.112
    grain = hash_cell(math.floor(along * 12 + 0.45 * math.sin(z * 22)),
                      math.floor(z * 25), board) - 0.5
    fleck = hash_cell(math.floor(x * 62), math.floor(y * 62), math.floor(z * 62)) - 0.5
    joint = min(fraction, 1.0 - fraction)
    shade = variation + grain * 0.061 + fleck * 0.029
    shade -= 0.137 * max(0.0, 1.0 - joint / 0.15)
    shade -= max(0.0, 0.37 - z) * 0.15
    return (0.332 + shade, 0.209 + shade * 0.76, 0.106 + shade * 0.56, 1.0)


def frame(point):
    x, y, z = point
    u = side_coordinate(point)
    if min(z, 0.865 - z) < 0.10:
        along, across = u, z
    elif abs(u) > 0.315:
        along, across = z, u
    else:
        slope = 1.0 if u * (z - 0.426) > 0 else -1.0
        along, across = z + slope * u, u - slope * (z - 0.426)
    grain = hash_cell(math.floor(along * 18),
                      math.floor(across * 73 + 0.32 * math.sin(along * 27)), 21) - 0.5
    fleck = hash_cell(math.floor(x * 64), math.floor(y * 64), math.floor(z * 64)) - 0.5
    detail = grain * 0.076 + fleck * 0.055
    detail -= max(0.0, 0.15 - z) * 0.28
    return (0.435 + detail, 0.278 + detail * 0.79, 0.137 + detail * 0.59, 1.0)


def top(point):
    x, y, z = point
    red, green, blue, alpha = top_wood(point)
    if max(abs(x), abs(y)) < OPENING + 0.001 and z >= 0.870:
        plank = (y + OPENING) * 5 / (2 * OPENING)
        fraction = plank - math.floor(plank)
        joint = min(fraction, 1.0 - fraction)
        shade = 0.16 * max(0.0, 1.0 - joint / 0.24)
        return (red - shade, green - shade * 0.72, blue - shade * 0.49, alpha)
    return (red, green, blue, alpha)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name, sampler, tile in (("wood", planks, 96), ("frame", frame, 48), ("top", top, 40)):
        obj = parts[name]
        bake(obj, obj.data.materials[0], sample=sampler, tile=tile, image_name="Crate wood " + name)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["wood"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0,
                variant_of=meta["path"], describe="Vertical side planks, contrasting braces and dark top seams")
    meta["parts"].update(wood="#bcbcbc", frame="#bcbcbc", top="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
