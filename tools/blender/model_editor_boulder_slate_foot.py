"""Lift the darkest stone tones while preserving the diagonal shoulder."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_boulder_split_shoulder import stone as split_granite
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import COS, grain
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_rock_large_split_shoulder/na_rock_large_split_shoulder.blend"
NAME = "na_rock_large_slate_foot"


def shaded_granite(point, normal):
    r, g, b, alpha = split_granite(point, normal)
    x, y, z = point
    horizontal = COS * x + 0.5 * y
    depth = 0.5 * x - COS * y
    foot = max(0.0, 1.0 - z / 0.64) ** 0.86
    dark = min(1.0, max(0.0, (0.24 - (r + g + b) / 3) * 4.2))
    mottling = grain((horizontal - z * 0.23) * 9, depth * 11, z * 14)
    lift = foot * (0.043 + 0.076 * dark + mottling * 0.038)
    return (max(0.032, r + lift * 0.93), max(0.033, g + lift),
            max(0.039, b + lift * 1.15), alpha)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    obj = bpy.data.objects["stone"]
    bake(obj, obj.data.materials[0], tile=26, image_name="Gray granite with a readable slate base",
         face_sample=shaded_granite)
    obj.data.materials[0].name = "Gray granite with a readable slate base"
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select([obj], obj)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0, variant_of=meta["path"],
                describe="Large granite boulder with a diagonal shoulder and cooler slate-gray base")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
