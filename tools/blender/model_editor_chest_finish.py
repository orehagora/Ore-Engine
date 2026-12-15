"""Repaint the chest planks and iron bands while retaining the fitted hardware."""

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
from model_editor_chest_ironwork import LEVEL
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "c_chest_ironwork/c_chest_ironwork.blend"
NAME = "c_chest_finish"


def plank_coordinates(point, lid):
    x, y, z = point
    side = abs(x) > 0.485
    along = y if side else x
    cross = (z - 0.056) / 0.104
    if lid:
        cross = ((z - 0.454) / 0.104 if side
                 else math.atan2(z - 0.445, (y - 0.007) * 0.90) * 2.28)
    return side, along, cross


def wood_color(point, lid):
    x, y, z = point
    side, along, cross = plank_coordinates(point, lid)
    board = math.floor(cross)
    seam = cross - board
    wood = hash_cell(board, 31 if lid else 19, 11 if side else 7) - 0.5
    grain = hash_cell(math.floor(20 * along + 0.4 * math.sin(cross * 9)),
                      math.floor(cross * 9.5 + 0.32 * math.sin(along * 27)), board) - 0.5
    fleck = hash_cell(math.floor(x * 70), math.floor(y * 70), math.floor(z * 70)) - 0.5
    detail = wood * 0.060 + grain * 0.081 + fleck * 0.042
    if seam < 0.075:
        detail -= 0.103 * (1 - seam / 0.075)
    if seam > 0.93:
        detail += 0.030
    detail -= max(0.0, 0.32 - z) * 0.095
    return (0.480 + detail, 0.267 + detail * 0.86, 0.135 + detail * 0.70, 1.0)


def band_color(point):
    x, y, z = point
    grain, height = mottling(point * 1.27)
    detail = (grain - 0.5) * 0.092 + height * 0.017
    vertical = 0.322 < abs(x) < 0.434 and (z > 0.46 or y < -0.35)
    if vertical:
        edge = 0.044 - abs(abs(x) - 0.379)
    else:
        edge = min(abs(z - min((0.014, 0.059, 0.397, 0.448), key=lambda value: abs(value - z))), 0.020)
    detail += 0.085 * max(0.0, 1.0 - abs(edge) / 0.013)
    return (0.236 + detail, 0.214 + detail, 0.201 + detail, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name, sampler, tile in (("wood", partial(wood_color, lid=False), 64),
                                ("lid", partial(wood_color, lid=True), 56),
                                ("bands", band_color, 40)):
        obj = parts[name]
        bake(obj, obj.data.materials[0], sample=sampler, tile=tile, image_name="Chest finish " + name)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["wood"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0,
                variant_of=meta["path"], describe="Warm planks, curved lid boards and worn iron straps")
    meta["parts"].update(wood="#bcbcbc", lid="#bcbcbc", bands="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
