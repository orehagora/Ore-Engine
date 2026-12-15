"""Drape a quilt over the bed, soften the linen and thicken its posts."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_cow_face import shape_part
from model_editor_horse_saddle import add_strip, replace_mesh
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

PROPS = Path(__file__).resolve().parents[2] / "assets/props"
SOURCE = PROPS / "fu_bed_refined/fu_bed_refined.glb"
NAME = "fu_bed_linen"


def quilt(obj, material):
    points, faces = [], []
    cross = ((-0.512, 0.309), (-0.510, 0.401), (-0.482, 0.477), (-0.430, 0.510),
             (-0.250, 0.524), (0.0, 0.529), (0.246, 0.513), (0.436, 0.512),
             (0.487, 0.474), (0.511, 0.415), (0.512, 0.308))
    rows = []
    for y, height in ((-0.953, -0.019), (-0.885, 0.0), (-0.697, 0.012), (-0.42, -0.010),
                      (-0.16, 0.0), (0.118, 0.014), (0.316, 0.004), (0.390, 0.024), (0.434, 0.008)):
        rows.append([(x * (0.96 if y == -0.953 else 1.0), y,
                      z + height + 0.011 * math.sin(12 * y + 8 * x)) for x, z in cross])
    add_strip(points, faces, rows)
    for row in (rows[0], rows[-1]):
        add_strip(points, faces, [row, [(x, y, 0.282) for x, y, _ in row]])
    replace_mesh(obj, points, faces, material)


def fiber(point):
    x, y, z = point
    grain, height = mottling(point * 0.81)
    fleck = hash_cell(math.floor(x * 74), math.floor(y * 81), math.floor(z * 68)) - 0.5
    return (grain - 0.5) * 0.11 + height * 0.018 + fleck * 0.040


def red_quilt(point):
    x, y, z = point
    shade = fiber(point)
    crease = 0.024 * math.sin(y * 19 + x * 9) + 0.012 * math.sin(x * 28 - y * 7)
    shade += crease - max(0.0, 0.49 - z) * 0.38
    if 0.348 < y < 0.391:
        shade += 0.050
    if -0.907 < y < -0.882:
        shade -= 0.025
    return (0.45 + shade, 0.115 + shade * 0.61, 0.120 + shade * 0.58, 1.0)


def linen(point):
    x, y, z = point
    shade = fiber(point) - max(0.0, 0.44 - z) * 0.44
    if y > 0.53 and abs(x) < 0.40:
        shade += 0.028 + 0.018 * math.sin(18 * x + 7 * y)
    return (0.664 + shade, 0.653 + shade, 0.619 + shade, 1.0)


def soften_pillow(point):
    x, y, z = point
    if z > 0.50:
        return x * 0.93, 0.725 + (y - 0.725) * 0.87, z - 0.017
    return point


def thicker_posts(point):
    x, y, z = point
    if abs(x) >= 0.470 and abs(y) >= 0.939 and z not in (0.154, 0.317):
        side = 1 if x > 0 else -1
        end = 1 if y > 0 else -1
        x = side * 0.503 + (x - side * 0.503) * 1.53
        y = end * 0.970 + (y - end * 0.970) * 1.49
    return x, y, z


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    blanket = parts["blanket"]
    quilt(blanket, blanket.data.materials[0])
    shape_part(parts["sheet"], soften_pillow)
    shape_part(parts["wood"], thicker_posts)
    for name, sample, tile in (("blanket", red_quilt, 24), ("sheet", linen, 48)):
        obj = parts[name]
        bake(obj, obj.data.materials[0], sample=sample, tile=tile, image_name="Bed " + name + " fabric")
    out = PROPS / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), blanket)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vert.co for obj in parts.values() for vert in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/props/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Draped red quilt, softened pillow and heavy posts")
    meta["parts"].update(wood="#554032", blanket="#bcbcbc", sheet="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
