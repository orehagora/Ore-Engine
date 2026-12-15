"""Fit the gateway's broad span and place the pegs on the top face."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_arch_braced import OUTLINE
from model_editor_chest_ironwork import LEVEL
from model_editor_splash_demo import select

SOURCE = LEVEL / "sg_arch_weathered/sg_arch_weathered.blend"
NAME = "sg_arch_wide_lintel"
SPAN = 1.095
BASE_TOP = 0.25


def lower(z):
    return z - 0.071 * max(0, z - BASE_TOP)


def fit_arch(parts):
    wood = parts["wood"]
    member_vertices = len(OUTLINE) * 4 + 2
    matrix, inverse = wood.matrix_world, wood.matrix_world.inverted()
    lintel = [matrix @ v.co for v in wood.data.vertices[2 * member_vertices:3 * member_vertices]]
    top = max(v.z for v in lintel)
    for name, obj in parts.items():
        matrix, inverse = obj.matrix_world, obj.matrix_world.inverted()
        for vertex in obj.data.vertices:
            x, y, z = matrix @ vertex.co
            if name == "wood" and vertex.index // member_vertices == 2:
                y *= 1.24
            if name == "fasteners" and vertex.index < 40:
                center_z = 2.082 if vertex.index < 20 else 2.094
                y, z = z - center_z - 0.042, top - 0.008 + 0.0075 * x - (y + 0.142)
            vertex.co = inverse @ Vector((SPAN * x, y, lower(z)))
        obj.data.update()


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    fit_arch(parts)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["wood"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vertex.co for obj in parts.values() for vertex in obj.data.vertices]
    size = [round(max(p[i] for p in points) - min(p[i] for p in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], describe="Wider timber gateway with a deeper lintel and two upper iron pegs")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
