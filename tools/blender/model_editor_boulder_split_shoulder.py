"""Sharpen the boulder's diagonal break and separate its lit crown from its foot."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_boulder_granite_faces import CORNERS, stone as granite
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import COS, grain, world
from model_editor_rock_small_chipped import chip_facets
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_rock_large_granite_faces/na_rock_large_granite_faces.blend"
NAME = "na_rock_large_split_shoulder"
SHOULDER = {
    2: (-0.57, 0.60, 0.0), 3: (0.03, 0.60, 0.018), 4: (0.41, 0.44, 0.005),
    11: (-0.59, 0.78, 0.42), 12: (0.06, 0.99, 0.72), 13: (0.43, 0.73, 0.39),
    14: (0.78, 0.58, 0.42), 15: (1.0, 0.11, 0.53), 19: (-0.42, 0.52, 1.22),
    20: (0.045, 0.67, 1.20), 21: (0.45, 0.53, 1.22), 24: (0.37, -0.50, 1.67),
}


def stone(point, normal):
    red, green, blue, alpha = granite(point, normal)
    x, y, z = point
    horizontal = COS * x + 0.5 * y
    depth = 0.5 * x - COS * y
    exposure = 0.072 * normal.z - 0.039 * max(0, COS * normal.x + 0.5 * normal.y)
    shadow = 0.064 * max(0, 0.55 - normal.z) * max(0, 1 - z / 0.85)
    layer = grain((horizontal + z * 0.30) * 10, depth * 13, z * 14)
    fleck = 0.037 * layer
    return (red * 0.92 + exposure - shadow + fleck + 0.021,
            green * 0.92 + exposure - shadow + fleck + 0.018,
            blue * 0.93 + exposure - 0.86 * shadow + fleck + 0.021, alpha)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    obj = bpy.data.objects["stone"]
    points = [world(SHOULDER.get(i, point)) for i, point in enumerate(CORNERS)]
    chip_facets(obj, obj.data.materials[0], points)
    bake(obj, obj.data.materials[0], tile=26, image_name="Granite crown and broken shoulder", face_sample=stone)
    obj.data.materials[0].name = "Granite crown and broken shoulder"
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
                variant_of=meta["path"], describe="Tall granite boulder with a diagonal shoulder and a shaded foot",
                triangles=len(obj.data.polygons))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
