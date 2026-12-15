"""Repaint the small rock with a legible crown, shoulders and base."""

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
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_rock_small_chipped/na_rock_small_chipped.blend"
NAME = "na_rock_small_facets"


def granite(point, normal):
    x, y, z = point
    grains = hash_cell(math.floor(x * 72 + z * 17), math.floor(y * 71), math.floor(z * 69))
    patches = hash_cell(math.floor(x * 25), math.floor(y * 27 - z * 8), math.floor(z * 25))
    shade = 0.217 + 0.146 * normal.z - 0.040 * normal.x - 0.023 * normal.y
    shade = min(0.365, max(0.126, shade))
    shade += (grains - 0.5) * 0.074 + (patches - 0.5) * 0.075
    shade += max(0.0, grains - 0.92) * 0.38
    warmth = (patches - 0.42) * 0.025
    return shade + warmth, shade - 0.003, shade - 0.012 - warmth * 0.6, 1.0


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    stone = bpy.data.objects["stone"]
    bake(stone, stone.data.materials[0], tile=30, image_name="Granite facet tones", face_sample=granite)
    stone.data.materials[0].name = "Granite facet tones"
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select([stone], stone)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0,
                variant_of=meta["path"], describe="Small granite rock with distinct facet tones and fine grain")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
