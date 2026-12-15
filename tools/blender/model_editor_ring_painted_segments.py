"""Fit a red-and-ivory checkpoint hoop with beveled segments and a square stand."""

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

SOURCE = LEVEL / "sg_ring/sg_ring.glb"
NAME = "sg_ring_painted_segments"
CENTER = 1.006
PHASE = math.pi / 2 - math.pi / 10
PROFILE = ((0.066, -0.043), (0.046, -0.066), (-0.045, -0.066), (-0.066, -0.044),
           (-0.066, 0.044), (-0.046, 0.066), (0.046, 0.066), (0.066, 0.043))


def hoop_vertex(segment, index):
    angle = PHASE + math.tau * (segment % 20) / 20
    radial, depth = PROFILE[index]
    return ((0.466 + radial) * math.cos(angle), depth,
            CENTER + (0.489 + radial) * math.sin(angle))


def hoop_geometry(parts):
    geometry = {name: ([], []) for name in ("ring_red", "ring_white")}
    for segment in range(10):
        name = "ring_red" if segment % 2 == 0 else "ring_white"
        points, faces = geometry[name]
        count = len(PROFILE)
        start = len(points)
        for step in range(3):
            points.extend(hoop_vertex(segment * 2 + step, index) for index in range(count))
        for step in range(2):
            for i in range(count):
                a = start + step * count + i
                b = start + step * count + (i + 1) % count
                faces.extend(((a, a + count, b), (b, a + count, b + count)))
    for name, (points, faces) in geometry.items():
        obj = parts[name]
        replace_mesh(obj, points, faces, obj.data.materials[0])


def foot_geometry(stand):
    points, faces = [], []
    for levels in (
        ((0.0, 0.191), (0.027, 0.205), (0.162, 0.159), (0.182, 0.143)),
        ((0.139, 0.056), (0.191, 0.064), (0.439, 0.061), (0.468, 0.080), (0.481, 0.073)),
    ):
        rings = [[(x * width, y * width, z) for x, y in ((-1, 1), (1, 1), (1, -1), (-1, -1))]
                 for z, width in levels]
        vertices, polygons = capped_rings(rings)
        offset = len(points)
        points.extend(vertices)
        faces.extend(tuple(offset + i for i in triangle) for triangle in polygons)
    replace_mesh(stand, points, faces, stand.data.materials[0])


def paint(point, normal, pale=False):
    x, y, z = point
    medium = grain(x * 32, y * 44, z * 38)
    fine = grain(x * 79, y * 91, z * 79)
    angle = math.atan2((z - CENTER) / 0.489, x / 0.466)
    toward_seam = ((angle - PHASE) / (math.tau / 10)) % 1
    edge = max(0, 1 - min(toward_seam, 1 - toward_seam) / 0.13)
    wear = max(0, medium + fine * 0.63 - 0.32)
    shade = 0.107 * medium + 0.063 * fine + 0.062 * max(0, normal.z) - 0.042 * edge
    if pale:
        return 0.495 + shade + wear * 0.094, 0.449 + shade, 0.357 + shade - wear * 0.058, 1
    return 0.399 + shade + wear * 0.105, 0.058 + shade * 0.37 + wear * 0.078, 0.041 + shade * 0.28, 1


def stand_paint(point, normal):
    if point.z > 0.19:
        return timber(point, normal, post=True)
    fleck = grain(point.x * 56, point.y * 60, point.z * 65)
    shade = 0.133 * fleck + 0.128 * max(0, normal.z)
    return 0.239 + shade, 0.171 + shade * 0.91, 0.106 + shade * 0.74, 1


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    hoop_geometry(parts)
    foot_geometry(parts["stand"])
    for name, obj in parts.items():
        sample = stand_paint if name == "stand" else lambda point, normal: paint(point, normal, name == "ring_white")
        bake(obj, obj.data.materials[0], tile=16 if name == "stand" else 10, image_name=f"Checkpoint {name}",
             face_sample=sample)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["stand"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vertex.co for obj in parts.values() for vertex in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], reference="res://library/refs/signs_ref.png",
                parts={name: "#bcbcbc" for name in parts},
                describe="Segmented checkpoint ring with worn red and ivory paint and a beveled foot",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + chr(10), encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
