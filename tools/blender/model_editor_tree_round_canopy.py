"""Raise the round tree canopy and paint connected leaf and bark mottling."""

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
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import components, select

SOURCE = LEVEL / "na_tree_round_refined/na_tree_round_refined.glb"
NAME = "na_tree_round_canopy"


def lift_crown(obj):
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    bmesh.ops.remove_doubles(mesh, verts=list(mesh.verts), dist=1e-5)
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    for part in components(mesh):
        points = [world @ v.co for v in part]
        center = sum(points, Vector()) / len(points)
        tuck = 0.13 if len(part) < 20 else 0.0
        for vertex, p in zip(part, points):
            x = (p.x - center.x) * (1 + 0.55 * tuck) + center.x * (1.0 - tuck)
            y = (p.y - center.y) * (1 + 0.55 * tuck) + center.y * (1.0 - tuck)
            z = 1.325 + (p.z - 0.64) * 0.786
            vertex.co = local @ Vector((x * 0.90, y * 0.93, z))
    bmesh.ops.subdivide_edges(mesh, edges=list(mesh.edges), cuts=1, smooth=0.12, use_grid_fill=True)
    bmesh.ops.triangulate(mesh, faces=list(mesh.faces))
    mesh.to_mesh(obj.data)
    mesh.free()
    obj.data.update()


def canopy(point):
    x, y, z = point
    large, large_height = mottling(point * 0.156)
    leaf, small_height = mottling(point * 0.47)
    speckle = hash_cell(math.floor(x * 39), math.floor(y * 39), math.floor(z * 41)) - 0.5
    grain = (large - 0.5) * 0.158 + (leaf - 0.5) * 0.150 + large_height * 0.019
    grain += small_height * 0.022 + speckle * 0.038
    height = min(1.0, max(0.0, (z - 1.35) / 2.50))
    sun = max(0.0, 0.5 - 0.22 * x - 0.12 * y) * 0.042
    shade = grain + height * 0.152 + sun
    return (max(0.045, 0.122 + shade * 0.93), max(0.073, 0.208 + shade),
            max(0.024, 0.038 + shade * 0.34), 1.0)


def bark(point):
    x, y, z = point
    angle = (math.atan2(y, x) + math.pi) / math.tau
    ripples = (angle + 0.010 * math.sin(z * 9)) * 21
    slit = abs(ripples - round(ripples))
    fiber = hash_cell(math.floor(ripples * 5), math.floor(z * 11), 24) - 0.5
    broken = hash_cell(math.floor(x * 21), math.floor(y * 22), math.floor(z * 13)) - 0.5
    shade = fiber * 0.101 + broken * 0.091
    shade -= 0.088 * max(0.0, 1.0 - slit / 0.19)
    shade -= max(0.0, 0.24 - z) * 0.13
    return (0.323 + shade, 0.202 + shade * 0.80, 0.109 + shade * 0.64, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    leaf = parts["leaf"]
    lift_crown(leaf)
    for name, sample, tile in (("leaf", canopy, 18), ("trunk", bark, 36)):
        obj = parts[name]
        bake(obj, obj.data.materials[0], sample=sample, tile=tile, image_name="Round tree " + name)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), leaf)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Raised round crown, mottled foliage and split bark grain")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
