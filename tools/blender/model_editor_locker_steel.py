"""Refine a locker with worn steel, raised louvers and slimmer hardware."""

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
from model_editor_crate_top import box
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "c_locker_refined/c_locker_refined.glb"
NAME = "c_locker_steel"
LOUVERS = (0.323, 0.381, 0.439, 1.420, 1.478, 1.536)


def casing(obj, material):
    points, faces = [], []
    box(points, faces, -0.333, 0.315, -0.25, 0.301, 0.065, 1.842)
    for x0, x1 in ((-0.327, -0.263), (0.246, 0.31)):
        for y0, y1 in ((-0.246, -0.173), (0.224, 0.298)):
            box(points, faces, x0, x1, y0, y1, 0.0, 0.066)
    replace_mesh(obj, points, faces, material)


def make_louvers(parent, material):
    points, faces = [], []
    for z in LOUVERS:
        start = len(points)
        for x in (-0.144, 0.142):
            points.extend(((x, -0.263, z + 0.019), (x, -0.290, z + 0.005),
                           (x, -0.289, z - 0.006), (x, -0.263, z - 0.006)))
        faces.extend(tuple(start + i for i in tri) for tri in
                     ((0, 1, 2), (0, 2, 3), (4, 6, 5), (4, 7, 6), (0, 4, 1), (4, 5, 1),
                      (1, 5, 2), (5, 6, 2), (2, 6, 3), (6, 7, 3)))
    obj = bpy.data.objects.new("louvers", bpy.data.meshes.new("Louver setup"))
    bpy.context.scene.collection.objects.link(obj)
    obj.parent = parent
    bpy.context.view_layer.update()
    replace_mesh(obj, points, faces, material)
    bake(obj, material, sample=paint_louver, tile=18, image_name="Locker vent steel")
    return obj


def smaller_fittings(point):
    x, y, z = point
    if x < 0.0:
        return -0.214 + (x + 0.2785) * 0.92, -0.261 + (y + 0.258) * 1.28, 0.966 + (z - 0.99) * 0.79
    center = 0.292 if z < 1.0 else 1.688
    return 0.272 + (x - 0.3515) * 0.66, -0.249 + (y + 0.258), center + (z - center) * 0.65


def paint_steel(point):
    x, y, z = point
    fleck = hash_cell(math.floor(x * 67), math.floor(y * 68), math.floor(z * 62)) - 0.5
    grain, height = mottling(point * 0.70)
    stains = hash_cell(math.floor(x * 11), math.floor(y * 10), math.floor(z * 15))
    oxide = 0.065 * max(0.0, (stains - 0.65) / 0.35) * (0.44 + 0.56 * grain)
    shade = (grain - 0.5) * 0.076 + height * 0.013 + fleck * 0.042
    shade -= max(0.0, 0.25 - z) * 0.22
    return (0.315 + shade + oxide, 0.306 + shade - oxide * 0.31, 0.279 + shade - oxide * 0.64, 1.0)


def paint_door(point):
    x, _, z = point
    red, green, blue, alpha = paint_steel(point)
    edge = min(x + 0.297, 0.279 - x, z - 0.098, 1.803 - z)
    vent = min(abs(z - groove + 0.016) for groove in LOUVERS) < 0.015 and -0.149 < x < 0.147
    if vent or edge < 0.010:
        return (0.127, 0.117, 0.106, alpha)
    if edge < 0.025:
        return (red + 0.052, green + 0.046, blue + 0.034, alpha)
    return (red, green, blue, alpha)


def paint_louver(point):
    red, green, blue, alpha = paint_steel(point)
    bevel = 0.106 if point.y < -0.28 else 0.040
    return (red + bevel, green + bevel, blue + bevel, alpha)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    metal = parts["metal"]
    material = metal.data.materials[0]
    casing(metal, material)
    shape_part(parts["handle"], smaller_fittings)
    parts["louvers"] = make_louvers(metal.parent, material)
    for name, sample, tile in (("metal", paint_steel, 42), ("door", paint_door, 132)):
        obj = parts[name]
        bake(obj, obj.data.materials[0], sample=sample, tile=tile, image_name="Locker worn steel " + name)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["door"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vert.co for obj in parts.values() for vert in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Worn steel with inset door, raised vents and individual feet")
    meta["parts"].update(metal="#bcbcbc", door="#bcbcbc", louvers="#bcbcbc", handle="#696057")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
