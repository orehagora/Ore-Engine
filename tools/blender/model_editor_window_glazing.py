"""Refinish the four-pane window with weathered timber and soft reflections."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

PROPS = Path(__file__).resolve().parents[2] / "assets/props"
SOURCE = PROPS / "fu_window_refined/fu_window_refined.glb"
NAME = "fu_window_glazing"


def timber(point):
    x, y, z = point
    horizontal = (abs(x) < 0.367 and (z < 0.091 or z > 0.910 or 0.473 < z < 0.528))
    along, across = (x, z) if horizontal else (z, x)
    grain = hash_cell(math.floor(along * 18), math.floor(across * 79 + 0.41 * math.sin(along * 29)), 18) - 0.5
    block = hash_cell(math.floor(along * 12), math.floor(across * 30), 5) - 0.5
    speckle = hash_cell(math.floor(x * 64), math.floor(y * 65), math.floor(z * 67)) - 0.5
    shade = grain * 0.075 + block * 0.090 + speckle * 0.040
    if abs(x) > 0.365 or z < 0.094 or z > 0.909:
        rebate = min(abs(abs(x) - 0.367), abs(z - 0.091), abs(z - 0.910))
        shade -= 0.065 * max(0.0, 1.0 - rebate / 0.031)
    if abs(y) < 0.029:
        shade -= 0.026
    return (0.374 + shade, 0.247 + shade * 0.87, 0.134 + shade * 0.71, 1.0)


def reflection(point):
    x, _, z = point
    u = (x - (0.032 if x > 0 else -0.367)) / 0.335
    v = (z - (0.528 if z > 0.50 else 0.091)) / 0.382
    edge = min(u, 1.0 - u, v, 1.0 - v)
    perimeter = 0.073 * max(0.0, 1.0 - edge / 0.124)
    drift = 0.045 if z > 0.50 else -0.065
    diagonal = v - u + drift + (0.037 if x > 0 else 0)
    flash = 0.087 * max(0.0, 1.0 - abs(diagonal - 0.10) / 0.18)
    flash += 0.032 * max(0.0, 1.0 - abs(diagonal + 0.29) / 0.12)
    fleck = hash_cell(math.floor(u * 28), math.floor(v * 33), 7) - 0.5
    shade = flash + fleck * 0.046 - perimeter + 0.027 * (v - 0.5)
    return (0.285 + shade, 0.392 + shade, 0.543 + shade * 0.74, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name, sample, tile in (("wood", timber, 42), ("glass", reflection, 48)):
        obj = parts[name]
        bake(obj, obj.data.materials[0], sample=sample, tile=tile, image_name="Window finish " + name)
    out = PROPS / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["wood"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/props/{NAME}/{NAME}.glb", score=0, variant_of=meta["path"],
                describe="Weathered four-pane timber window with muted blue reflections")
    meta["parts"].update(wood="#bcbcbc", glass="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
