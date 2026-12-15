"""Reprofile the clay jar with an open throat and two slip-painted bands."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL, connect_rings
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "c_jar_refined/c_jar_refined.glb"
NAME = "c_jar_clay"


def lathe(obj, material, profile, center_y, slices=14, close_first=False, close_last=False):
    points, faces = [], []
    for index, (z, radius) in enumerate(profile):
        if index:
            connect_rings(faces, len(points) - slices, slices)
        for i in range(slices):
            theta = -math.pi * 0.5 + math.tau * i / slices
            points.append((radius * math.cos(theta), center_y + radius * math.sin(theta), z))
    if close_first:
        faces.extend((0, i + 1, i) for i in range(1, slices - 1))
    if close_last:
        start = len(points) - slices
        faces.extend((start, start + i, start + i + 1) for i in range(1, slices - 1))
    replace_mesh(obj, points, faces, material)


def fired_clay(point):
    x, y, z = point
    grain, height = mottling(point * 0.91)
    speckle = hash_cell(math.floor(x * 54), math.floor(y * 54), math.floor(z * 57)) - 0.5
    firing = math.sin(7 * math.atan2(y - 0.023, x) + 11 * z) * 0.021
    shade = (grain - 0.5) * 0.125 + height * 0.019 + speckle * 0.042 + firing
    shade -= max(0.0, 0.42 - z) * 0.17
    return shade


def terra(point):
    x, y, z = point
    shade = fired_clay(point)
    theta = math.atan2(y - 0.023, x)
    waviness = 0.0035 * math.sin(theta * 3 + 1.1) + 0.0025 * math.sin(theta * 9)
    if abs(z - 0.574 - waviness) < 0.018 or abs(z - 0.401 + waviness) < 0.013:
        return (0.638 + shade * 0.78, 0.435 + shade * 0.70, 0.238 + shade * 0.64, 1.0)
    shade -= max(0.0, z - 0.735) * 0.54
    return (0.449 + shade, 0.224 + shade * 0.76, 0.113 + shade * 0.65, 1.0)


def rim(point):
    x, y, z = point
    shade = fired_clay(point)
    radius = math.hypot(x, y - 0.023)
    if radius < 0.207 and z < 0.881:
        depth = min(1.0, max(0.0, (0.892 - z) / 0.20))
        return (0.313 - depth * 0.18 + shade * 0.55, 0.156 - depth * 0.071 + shade * 0.40,
                0.085 - depth * 0.037 + shade * 0.33, 1.0)
    light = 0.065 if z > 0.885 else 0.0
    return (0.471 + shade + light, 0.249 + shade * 0.78 + light * 0.75,
            0.135 + shade * 0.60 + light * 0.59, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    body, mouth = parts["clay"], parts["mouth"]
    lathe(body, body.data.materials[0],
          ((0.0, 0.243), (0.065, 0.293), (0.19, 0.359), (0.36, 0.411), (0.49, 0.421),
           (0.602, 0.399), (0.693, 0.345), (0.754, 0.269), (0.787, 0.213), (0.831, 0.208)),
          0.023, close_first=True)
    lathe(mouth, mouth.data.materials[0],
          ((0.816, 0.210), (0.835, 0.248), (0.886, 0.249), (0.905, 0.234),
           (0.905, 0.194), (0.886, 0.181), (0.805, 0.169), (0.682, 0.157)),
          0.023, close_last=True)
    bake(body, body.data.materials[0], sample=terra, tile=28, image_name="Jar painted terracotta")
    bake(mouth, mouth.data.materials[0], sample=rim, tile=24, image_name="Jar interior and clay rim")
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), body)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vert.co for obj in parts.values() for vert in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Rounded terracotta jar with hollow rim and painted bands")
    meta["solid"] = [0.80, 0.90, 0.80]
    meta["parts"].update(clay="#bcbcbc", mouth="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
