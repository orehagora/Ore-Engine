"""Give the floating island stronger shoulders and a low, rounded crown."""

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
from model_editor_cliff_grass_lip import COS, world
from model_editor_island_rooted import CENTER
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_island_slate_point/na_island_slate_point.blend"
NAME = "na_island_stone_shoulders"


def island_point(point):
    x, y, z = point
    across = COS * x + 0.5 * y
    depth = 0.5 * x - COS * y
    # Expand the middle of the stone, fading to zero at the turf and tip.
    height = min(1, max(0, (z - 0.28) / 1.30))
    shoulder = math.sin(math.pi * height) ** 1.35
    side = math.atan2(depth, across)
    offset = 0.28 + 0.115 * math.sin(side * 3 + z * 3) + 0.055 * math.cos(side * 5 + z)
    across = across * (1 + shoulder * offset) + shoulder * 0.045
    depth *= 1 + shoulder * (offset + 0.12)
    return world((across, depth, z + shoulder * (0.055 + 0.084 * math.cos(side * 3 + 1.3))))


def tree_point(point):
    x, y, z = point
    rx, ry, bottom = world(CENTER)
    height = max(0.0, z - bottom)
    foliage = min(1.0, max(0.0, (height - 0.38) / 0.24))
    top = min(1.0, max(0.0, (height - 0.9) / 0.49))
    width = 1 + 0.111 * foliage - 0.10 * top
    depth = 1 + 0.14 * foliage - 0.075 * top
    # Shorten the exposed trunk while keeping the top of the crown rounded.
    drop = min(0.17, height * 0.34) - top * 0.072
    return (rx + (x - rx) * width - 0.039 * foliage,
            ry + (y - ry) * depth + 0.021 * foliage, z - drop)


def move_vertices(obj, transform):
    matrix, inverse = obj.matrix_world, obj.matrix_world.inverted()
    for vertex in obj.data.vertices:
        vertex.co = inverse @ Vector(transform(matrix @ vertex.co))
    obj.data.update()


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name in ("rock", "earth"):
        move_vertices(parts[name], island_point)
    for name in ("trunk", "crown", "crown_clusters"):
        move_vertices(parts[name], tree_point)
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
                describe="Floating island with broader broken stone shoulders and a lower round canopy")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
