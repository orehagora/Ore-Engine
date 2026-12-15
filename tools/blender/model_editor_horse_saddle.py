"""Fit a larger saddle and fuller tail to the horse's approved mane revision."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_sheep_coat import mottling
from model_editor_horse_mane import hair
from model_editor_sheep_wool import ENEMIES, bake
from model_editor_splash_demo import select

SOURCE = ENEMIES / "horse_mane/horse_mane.blend"
NAME = "horse_saddle"


def add_strip(points, faces, rows):
    start = len(points)
    width = len(rows[0])
    points.extend(point for row in rows for point in row)
    for row in range(len(rows) - 1):
        for col in range(width - 1):
            a = start + row * width + col
            b = a + width
            faces.extend(((a, a + 1, b), (a + 1, b + 1, b)))


def replace_mesh(obj, points, faces, material):
    mesh = bpy.data.meshes.new(obj.name + " fitted")
    local = obj.matrix_world.inverted()
    mesh.from_pydata([local @ Vector(point) for point in points], [], faces)
    mesh.update()
    mesh.uv_layers.new(name="Tack UV")
    mesh.materials.append(material)
    obj.data = mesh


def saddle_geometry(obj, material):
    points, faces = [], []
    drape = ((-0.420, 1.086), (-0.383, 1.163), (-0.294, 1.309), (-0.154, 1.403),
             (0, 1.434), (0.154, 1.403), (0.294, 1.309), (0.383, 1.163), (0.420, 1.086))
    add_strip(points, faces, [[(x, y, z + lift) for x, z in drape]
                             for y, lift in ((-0.302, 0.015), (-0.09, -0.008), (0.14, -0.012), (0.331, 0.0))])
    seat = ((-0.289, 1.521, 0.158), (-0.224, 1.554, 0.178), (-0.094, 1.475, 0.184),
            (0.066, 1.477, 0.184), (0.205, 1.518, 0.179), (0.285, 1.586, 0.174),
            (0.323, 1.514, 0.152))
    add_strip(points, faces, [[(-width, y, z - 0.094), (-width, y, z - 0.037), (0, y, z),
                               (width, y, z - 0.037), (width, y, z - 0.094)] for y, z, width in seat])
    loop = ((-0.378, 1.155), (-0.398, 0.975), (-0.344, 0.833), (-0.223, 0.746),
            (0, 0.715), (0.223, 0.746), (0.344, 0.833), (0.398, 0.975), (0.378, 1.155))
    add_strip(points, faces, [[(x, -0.066, z), (x, 0.054, z)] for x, z in loop])
    replace_mesh(obj, points, faces, material)


def buckle_geometry(obj, material):
    points, faces = [], []
    for side in (-1, 1):
        start = len(points)
        for y0, y1, z0, z1 in ((-0.079, 0.067, 0.924, 1.066), (-0.053, 0.041, 0.950, 1.040)):
            for y, z in ((y0, z0), (y1, z0), (y1, z1), (y0, z1)):
                points.append((side * (0.418 + (z - 0.98) * 0.11), y, z))
        for corner in range(4):
            a, b = start + corner, start + (corner + 1) % 4
            faces.extend(((a, b, a + 4), (a + 4, b, b + 4)))
    replace_mesh(obj, points, faces, material)


def tail_geometry(obj, material):
    points, faces = [], []
    sections = ((0.023, 0.923, 1.283, 0.045, 0.042), (0.015, 1.075, 1.137, 0.105, 0.065),
                (-0.002, 1.216, 0.893, 0.149, 0.081), (-0.023, 1.267, 0.625, 0.130, 0.066),
                (-0.047, 1.283, 0.421, 0.071, 0.033))
    for cx, y, z, width, depth in sections:
        ring = ((-0.6, -1), (0.6, -1), (1, 0.10), (0.55, 1), (-0.55, 1), (-1, 0.12), (-0.6, -1))
        points.extend((cx + side * width, y + back * depth, z + 0.023 * side + 0.014 * back)
                      for side, back in ring)
    for row in range(len(sections) - 1):
        for col in range(6):
            a = row * 7 + col
            b = a + 7
            faces.extend(((a, a + 1, b), (a + 1, b + 1, b)))
    last = (len(sections) - 1) * 7
    tip = len(points)
    points.append((-0.066, 1.320, 0.332))
    faces.extend((last + col, last + col + 1, tip) for col in range(6))
    replace_mesh(obj, points, faces, material)


def leather(point):
    x, y, z = point
    grain, height = mottling(point)
    detail = (grain - 0.5) * 0.092 + height * 0.019
    if z < 1.08:
        return (0.222 + detail, 0.123 + detail, 0.076 + detail, 1.0)
    if z > 1.44 and abs(x) < 0.193:
        trim = abs(x) > 0.145 or y < -0.226 or y > 0.252
        tone = (0.60, 0.367, 0.211) if trim else (0.327, 0.183, 0.116)
    else:
        trim = 0.020 < min(y + 0.302, 0.331 - y, z - 1.077) < 0.060
        tone = (0.49, 0.285, 0.159) if trim else (0.281, 0.155, 0.101)
    return tuple(channel + detail for channel in tone) + (1.0,)


def metal(point):
    _, _, z = point
    highlight = 0.14 if z > 1.035 else 0.0
    return (0.58 + highlight, 0.54 + highlight, 0.437 + highlight, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH" and not obj.hide_get()}
    for name, geometry, sample in (("saddle", saddle_geometry, leather),
                                    ("buckle", buckle_geometry, metal), ("tail", tail_geometry, hair)):
        obj = parts[name]
        material = obj.data.materials[0]
        geometry(obj, material)
        bake(obj, material, sample=sample, image_name="Horse " + name + " texture")
    out = ENEMIES / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["saddle"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    triangles = sum(len(f.vertices) - 2 for obj in parts.values() for f in obj.data.polygons)
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/enemies/{NAME}/{NAME}.glb", score=0, triangles=triangles,
                size=size, variant_of=meta["path"], describe="Fitted saddle, raised buckle and fuller tail")
    meta["parts"].update(saddle="#bcbcbc", buckle="#bcbcbc", tail="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
