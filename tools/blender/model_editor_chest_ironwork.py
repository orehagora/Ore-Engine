"""Fit the chest's iron bands and add a beveled lock plate and rivets."""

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
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import bake
from model_editor_splash_demo import components, select

LEVEL = Path(__file__).resolve().parents[2] / "assets/level"
SOURCE = LEVEL / "c_chest_refined/c_chest_refined.glb"
NAME = "c_chest_ironwork"


def fit_bands(obj):
    welded = bmesh.new()
    welded.from_mesh(obj.data)
    bmesh.ops.remove_doubles(welded, verts=list(welded.verts), dist=1e-6)
    straps = {tuple(v.co) for piece in components(welded) if len(piece) == 14 for v in piece}
    welded.free()
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    for vertex in obj.data.vertices:
        x, y, z = world @ vertex.co
        if tuple(vertex.co) in straps:
            x = (1 if x > 0 else -1) * (0.379 + (abs(x) - 0.3135) * 0.79)
        vertex.co = local @ Vector((x, y, z))
    obj.data.update()


def connect_rings(faces, start, count):
    for i in range(count):
        a, b = start + i, start + (i + 1) % count
        faces.extend(((a, b, a + count), (a + count, b, b + count)))


def make_plate(obj, material):
    points, faces = [], []
    outline = ((-0.076, -0.10), (0.076, -0.10), (0.098, -0.078), (0.098, 0.089),
               (0.082, 0.105), (-0.082, 0.105), (-0.098, 0.089), (-0.098, -0.078))
    for y, scale in ((-0.371, 1.0), (-0.402, 1.0), (-0.409, 0.84)):
        points.extend((x * scale, y, 0.421 + z * scale) for x, z in outline)
    connect_rings(faces, 0, 8)
    connect_rings(faces, 8, 8)
    faces.extend((16, i, i + 1) for i in range(17, 23))
    replace_mesh(obj, points, faces, material)


def plate_color(point):
    x, y, z = point
    dark = (x / 0.028) ** 2 + ((z - 0.441) / 0.029) ** 2 < 1
    dark |= abs(x) < 0.013 + max(0.0, 0.432 - z) * 0.20 and 0.374 < z < 0.441
    if y < -0.407 and dark:
        return (0.079, 0.067, 0.064, 1.0)
    grain, height = mottling(point)
    detail = (grain - 0.5) * 0.103 + height * 0.021
    if -0.408 < y < -0.402:
        detail += 0.094
    elif y >= -0.402:
        detail -= 0.085
    return (0.360 + detail, 0.331 + detail, 0.306 + detail, 1.0)


def make_rivets(parent, material):
    points, faces = [], []
    front = Vector((0, -1, 0))
    along = Vector((1, 0, 0))
    up = Vector((0, 0, 1))

    def stud(center, normal, right, vertical):
        start = len(points)
        center = Vector(center)
        for depth, radius in ((0.0, 0.014), (0.009, 0.009)):
            points.extend(center + normal * depth + radius * (right * x + vertical * y)
                          for x, y in ((-1, -1), (1, -1), (1, 1), (-1, 1)))
        connect_rings(faces, start, 4)
        faces.extend(((start + 4, start + 6, start + 5), (start + 4, start + 7, start + 6)))

    for x in (-0.379, 0.379):
        for z in (0.140, 0.285):
            stud((x, -0.370, z), front, along, up)
        for y, z, outward in ((-0.338, 0.540, (0, -0.94, 0.33)),
                              (-0.236, 0.700, (0, -0.55, 0.83)),
                              (-0.044, 0.786, (0, 0, 1)), (0.195, 0.739, (0, 0.55, 0.83))):
            normal = Vector(outward).normalized()
            stud((x, y, z), normal, along, normal.cross(along))
    for x in (-0.38, -0.21, 0.21, 0.38):
        stud((x, -0.371, 0.422), front, along, up)
        stud((x, -0.371, 0.035), front, along, up)
    for side in (-1, 1):
        for y in (-0.20, 0.0, 0.20):
            for z in (0.034, 0.421):
                stud((side * 0.503, y, z), Vector((side, 0, 0)), Vector((0, side, 0)), up)
    obj = bpy.data.objects.new("rivets", bpy.data.meshes.new("Rivet setup"))
    bpy.context.scene.collection.objects.link(obj)
    obj.parent = parent
    bpy.context.view_layer.update()
    replace_mesh(obj, points, faces, material)
    bake(obj, material, sample=rivet_color, tile=8, image_name="Chest rivet iron")
    return obj


def rivet_color(point):
    grain, height = mottling(point)
    detail = (grain - 0.5) * 0.105 + height * 0.027
    return (0.415 + detail, 0.38 + detail, 0.343 + detail, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    fit_bands(parts["bands"])
    lock = parts["lock"]
    material = lock.data.materials[0]
    make_plate(lock, material)
    bake(lock, material, sample=plate_color, tile=32, image_name="Chest lock and keyhole")
    parts["rivets"] = make_rivets(lock.parent, material)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), lock)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(f.vertices) - 2 for obj in parts.values() for f in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Riveted iron bands and a beveled keyhole plate")
    meta["parts"].update(lock="#bcbcbc", rivets="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
