"""Match the small rock's sloping crown and distinct right-hand shoulder."""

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
from model_editor_rock_small_chipped import chip_facets
from model_editor_rock_small_facets import granite
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_rock_small_facets/na_rock_small_facets.blend"
NAME = "na_rock_small_shoulder"
# Horizontal and depth relative to the review view, followed by height.
PROFILE = (
    (-0.26, 0.16, 0.063), (-0.08, 0.25, 0.012), (0.045, 0.26, 0.0),
    (0.25, 0.14, 0.054), (0.30, -0.08, 0.079), (0.06, -0.22, 0.024),
    (-0.24, -0.17, 0.042), (-0.36, 0.055, 0.155), (-0.22, -0.22, 0.20),
    (-0.16, 0.13, 0.290), (0.119, 0.201, 0.315), (0.060, 0.258, 0.144),
    (0.365, 0.018, 0.206), (0.27, -0.165, 0.255), (0.15, -0.208, 0.368),
    (0.07, -0.08, 0.45), (0.235, -0.053, 0.403), (-0.065, -0.123, 0.397),
)


def directed_grain(point, normal):
    r, g, b, alpha = granite(point, normal)
    side = math.sqrt(0.75) * normal.x + 0.5 * normal.y
    lift = 0.038 * max(0.0, -side) - 0.051 * max(0.0, side)
    return r + lift, g + lift, b + lift, alpha


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    stone = bpy.data.objects["stone"]
    material = stone.data.materials[0]
    cosine = math.sqrt(0.75)
    corners = [(cosine * x + 0.5 * depth, 0.5 * x - cosine * depth, z) for x, depth, z in PROFILE]
    chip_facets(stone, material, corners)
    bake(stone, material, tile=26, image_name="Granite shoulder tones", face_sample=directed_grain)
    stone.data.materials[0].name = "Granite shoulder tones"
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select([stone], stone)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [stone.matrix_world @ vertex.co for vertex in stone.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0, size=size,
                triangles=len(stone.data.polygons), variant_of=meta["path"],
                describe="Angular granite rock with a sloped crown and shaded right shoulder")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
