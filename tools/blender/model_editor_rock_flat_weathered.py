"""Refine the flat slab's height, top profile, and sunlit granite grain."""

import json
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
from model_editor_rock_flat_chipped import granite
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_rock_flat_chipped/na_rock_flat_chipped.blend"
NAME = "na_rock_flat_weathered"


def lower_slab(stone):
    matrix, inverse = stone.matrix_world, stone.matrix_world.inverted()
    for vertex in stone.data.vertices:
        x, y, z = matrix @ vertex.co
        across, depth = COS * x + 0.5 * y, 0.5 * x - COS * y
        rear = max(0, -depth)
        height = z * (0.81 + 0.07 * rear)
        vertex.co = inverse @ Vector(world((across + 0.12 * rear, depth * 1.04, height)))
    stone.data.update()


def warm_granite(point, normal):
    r, g, b, alpha = granite(point, normal)
    x, y, z = point
    across, depth = COS * x + 0.5 * y, 0.5 * x - COS * y
    facing_up = max(0, normal.z)
    stain = grain((across + depth * 0.24) * 11.5, depth * 12, z * 9)
    west = min(1, max(0, 0.42 - across + depth * 0.27))
    warm = facing_up * west * (0.052 + max(0, stain) * 0.11)
    highlight = facing_up * (0.038 + stain * 0.042)
    return (r + warm + highlight, g + warm * 0.67 + highlight,
            b + warm * 0.30 + highlight, alpha)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    obj = bpy.data.objects["stone"]
    lower_slab(obj)
    bake(obj, obj.data.materials[0], tile=23, image_name="Weathered slab with sunlit granite",
         face_sample=warm_granite)
    obj.data.materials[0].name = "Weathered slab with sunlit granite"
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select([obj], obj)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], describe="Thinner chipped stone slab with a warm granite top")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
