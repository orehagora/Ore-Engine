"""Fit the timber desk with an offset drawer and a smaller brass pull."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import connect_rings
from model_editor_crate_top import box
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

PROPS = Path(__file__).resolve().parents[2] / "assets/props"
SOURCE = PROPS / "fu_desk_refined/fu_desk_refined.glb"
NAME = "fu_desk_drawer"
DRAWER_X = 0.274


def carcass(obj, material):
    points, faces = [], []
    box(points, faces, -0.6634, 0.6634, -0.312, 0.322, 0.660, 0.747)
    for left, right in ((-0.621, -0.545), (0.545, 0.621)):
        box(points, faces, left, right, -0.273, 0.282, 0.0, 0.661)
    box(points, faces, -0.546, 0.546, 0.223, 0.244, 0.291, 0.660)
    box(points, faces, -0.546, 0.546, -0.245, -0.215, 0.488, 0.661)
    replace_mesh(obj, points, faces, material)


def inset_drawer(parent, material):
    points, faces = [], []
    for y, width, h in ((-0.227, 0.208, 0.087), (-0.280, 0.208, 0.087),
                        (-0.284, 0.193, 0.072), (-0.273, 0.166, 0.053)):
        points.extend((DRAWER_X + x, y, 0.547 + z)
                      for x, z in ((-width, -h), (width, -h), (width, h), (-width, h)))
    for start in (0, 4, 8):
        connect_rings(faces, start, 4)
    faces.extend(((12, 13, 14), (12, 14, 15)))
    obj = bpy.data.objects.new("drawer", bpy.data.meshes.new("Desk drawer setup"))
    bpy.context.scene.collection.objects.link(obj)
    obj.parent = parent
    bpy.context.view_layer.update()
    replace_mesh(obj, points, faces, material)
    bake(obj, material, sample=drawer_wood, tile=28, image_name="Desk inset drawer wood")
    return obj


def pull(obj, material):
    points, faces = [], []
    for y, width, h in ((-0.272, 0.032, 0.025), (-0.309, 0.032, 0.025), (-0.319, 0.025, 0.019)):
        points.extend((DRAWER_X + x, y, 0.547 + z)
                      for x, z in ((-width, -h), (width, -h), (width, h), (-width, h)))
    connect_rings(faces, 0, 4)
    connect_rings(faces, 4, 4)
    faces.extend(((8, 9, 10), (8, 10, 11)))
    replace_mesh(obj, points, faces, material)


def grain(point):
    x, y, z = point
    fleck = hash_cell(math.floor(x * 58), math.floor(y * 61), math.floor(z * 66)) - 0.5
    top = z >= 0.659
    side = abs(x) > 0.543 and not top
    along, across = (z, y) if side else (x, y if top else z)
    grain = hash_cell(math.floor(along * 16), math.floor(across * 62 + math.sin(along * 31) * 0.38), 6) - 0.5
    shade = grain * 0.105 + fleck * 0.048
    if top:
        plank = max(0.0, (y + 0.313) / 0.159)
        shade += (hash_cell(math.floor(plank), 12, 3) - 0.5) * 0.073
        if z < 0.744:
            shade -= 0.065
    else:
        shade -= 0.068 + max(0.0, 0.28 - z) * 0.14
        if abs(x) < 0.543:
            shade -= 0.072
    return (0.431 + shade, 0.274 + shade * 0.83, 0.142 + shade * 0.64, 1.0)


def drawer_wood(point):
    red, green, blue, alpha = grain(point)
    border = abs(point.x - DRAWER_X) > 0.163 or abs(point.z - 0.547) > 0.051
    detail = 0.033 if border else 0.121
    return (red + detail, green + detail * 0.87, blue + detail * 0.65, alpha)


def brass(point):
    y, z = point.y, point.z
    color = 0.062 if -0.318 < y < -0.309 and z > 0.547 else -0.018
    return (0.566 + color, 0.389 + color, 0.113 + color * 0.62, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    wood, knob = parts["wood"], parts["knob"]
    material = wood.data.materials[0]
    carcass(wood, material)
    bake(wood, material, sample=grain, tile=54, image_name="Desk worn timber")
    parts["drawer"] = inset_drawer(wood.parent, material)
    pull(knob, knob.data.materials[0])
    bake(knob, knob.data.materials[0], sample=brass, tile=18, image_name="Desk brass pull")
    out = PROPS / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), wood)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vert.co for obj in parts.values() for vert in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/props/{NAME}/{NAME}.glb", size=size, score=0, triangles=triangles,
                variant_of=meta["path"], describe="Offset inset drawer, small brass pull and toned timber")
    meta["parts"].update({name: "#bcbcbc" for name in parts})
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
