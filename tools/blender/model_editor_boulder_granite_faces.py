"""Fit the large boulder's broad crown and broken granite faces."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import COS, grain, world
from model_editor_rock_small_chipped import chip_facets
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_rock_large/na_rock_large.glb"
NAME = "na_rock_large_granite_faces"
# Points in horizontal, camera depth, and height coordinates at the review angle.
CORNERS = (
    (-0.72, -0.32, 0.020), (-0.76, 0.42, 0.062), (-0.53, 0.60, 0.000),
    (-0.05, 0.68, 0.018), (0.34, 0.53, 0.005), (0.70, 0.36, 0.072),
    (0.90, 0.04, 0.098), (0.63, -0.59, 0.018), (0.16, -0.72, 0.021),
    (-0.98, 0.18, 0.45), (-0.78, 0.49, 0.47), (-0.54, 0.76, 0.43),
    (0.035, 0.80, 0.68), (0.43, 0.72, 0.38), (0.78, 0.53, 0.43),
    (1.00, 0.07, 0.52), (0.83, -0.44, 0.46), (-0.57, -0.76, 0.45),
    (-0.60, 0.11, 1.33), (-0.36, 0.49, 1.19), (0.055, 0.66, 1.09),
    (0.47, 0.49, 1.21), (0.78, 0.07, 1.38), (0.64, -0.43, 1.43),
    (0.30, -0.51, 1.69), (-0.19, -0.53, 1.58), (-0.53, -0.37, 1.46),
)


def stone(point, normal):
    x, y, z = point
    horizontal, depth = COS * x + 0.5 * y, 0.5 * x - COS * y
    right = COS * normal.x + 0.5 * normal.y
    face = 0.086 * max(0, normal.z) - 0.093 * max(0, right) + 0.028 * max(0, -right)
    foot = 0.132 * max(0, 1 - z / 0.68) ** 0.72
    patch = grain((horizontal - z * 0.19) * 8, depth * 9.4, z * 11)
    fleck = grain(x * 24 + z * 6, y * 25, z * 26)
    dust = grain(x * 52, y * 52, z * 51)
    glint = max(0, fleck - 0.24) * (0.090 + 0.19 * max(0, normal.z))
    shade = face - foot + 0.112 * patch + 0.098 * fleck + 0.039 * dust + glint
    mica = max(0, patch + fleck * 0.51) * 0.078
    return (0.263 + shade + mica, 0.257 + shade + 0.54 * mica,
            0.249 + shade * 0.94 - 0.30 * mica, 1)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    obj = bpy.data.objects["stone"]
    chip_facets(obj, obj.data.materials[0], [world(point) for point in CORNERS])
    bake(obj, obj.data.materials[0], tile=28, image_name="Weathered coarse granite", face_sample=stone)
    obj.data.materials[0].name = "Weathered coarse granite"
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
                variant_of=meta["path"], reference="res://library/refs/terrain_ref.png",
                describe="Tall angular granite boulder with a broad crown and darker broken foot",
                triangles=len(obj.data.polygons))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
