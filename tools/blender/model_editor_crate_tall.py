"""Raise the crate and finish its perimeter frame on all four sides."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bmesh
import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL
from model_editor_cow_face import shape_part
from model_editor_crate_top import box
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "c_crate_braces/c_crate_braces.blend"
NAME = "c_crate_tall"
OUTER = 0.448
INNER = 0.319
HEIGHT_GAIN = 0.104


def take_off_planar_rails(obj):
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    world = obj.matrix_world
    rails = []
    for face in mesh.faces:
        points = [world @ vert.co for vert in face.verts]
        if (all(abs(p.x - 0.441) < 0.0009 for p in points) or
                all(abs(p.y + 0.441) < 0.0009 for p in points)):
            rails.append(face)
    assert rails
    bmesh.ops.delete(mesh, geom=rails, context="FACES")
    mesh.to_mesh(obj.data)
    mesh.free()
    obj.data.update()


def make_rails(parent, material):
    points, faces = [], []
    ranges = ((-OUTER, -INNER), (INNER, OUTER))
    for x0, x1 in ranges:
        for y0, y1 in ranges:
            box(points, faces, x0, x1, y0, y1, 0.0, 0.865)
        for z0, z1 in ((0.0, 0.103), (0.762, 0.865)):
            box(points, faces, x0, x1, -INNER, INNER, z0, z1)
            box(points, faces, -INNER, INNER, x0, x1, z0, z1)
    obj = bpy.data.objects.new("perimeter", bpy.data.meshes.new("Perimeter setup"))
    bpy.context.scene.collection.objects.link(obj)
    obj.parent = parent
    bpy.context.view_layer.update()
    replace_mesh(obj, points, faces, material)
    bake(obj, material, sample=rail_color, tile=32, image_name="Crate timber perimeter")
    return obj


def rail_color(point):
    x, y, z = point
    face_x = abs(x) > abs(y)
    u = y if face_x else x
    vertical = abs(x) >= INNER and abs(y) >= INNER
    along, across = (z, u) if vertical else (u, z)
    field = hash_cell(math.floor(along * 19), math.floor(across * 62 + 0.36 * math.sin(along * 29)), 15) - 0.5
    fleck = hash_cell(math.floor(x * 68), math.floor(y * 68), math.floor(z * 68)) - 0.5
    bevel = min(abs(abs(u) - INNER), abs(abs(u) - OUTER)) if vertical else abs(z - (0.103 if z < 0.18 else 0.762))
    shade = field * 0.102 + fleck * 0.036 + 0.041 * max(0.0, 1.0 - bevel / 0.028)
    shade -= max(0.0, 0.186 - z) * 0.37
    return (0.418 + shade, 0.271 + shade * 0.80, 0.140 + shade * 0.59, 1.0)


def taller(point):
    x, y, z = point
    rise = min(1.0, max(0.0, (z - 0.103) / (0.762 - 0.103)))
    return x, y, z + rise * HEIGHT_GAIN


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    frame = parts["frame"]
    take_off_planar_rails(frame)
    parts["perimeter"] = make_rails(frame.parent, frame.data.materials[0])
    for obj in parts.values():
        shape_part(obj, taller)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), frame)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vert.co for obj in parts.values() for vert in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Taller frame with solid rails on all sides")
    meta["solid"][1] = round(meta["solid"][1] + HEIGHT_GAIN, 4)
    meta["parts"]["perimeter"] = "#bcbcbc"
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
