"""Expose the round tree's side forks and strengthen its root flare."""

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
from model_editor_cow_face import shape_part
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_tree_round_clusters/na_tree_round_clusters.blend"
NAME = "na_tree_round_forks"


def branch_and_roots(point):
    x, y, z = point
    if z > 1.70 and abs(x) > 0.35:
        step = min(1.0, (z - 1.18) / 0.57)
        return x + math.copysign(0.34 * step, x), y - 0.16 * step, z + 0.039 * step
    if z < 0.001:
        x *= 1.22 if x > 0.55 else 0.96 if x < -0.90 else 1.04
        y *= 1.12 if y < -0.68 else 0.98
    if 0.25 < z < 0.37:
        x *= 1.065
        y *= 1.065
    return x, y, z


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    trunk = parts["trunk"]
    shape_part(trunk, branch_and_roots)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), trunk)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0, variant_of=meta["path"],
                describe="Layered crown with outward branch forks and broader buttress roots")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
