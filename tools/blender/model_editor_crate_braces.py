"""Widen the diagonal braces and make the crate's corner fasteners legible."""

import json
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
from model_editor_splash_demo import components, select

SOURCE = LEVEL / "c_crate_wood/c_crate_wood.blend"
NAME = "c_crate_braces"


def pieces(obj, locations):
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    bmesh.ops.remove_doubles(mesh, verts=list(mesh.verts), dist=1e-6)
    position_map = {}
    try:
        for group in components(mesh):
            if len(group) == 8:
                world = [obj.matrix_world @ vert.co for vert in group]
                for vertex, point in zip(group, locations(world)):
                    position_map[tuple(vertex.co)] = point
    finally:
        mesh.free()
    return position_map


def widen_brace(points):
    ranges = [max(v[axis] for v in points) - min(v[axis] for v in points) for axis in (0, 1)]
    across = 1 - min(range(2), key=lambda axis: ranges[axis])
    mid = sum(v.z for v in points) / len(points)
    uphill = sum(p[across] for p in points if p.z > mid) > 0
    slope = 1 if uphill else -1
    center = sum(v[across] for v in points) / len(points)
    for v in points:
        correction = 0.34 * (v.z - mid - slope * (v[across] - center))
        v[across] -= correction * slope
        v.z += correction
    return points


def widen_fastener(points):
    pivot = sum(points, Vector()) / len(points)
    ranges = [max(v[axis] for v in points) - min(v[axis] for v in points) for axis in range(3)]
    normal = min(range(3), key=lambda axis: ranges[axis])
    for v in points:
        for index in range(3):
            if index != normal:
                v[index] = pivot[index] + 1.40 * (v[index] - pivot[index])
    return points


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name, relocate, expected in (("frame", widen_brace, 64), ("fasteners", widen_fastener, 160)):
        obj = parts[name]
        positions = pieces(obj, relocate)
        assert len(positions) == expected
        local = obj.matrix_world.inverted()
        for vertex in obj.data.vertices:
            point = positions.get(tuple(vertex.co))
            if point is not None:
                vertex.co = local @ point
        obj.data.update()
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["frame"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], describe="Broader X-braces and larger iron fastener heads")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
