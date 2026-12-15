"""Paint the tree's dappled shade onto the island's upper turf."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import COS, grain
from model_editor_island_green_rim import green
from model_editor_island_rooted_turf import ROOT_CENTER
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_island_green_rim/na_island_green_rim.blend"
NAME = "na_island_turf_shade"


def shaded_turf(point):
    r, g, b, alpha = green(point)
    x, y, _ = point - ROOT_CENTER
    across, depth = COS * x + 0.5 * y, 0.5 * x - COS * y
    near_tree = ((across - 0.18) / 0.59) ** 2 + ((depth + 0.31) / 0.39) ** 2
    mottling = grain(x * 17, y * 16, 9)
    shade = min(1.0, max(0.0, (1.12 - near_tree + mottling * 0.31) * 1.65))
    sun = max(0.0, min(1.0, depth * 1.11 + 0.22 - across * 0.43))
    r = r * (0.96 - 0.42 * shade) + 0.021 * sun
    g = g * (0.90 - 0.35 * shade) + 0.012 * sun
    b = b * (0.98 - 0.19 * shade) + 0.015 * shade
    return r, max(g, r * 1.29), b, alpha


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    top = parts["grass_top"]
    bake(top, top.data.materials[0], tile=18, image_name="Island turf with dappled shade", sample=shaded_turf)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), top)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0,
                variant_of=meta["path"], describe="Rooted floating island with a green fringe and dappled turf")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
