"""Fit a beveled waypoint pad with an inset-free red and ivory bullseye."""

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
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "sg_pad/sg_pad.glb"
NAME = "sg_pad_worn_bullseye"
SIDES = 16
HEIGHT = 0.20


def ring(radius, z, wear):
    points = []
    for i in range(SIDES):
        angle = math.tau * i / SIDES
        variation = (hash_cell(i, 61, 11) - 0.5) * wear
        points.append(((radius + variation) * math.cos(angle), (radius + variation) * math.sin(angle), z))
    return points


def band(points, faces, first, second):
    start = len(points)
    points.extend(first + second)
    for i in range(SIDES):
        j = (i + 1) % SIDES
        a, b, c, d = start + i, start + j, start + SIDES + i, start + SIDES + j
        faces.extend(((a, b, c), (b, d, c)))


def disk(points, faces, outline, z, bottom=False):
    start = len(points)
    points.extend(outline)
    center = len(points)
    points.append((0, 0, z))
    for i in range(SIDES):
        a, b = start + i, start + (i + 1) % SIDES
        faces.append((center, b, a) if bottom else (center, a, b))


def pad_geometry(parts):
    ground = ring(0.809, 0, 0.041)
    wall = ring(0.835, 0.036, 0.035)
    shoulder = ring(0.825, 0.153, 0.031)
    rim = ring(0.788, HEIGHT, 0.031)
    outer_paint = ring(0.645, HEIGHT, 0.028)
    inner_paint = ring(0.452, HEIGHT, 0.019)
    center_paint = ring(0.209, HEIGHT, 0.024)
    points, faces = [], []
    for first, second in ((ground, wall), (wall, shoulder), (shoulder, rim),
                          (rim, outer_paint), (inner_paint, center_paint)):
        band(points, faces, first, second)
    disk(points, faces, ground, 0, bottom=True)
    replace_mesh(parts["red"], points, faces, parts["red"].data.materials[0])
    points, faces = [], []
    band(points, faces, outer_paint, inner_paint)
    disk(points, faces, center_paint, HEIGHT)
    replace_mesh(parts["white"], points, faces, parts["white"].data.materials[0])


def worn_paint(point, normal, ivory=False):
    x, y, z = point
    patch = grain(x * 17 + y * 6, y * 19 - x * 4, z * 20)
    fleck = grain(x * 45, y * 45, z * 46)
    spot = grain(x * 78, y * 81, z * 72)
    shade = 0.123 * patch + 0.096 * fleck + 0.025 * spot
    shade += 0.049 * max(0, normal.z) - 0.033 * max(0, normal.x)
    scuff = max(0, patch + fleck * 0.63 - 0.28) * 0.12
    if ivory:
        return 0.569 + shade - scuff * 0.39, 0.489 + shade - scuff * 0.46, 0.363 + 0.78 * shade, 1
    side = 0.097 * max(0, min(1, 1 - z / HEIGHT))
    return (0.415 + shade - side + scuff, 0.067 + shade * 0.39 - 0.26 * side + scuff * 0.57,
            0.048 + shade * 0.28 - 0.21 * side + scuff * 0.35, 1)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    pad_geometry(parts)
    for name, obj in parts.items():
        bake(obj, obj.data.materials[0], tile=16, image_name=f"Waypoint worn {name} paint",
             face_sample=lambda point, normal: worn_paint(point, normal, name == "white"))
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["red"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], reference="res://library/refs/signs_ref.png",
                parts={name: "#bcbcbc" for name in parts},
                describe="Beveled red waypoint pad with a weathered ivory bullseye on one flat surface",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
