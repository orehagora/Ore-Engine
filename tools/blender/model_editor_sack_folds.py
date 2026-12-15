"""Soften the sack collar and turn the tie to face forward."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bmesh
import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL
from model_editor_cow_face import shape_part
from model_editor_sack_cloth import CX, CY
from model_editor_splash_demo import select

SOURCE = LEVEL / "c_sack_cloth/c_sack_cloth.blend"
NAME = "c_sack_folds"


def split_collarette(obj):
    world = obj.matrix_world
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    bmesh.ops.remove_doubles(mesh, verts=list(mesh.verts), dist=1e-6)
    collar_edges = []
    for edge in mesh.edges:
        low, high = sorted((world @ vertex.co).z for vertex in edge.verts)
        if 0.56 < low < 0.63 and high > 0.75:
            collar_edges.append(edge)
    assert collar_edges
    bmesh.ops.subdivide_edges(mesh, edges=collar_edges, cuts=1, use_grid_fill=True)
    bmesh.ops.triangulate(mesh, faces=list(mesh.faces))
    mesh.to_mesh(obj.data)
    mesh.free()
    obj.data.update()


def folds(point):
    x, y, z = point
    if z < 0.645:
        return point
    x, y = x - CX, y - CY
    angle = math.atan2(y, x)
    height = min(1.0, max(0.0, (z - 0.65) / 0.136))
    waist = 0.25 * math.sin(height * math.pi)
    lobe = 0.090 * math.sin(3 * angle + 0.4) * height
    front = max(0.0, min(1.0, -y / 0.22))
    peak = (math.sin(3 * angle + 0.9) + 0.3 * math.sin(5 * angle - 0.6)) * 0.027
    radius = 1.0 - waist + lobe
    return Vector((CX + x * radius, CY + y * radius, z + height * (peak - 0.073 * front)))


def bring_rope_forward(point):
    x, y, z = point
    x, y = x - CX, y - CY
    angle = math.radians(34)
    clearance = 1.0 + 0.085 * max(0.0, min(1.0, (0.58 - z) / 0.12))
    return (CX + clearance * (x * math.cos(angle) - y * math.sin(angle)),
            CY + clearance * (y * math.cos(angle) + x * math.sin(angle)), z)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    split_collarette(parts["sack"])
    for name in ("sack", "lining"):
        shape_part(parts[name], folds)
    shape_part(parts["rope"], bring_rope_forward)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["sack"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    vertices = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in vertices) - min(v[i] for v in vertices), 4) for i in (0, 2, 1)]
    triangles = sum(len(f.vertices) - 2 for obj in parts.values() for f in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Softer folded rim and front-facing knot")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
