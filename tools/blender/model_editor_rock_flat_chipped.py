"""Fit a low granite slab with a chipped edge and a broad, uneven top."""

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
from model_editor_cliff_grass_lip import COS, grain, strip, world
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_rock_flat/na_rock_flat.glb"
NAME = "na_rock_flat_chipped"
RIM = (
    (-0.90, 0.02, 0.295), (-0.86, 0.36, 0.312), (-0.67, 0.56, 0.350),
    (-0.48, 0.57, 0.333), (-0.30, 0.69, 0.340), (0.10, 0.64, 0.350),
    (0.31, 0.57, 0.376), (0.48, 0.43, 0.377), (0.77, 0.29, 0.413),
    (0.91, 0.02, 0.420), (0.77, -0.28, 0.417), (0.51, -0.47, 0.443),
    (0.13, -0.59, 0.425), (-0.29, -0.54, 0.400), (-0.57, -0.42, 0.369),
    (-0.70, -0.22, 0.340),
)


def slab_geometry(obj):
    count = len(RIM)
    foot, bevel, bench = [], [], []
    for i, (x, y, z) in enumerate(RIM):
        variation = math.sin(i * 2.7 + 0.2)
        inset = 0.96 + 0.035 * variation
        foot.append((x * inset - 0.018, y * inset, 0))
        bevel.append((x * (1.003 + 0.009 * variation), y * 0.995, z - 0.036 - 0.016 * variation))
        bench.append((x * 0.49, y * 0.47, z + 0.008 + 0.035 * variation))
    points, faces = strip((foot, bevel, RIM))
    start = len(points)
    points.extend(world(point) for point in bench)
    points.extend((world((0.03, -0.07, 0.402)), world((0, 0, 0))))
    for i in range(count):
        j = (i + 1) % count
        a, b = 2 * count + i, 2 * count + j
        c, d = start + i, start + j
        faces.extend(((a, b, c), (b, d, c), (c, d, start + count),
                      (start + count + 1, j, i)))
    replace_mesh(obj, points, faces, obj.data.materials[0])


def granite(point, normal):
    x, y, z = point
    horizontal, depth = COS * x + 0.5 * y, 0.5 * x - COS * y
    stain = grain((horizontal + depth * 0.29) * 10, depth * 12.3, z * 17)
    chip = grain(x * 37, y * 38 + z * 9, z * 38)
    dust = grain(x * 69, y * 66, z * 68)
    clay = max(0, stain + chip * 0.31) * 0.088
    crown = max(0, normal.z) * 0.097
    side = COS * normal.x + 0.5 * normal.y
    light = 0.210 + crown - 0.039 * max(0, side) + 0.023 * max(0, -side)
    light += stain * 0.119 + chip * 0.124 + dust * 0.052 - 0.038 * max(0, 1 - z / 0.20)
    return light + clay, light - 0.004 + clay * 0.52, light - 0.013 - clay * 0.27, 1


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    obj = bpy.data.objects["stone"]
    slab_geometry(obj)
    bake(obj, obj.data.materials[0], tile=24, image_name="Chipped slate-gray granite", face_sample=granite)
    obj.data.materials[0].name = "Chipped slate-gray granite"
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
                describe="Low granite slab with a shallow uneven crown and chipped dark rim",
                triangles=len(obj.data.polygons))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
