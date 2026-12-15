"""Tuck the sofa's back support and lower its arm pads."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bmesh
import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_positions
from model_editor_splash_demo import components, select

PROPS = Path(__file__).resolve().parents[2] / "assets/props"
SOURCE = PROPS / "fu_sofa_tailored/fu_sofa_tailored.blend"
NAME = "fu_sofa_fit"


def fit_upholstery(obj, lower_arms=True):
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    positions = {}
    arms = 0
    backs = 0
    for group in components(mesh):
        points = [world @ v.co for v in group]
        xs = [p.x for p in points]
        if min(xs) > 0.69 or max(xs) < -0.69:
            arms += 1
            if lower_arms:
                for vertex, point in zip(group, points):
                    point.z -= 0.037 * max(0.0, min(1.0, (point.z - 0.372) / 0.272))
                    positions[vertex.index] = local @ point
        elif len(points) == 8 and abs(max(p.z for p in points) - 0.745) < 0.001:
            backs += 1
            for vertex, point in zip(group, points):
                point.x = math.copysign(0.719, point.x)
                positions[vertex.index] = local @ point
    mesh.free()
    assert arms == 4 and backs == 1
    set_positions(obj.data.vertices, positions)
    obj.data.update()


if __name__ == "__main__":
    started = perf_counter()
    support_only = sys.argv[-2:] == ["--", "support-only"]
    name = "fu_sofa_support" if support_only else NAME
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    upholstery = parts["fabric"]
    fit_upholstery(upholstery, lower_arms=not support_only)
    out = PROPS / name
    out.mkdir(exist_ok=True)
    select(parts.values(), upholstery)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{name}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{name}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    description = ("Sage sofa with a tucked back support and original arm height" if support_only
                   else "Sage sofa with lower arm caps and a concealed back support")
    meta.update(name=name, path=f"res://assets/props/{name}/{name}.glb", score=0, variant_of=meta["path"],
                describe=description)
    (out / f"{name}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
