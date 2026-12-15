"""Rework the race marker with tapered timber supports and a woven checker band."""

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
from model_editor_cliff_grass_lip import grain
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake
from model_editor_signpost_iron_pegs import capped_rings, timber
from model_editor_splash_demo import select

SOURCE = LEVEL / "sg_startline/sg_startline.glb"
NAME = "sg_startline_checkered_cloth"
OPTIONS = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
WIDE = "--wide" in OPTIONS
TAUT = WIDE or "--taut" in OPTIONS
FOOTPRINT = ((-0.83, -1), (-1, -0.83), (-1, 0.83), (-0.83, 1),
             (0.83, 1), (1, 0.83), (1, -0.83), (0.83, -1))
COLUMNS = 8
ROWS = 3


def supports(obj, centers):
    points, faces = [], []
    for center in centers:
        profiles = (
            ((0, 0.126), (0.022, 0.126), (0.157, 0.101), (0.177, 0.082)),
            ((0.163, 0.073), (1.897, 0.074), (1.925, 0.086),
             (1.954, 0.086), (1.980, 0.059)),
        )
        if TAUT:
            profiles = (
                ((0, 0.129), (0.024, 0.129), (0.166, 0.105), (0.184, 0.084)),
                ((0.167, 0.072), (1.901, 0.075), (1.926, 0.083),
                 (1.951, 0.083), (1.980, 0.063)),
            )
        if WIDE:
            profiles = (
                ((0, 0.145), (0.022, 0.145), (0.153, 0.117), (0.174, 0.095)),
                ((0.160, 0.077), (1.900, 0.079), (1.924, 0.084),
                 (1.951, 0.084), (1.980, 0.060)),
            )
        footprint = ((-0.94, -1), (-1, -0.94), (-1, 0.94), (-0.94, 1),
                     (0.94, 1), (1, 0.94), (1, -0.94), (0.94, -1)) if WIDE else FOOTPRINT
        for profile in profiles:
            rings = [[(center + x * radius, y * radius, height) for x, y in footprint]
                     for height, radius in profile]
            vertices, triangles = capped_rings(rings)
            offset = len(points)
            points.extend(vertices)
            faces.extend(tuple(offset + i for i in face) for face in triangles)
    replace_mesh(obj, points, faces, obj.data.materials[0])


def cloth(parts, centers):
    left, right = centers[0] + 0.068, centers[1] - 0.068
    grid = []
    for row in range(ROWS + 1):
        line = []
        for col in range(COLUMNS + 1):
            u = col / COLUMNS
            slack = math.sin(math.pi * u)
            x = left + (right - left) * u
            y = -0.032 + slack * (0.035 * math.sin(3 * math.pi * u + 0.41 * row) + 0.022)
            z = 1.447 + 0.139 * row - slack * (0.037 - 0.003 * row)
            if TAUT:
                y = -0.032 + slack * (0.008 * math.sin(2 * math.pi * u + 0.26 * row) + 0.013)
                z = 1.463 + 0.135 * row - slack * (0.012 - 0.001 * row)
            line.append((x, y, z))
        grid.append(line)
    for parity, name in enumerate(("band_white", "band_black")):
        points, faces = [], []
        for row in range(ROWS):
            for col in range(COLUMNS):
                if (row + col) % 2 != parity:
                    continue
                a = len(points)
                points.extend((grid[row][col], grid[row][col + 1],
                               grid[row + 1][col], grid[row + 1][col + 1]))
                faces.extend(((a, a + 1, a + 2), (a + 1, a + 3, a + 2)))
        obj = parts[name]
        replace_mesh(obj, points, faces, obj.data.materials[0])
        obj.data.materials[0].use_backface_culling = False


def wood_finish(point, normal):
    red, green, blue, alpha = timber(point, normal, post=True)
    if WIDE:
        x, y, z = point
        face = 0.12 * abs(normal.y) - 0.045 * abs(normal.x)
        top = 0.18 * max(0, normal.z)
        if z < 0.174:
            wear = 0.05 * grain(x * 75, y * 64, z * 35)
            shade = 0.48 * face + top + wear
            return 0.19 + shade, 0.132 + shade * 0.87, 0.078 + shade * 0.71, alpha
        fleck = 0.102 * grain(x * 61 + y * 48, y * 21, z * 12)
        shade = face + 0.62 * top + fleck
        return 0.77 * red + 0.042 + shade, 0.77 * green + 0.023 + 0.74 * shade, 0.77 * blue + 0.014 + 0.42 * shade, alpha
    if TAUT and point.z < 0.185:
        rim = max(0, normal.z) * 0.082
        return red * 0.72 + rim + 0.031, green * 0.71 + rim * 0.83 + 0.025, blue * 0.78 + rim * 0.62 + 0.024, alpha
    if TAUT:
        golden = 0.10 * grain(point.x * 32 + point.y * 21, point.y * 29, point.z * 8)
        end_grain = 0.069 * max(0, normal.z) if point.z > 1.95 else 0
        return red + 0.037 + golden + end_grain, green + 0.026 + golden * 0.80 + end_grain * 0.79, blue + 0.015 + golden * 0.52 + end_grain * 0.50, alpha
    if point.z < 0.179:
        return red * 0.63, green * 0.64, blue * 0.70, alpha
    return red + 0.067, green + 0.034, blue + 0.010, alpha


def cloth_finish(point, normal, ivory):
    x, y, z = point
    patina = grain(22 * x, 19 * y, 20 * z)
    weave = grain(166 * x, 17 * y, 198 * z)
    shade = 0.092 * patina + 0.065 * weave + 0.041 * normal.x
    if TAUT:
        shade = 0.078 * patina + 0.040 * weave + 0.024 * normal.x
        if ivory:
            return 0.645 + shade, 0.609 + shade, 0.533 + shade, 1
        return 0.100 + shade * 0.60, 0.098 + shade * 0.60, 0.091 + shade * 0.57, 1
    if ivory:
        return 0.65 + shade, 0.585 + shade, 0.466 + shade, 1
    return 0.097 + shade * 0.60, 0.091 + shade * 0.60, 0.080 + shade * 0.57, 1


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    post = parts["posts"]
    original = [post.matrix_world @ v.co for v in post.data.vertices]
    middle = (min(v.x for v in original) + max(v.x for v in original)) / 2
    centers = []
    for side in (-1, 1):
        bounds = [v.x for v in original if side * (v.x - middle) > 0]
        center = (min(bounds) + max(bounds)) / 2
        centers.append(middle + (center - middle) * 1.16 if WIDE else center)
    supports(post, centers)
    cloth(parts, centers)
    bake(post, post.data.materials[0], tile=16, face_sample=wood_finish, image_name="Marker timber")
    for name in ("band_white", "band_black"):
        obj = parts[name]
        bake(obj, obj.data.materials[0], tile=16, image_name=f"Marker cloth {name}",
             face_sample=lambda point, normal: cloth_finish(point, normal, name == "band_white"))
    name = "sg_startline_wide_timber" if WIDE else "sg_startline_taut_cloth" if TAUT else NAME
    out = LEVEL / name
    out.mkdir(exist_ok=True)
    select(parts.values(), post)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{name}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{name}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=name, path=f"res://assets/level/{name}/{name}.glb", size=size, solid=size,
                score=0, variant_of=meta["path"], reference="res://library/refs/signs_ref.png",
                parts={name: "#bcbcbc" for name in parts},
                describe="Checkered race marker with three rows of cloth on topped timber supports",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{name}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
