"""Fit crooked tapered limbs and weathered bark to the dead tree."""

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
from model_editor_horse_saddle import replace_mesh
from model_editor_sack_cloth import tube
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_tree_dead_refined/na_tree_dead_refined.glb"
NAME = "na_tree_dead_crooked"


LIMBS = (
    (((-0.045, 0.035, 0.0), (-0.045, 0.035, 0.105), (0.045, 0.044, 0.48),
      (0.305, 0.038, 0.80), (0.420, 0.019, 1.16), (0.255, 0.020, 1.40),
      (-0.212, 0.045, 1.71), (-0.176, 0.058, 2.0), (-0.049, 0.060, 2.32),
      (-0.126, 0.078, 2.53), (-0.390, 0.091, 2.75), (-0.311, 0.118, 2.99),
      (-0.220, 0.116, 3.16)),
     (0.45, 0.356, 0.273, 0.249, 0.223, 0.205, 0.185, 0.157, 0.136, 0.103, 0.072, 0.036, 0.008)),
    (((-0.163, 0.052, 1.977), (0.190, 0.059, 2.121), (0.507, 0.112, 2.301),
      (0.773, 0.144, 2.515), (1.041, 0.130, 2.454), (1.262, 0.162, 2.644)),
     (0.152, 0.120, 0.103, 0.075, 0.045, 0.008)),
    (((0.526, 0.117, 2.295), (0.633, 0.134, 2.608), (0.629, 0.170, 2.808),
      (0.771, 0.197, 2.971), (0.978, 0.181, 3.059)),
     (0.091, 0.063, 0.048, 0.035, 0.007)),
    (((0.931, 0.145, 2.478), (1.060, 0.124, 2.338), (1.244, 0.146, 2.291)),
     (0.049, 0.029, 0.006)),
    (((-0.163, 0.046, 1.668), (-0.525, 0.011, 1.848), (-0.762, -0.074, 1.886),
      (-0.971, -0.135, 1.759), (-1.166, -0.156, 1.804)),
     (0.117, 0.092, 0.065, 0.033, 0.009)),
    (((-0.348, 0.074, 2.710), (-0.603, 0.118, 2.781), (-0.843, 0.137, 2.818),
      (-0.938, 0.164, 3.066)),
     (0.076, 0.055, 0.032, 0.006)),
    (((0.365, 0.033, 1.117), (0.633, -0.022, 1.264), (0.760, -0.075, 1.460),
      (0.958, -0.094, 1.411), (1.089, -0.101, 1.561)),
     (0.104, 0.075, 0.050, 0.028, 0.006)),
    (((0.785, -0.085, 1.451), (0.970, -0.157, 1.363), (1.074, -0.179, 1.386)),
     (0.044, 0.025, 0.006)),
)


def root_flare(points):
    for index, (x, y, z) in enumerate(points[:12]):
        flare = (1.20, 1.44, 1.02, 1.28, 1.52, 1.11)[index % 6] if index < 6 else 1.04
        points[index] = (-0.045 + (x + 0.045) * flare, 0.035 + (y - 0.035) * flare, z)


def tree_shape(obj, material):
    points, faces = [], []
    for path, radius in LIMBS:
        tube(points, faces, path, radius, (0, 1, 0))
    root_flare(points)
    replace_mesh(obj, points, faces, material)


def bark(point):
    x, y, z = point
    chunk = hash_cell(math.floor(12 * x - 3 * z), math.floor(12 * y + 2 * z), math.floor(z * 12)) - 0.5
    split = hash_cell(math.floor(x * 31 + z * 6), math.floor(y * 29 - z * 5), math.floor(z * 9)) - 0.5
    grain = hash_cell(math.floor(x * 54), math.floor(y * 53), math.floor(z * 49)) - 0.5
    shade = chunk * 0.135 + split * 0.124 + grain * 0.052
    shade += 0.030 * min(1.0, z / 2.5)
    shade -= max(0.0, 0.23 - z) * 0.16
    return (0.280 + shade, 0.223 + shade * 0.92, 0.155 + shade * 0.79, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    trunk = bpy.data.objects["trunk"]
    material = trunk.data.materials[0]
    tree_shape(trunk, material)
    bake(trunk, material, sample=bark, tile=26, image_name="Dead tree weathered bark")
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select([trunk], trunk)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [trunk.matrix_world @ vertex.co for vertex in trunk.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=len(trunk.data.polygons), variant_of=meta["path"],
                describe="Crooked branch forks, broad roots and weathered gray-brown bark")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
