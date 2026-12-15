"""Give the offset-drawer desk a weathered, shaded timber finish."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_desk_drawer import DRAWER_X, PROPS
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = PROPS / "fu_desk_drawer/fu_desk_drawer.blend"
NAME = "fu_desk_finish"


def weathering(along, across, salt):
    broad = hash_cell(math.floor(along * 13), math.floor(across * 21), salt) - 0.5
    thread = hash_cell(math.floor(along * 25),
                      math.floor(across * 75 + math.sin(along * 29) * 0.6), salt + 1) - 0.5
    fine = hash_cell(math.floor(along * 54), math.floor(across * 56), salt + 2) - 0.5
    return 0.122 * broad + 0.062 * thread + 0.032 * fine


def old_timber(point):
    x, y, z = point
    if z > 0.741:
        plank = (y + 0.312) / 0.127
        row = math.floor(plank)
        shade = weathering(x, y, 15 + row) + (hash_cell(row, 14, 3) - 0.5) * 0.063
        if abs(y) < 0.294:
            joint = abs(plank - round(plank))
            shade -= 0.049 * max(0.0, 1 - joint / 0.09)
        return (0.401 + shade, 0.271 + shade * 0.84, 0.150 + shade * 0.72, 1.0)
    if z >= 0.659:
        shade = weathering(x if abs(y) > 0.29 else y, z, 22)
        shade += max(0.0, 1.0 - abs(z - 0.723) / 0.014) * 0.044
        return (0.343 + shade, 0.222 + shade * 0.85, 0.123 + shade * 0.72, 1.0)
    if abs(x) > 0.544:
        u = x if y < -0.272 else y
        shade = weathering(z, u, 31)
        shade += 0.048 if y < -0.271 else 0
        shade -= max(0.0, 0.25 - z) * 0.18
        shade -= max(0.0, z - 0.55) * 0.23
        return (0.265 + shade, 0.179 + shade * 0.86, 0.104 + shade * 0.72, 1.0)
    shade = weathering(x, z, 42) - max(0.0, z - 0.482) * 0.21
    return (0.200 + shade, 0.136 + shade * 0.86, 0.082 + shade * 0.72, 1.0)


def drawer_finish(point):
    x, y, z = point
    shade = weathering(x, z, 28)
    inset = abs(x - DRAWER_X) < 0.164 and abs(z - 0.547) < 0.051
    if inset:
        shade += 0.053
    if y < -0.279 and not inset:
        shade -= 0.043
    return (0.305 + shade, 0.206 + shade * 0.85, 0.117 + shade * 0.72, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name, sampler, tile in (("wood", old_timber, 68), ("drawer", drawer_finish, 36)):
        obj = parts[name]
        bake(obj, obj.data.materials[0], sample=sampler, tile=tile, image_name="Desk aged " + name)
    out = PROPS / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["wood"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/props/{NAME}/{NAME}.glb", score=0, variant_of=meta["path"],
                describe="Weathered tabletop boards and shaded side panels on an offset-drawer desk")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
