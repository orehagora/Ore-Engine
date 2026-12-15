"""Build a faceted mane that follows the horse's existing neck and brow."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy
from mathutils import Vector
from mathutils.bvhtree import BVHTree

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import ENEMIES, bake
from model_editor_splash_demo import select

SOURCE = ENEMIES / "horse_face/horse_face.blend"
NAME = "horse_mane"


def world_surface(obj):
    points = [obj.matrix_world @ vertex.co for vertex in obj.data.vertices]
    faces = [tuple(face.vertices) for face in obj.data.polygons]
    return BVHTree.FromPolygons(points, faces, all_triangles=True)


def on_surface(surface, origin, direction):
    point, _, _, _ = surface.ray_cast(origin, direction)
    if point is None:
        raise ValueError(f"Hair strand missed its surface from {origin}")
    return point


def hair(point):
    _, y, z = point
    grain, height = mottling(point)
    strands = (grain - 0.5) * 0.075 + height * 0.024 + math.sin(y * 77 + z * 12) * 0.011
    return (0.185 + strands, 0.134 + strands, 0.115 + strands, 1.0)


def assign_hair(obj, world_points, faces, material):
    local = obj.matrix_world.inverted()
    mesh = bpy.data.meshes.new(obj.name + " hair") if obj.data.vertices else obj.data
    mesh.from_pydata([local @ Vector(point) for point in world_points], [], faces)
    mesh.update()
    mesh.uv_layers.new(name="Hair UV")
    mesh.materials.append(material)
    obj.data = mesh
    bake(obj, material, sample=hair, tile=24, image_name="Horse " + obj.name + " texture")


def dress_neck(mane, neck, material):
    surface = world_surface(neck)
    points, faces = [], []
    stations = ((-1.041, 1.77), (-0.972, 1.79), (-0.894, 1.815), (-0.815, 1.82), (-0.735, 1.72),
                (-0.649, 1.64), (-0.57, 1.54), (-0.49, 1.455), (-0.407, 1.37), (-0.347, 1.33))
    fringe = (0.12, 0.22, 0.29, 0.25, 0.30, 0.25, 0.26, 0.20, 0.19, 0.09)
    for (y, crown), drop in zip(stations, fringe):
        row = []
        for side, amount in ((-1, 0.60), (1, 1.0)):
            for fraction, sweep, puff in ((1.0, 0.043, 0.033), (0.48, 0.019, 0.054)):
                yy, zz = y + sweep, crown - drop * fraction * amount
                flank, _, _, _ = surface.ray_cast((side, yy, zz), (-side, 0, 0))
                if flank is None:
                    flank, _, _, _ = surface.find_nearest((side * 0.14, yy, zz))
                row.append((flank.x + side * puff, flank.y, flank.z))
        points.extend((row[0], row[1], (0, y, crown + 0.080), row[3], row[2]))
    for i in range(len(stations) - 1):
        for j in range(4):
            a, b = i * 5 + j, (i + 1) * 5 + j
            faces.extend(((a, a + 1, b), (a + 1, b + 1, b)))
    assign_hair(mane, points, faces, material)


def add_forelock(head, material):
    surface = world_surface(head)
    points, faces = [], []
    for x, top, tip in ((-0.091, 1.915, 1.862), (-0.055, 1.949, 1.838),
                        (-0.009, 1.964, 1.852), (0.040, 1.952, 1.810), (0.087, 1.917, 1.883)):
        for z, puff in ((top, 0.024), ((top + tip) * 0.5, 0.043), (tip, 0.014)):
            front = on_surface(surface, (x, -2, z), (0, 1, 0))
            points.append((x, front.y - puff, z + puff * 0.26))
    for i in range(4):
        for j in range(2):
            a, b = i * 3 + j, (i + 1) * 3 + j
            faces.extend(((a, b, a + 1), (a + 1, b, b + 1)))
    obj = bpy.data.objects.new("forelock", bpy.data.meshes.new("Forelock hair"))
    bpy.context.scene.collection.objects.link(obj)
    obj.parent = head
    bpy.context.view_layer.update()
    assign_hair(obj, points, faces, material)
    return obj


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH" and not obj.hide_get()}
    material = parts["mane"].data.materials[0]
    dress_neck(parts["mane"], parts["neck"], material)
    parts["forelock"] = add_forelock(parts["head"], material)
    out = ENEMIES / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["head"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    triangles = sum(len(f.vertices) - 2 for obj in parts.values() for f in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/enemies/{NAME}/{NAME}.glb", score=0, triangles=triangles,
                variant_of=meta["path"], describe="Draped mane and faceted forelock")
    meta["parts"].update(mane="#bcbcbc", forelock="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
