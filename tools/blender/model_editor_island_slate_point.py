"""Widen the grass shelf and blend the island's soil into a sharper stone point."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import COS, grain, world
from model_editor_cliff_turf_fringe import turf_color
from model_editor_island_rooted import mineral
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_island_rooted/na_island_rooted.blend"
NAME = "na_island_slate_point"
GROUND = ("grass_top", "grass_side", "earth", "rock")


def reshape(obj):
    matrix, inverse = obj.matrix_world, obj.matrix_world.inverted()
    for vertex in obj.data.vertices:
        x, y, z = matrix @ vertex.co
        across, depth = COS * x + 0.5 * y, 0.5 * x - COS * y
        shelf = min(1, max(0, (z - 1.13) / 0.58))
        width = 0.80 + shelf * 0.30
        behind = max(0.0, -depth - 0.10) * shelf
        across = across * width + 0.045 * math.sin(z * 5) * (1 - shelf)
        depth = depth * (0.90 + shelf * 0.17) - 0.22 * behind
        height = z + 0.18 * behind - 0.07 * z * (1 - shelf)
        vertex.co = inverse @ Vector(world((across, depth, height)))
    obj.data.update()


def weathered_mineral(point, normal):
    x, y, z = point
    across = COS * x + 0.5 * y
    depth = 0.5 * x - COS * y
    drift = across - z * 0.23
    deposit = grain(drift * 12, depth * 13, z * 10)
    seam = 1.22 + 0.17 * math.sin(drift * 7 + depth) + 0.07 * math.sin(depth * 13)
    soil = max(0, min(1, (z - seam) * 2.65 + 0.5 + deposit * 0.62))
    rock = mineral(point, normal)
    earth = mineral(point, normal, earth=True)
    granite = max(0, deposit - 0.02) * 0.14
    return (*(a * (1 - soil) + b * soil + granite for a, b in zip(rock[:3], earth[:3])), 1)


def shelf_grass(point, edge=False):
    r, g, b, alpha = turf_color(point, edge)
    x, y, z = point
    patches = grain(x * 10 + y * 2, y * 9 - x * 3, z * 9 if edge else 0)
    highlight = max(0, patches - 0.08) * 0.22
    shade = max(0, -patches - 0.06) * 0.095
    return r + highlight - shade, g + highlight * 0.83 - shade, b + highlight * 0.23, alpha


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name in GROUND:
        obj = parts[name]
        reshape(obj)
        if name in ("earth", "rock"):
            bake(obj, obj.data.materials[0], tile=23, image_name=f"Weathered island {name}",
                 face_sample=weathered_mineral)
        else:
            bake(obj, obj.data.materials[0], tile=22, image_name=f"Island shelf {name}",
                 sample=lambda point: shelf_grass(point, edge=name == "grass_side"))
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["rock"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"],
                describe="Floating island with a broad turf shelf and soil weathered into a slate point")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
