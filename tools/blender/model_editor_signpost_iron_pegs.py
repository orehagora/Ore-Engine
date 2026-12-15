"""Fit the blank sign's plank, square post, and projecting iron fasteners."""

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
from model_editor_splash_demo import select

SOURCE = LEVEL / "sg_signpost/sg_signpost.glb"
NAME = "sg_signpost_iron_pegs"
OUTLINE = (
    (-0.53, 0.895), (-0.12, 0.880), (0.32, 0.887), (0.535, 0.905),
    (0.615, 0.979), (0.614, 1.263), (0.573, 1.332), (0.495, 1.358),
    (0.13, 1.347), (-0.26, 1.367), (-0.511, 1.350), (-0.591, 1.269), (-0.606, 0.978),
)


def capped_rings(rings):
    count = len(rings[0])
    points = [point for ring in rings for point in ring]
    faces = []
    for layer in range(len(rings) - 1):
        for i in range(count):
            j = (i + 1) % count
            a, b = layer * count + i, layer * count + j
            faces.extend(((b, a, a + count), (b, a + count, b + count)))
    last = count * (len(rings) - 1)
    front, back = len(points), len(points) + 1
    points.extend(tuple(sum(values) / count for values in zip(*ring)) for ring in (rings[0], rings[-1]))
    for i in range(count):
        j = (i + 1) % count
        faces.extend(((front, i, j), (back, last + j, last + i)))
    return points, faces


def joinery(parts):
    outline = OUTLINE
    board = [tuple((x * scale, y, 1.12 + (z - 1.12) * (0.96 if scale < 1 else 1))
                   for x, z in outline)
             for y, scale in ((-0.148, 0.976), (-0.118, 1), (-0.043, 1.003), (-0.028, 0.980))]
    points, faces = capped_rings(board)
    obj = parts["board"]
    replace_mesh(obj, points, faces, obj.data.materials[0])

    footprint = ((-1, -0.79), (-0.80, -1), (0.80, -1), (1, -0.79),
                 (1, 0.79), (0.80, 1), (-0.80, 1), (-1, 0.79))
    post = [tuple((x * width + shift, y * width + 0.019, z + 0.006 * x * (z > 1.49))
                  for x, y in reversed(footprint))
            for z, width, shift in ((0, 0.094, -0.021), (0.045, 0.101, -0.021),
                                    (1.477, 0.094, 0.006), (1.500, 0.074, 0.006))]
    points, faces = capped_rings(post)
    obj = parts["post"]
    replace_mesh(obj, points, faces, obj.data.materials[0])


def fit_fasteners(board):
    obj = bpy.data.objects.new("fasteners", bpy.data.meshes.new("Iron peg setup"))
    bpy.context.scene.collection.objects.link(obj)
    obj.parent = board.parent
    bpy.context.view_layer.update()
    points, faces = [], []
    for x, z in ((0.004, 1.269), (-0.016, 0.985)):
        rings = [tuple((x + radius * math.cos(i * math.tau / 8 + 0.15), y,
                        z + radius * math.sin(i * math.tau / 8 + 0.15)) for i in range(8))
                 for y, radius in ((-0.178, 0.020), (-0.166, 0.028), (-0.152, 0.031), (-0.146, 0.033))]
        peg_points, peg_faces = capped_rings(rings)
        start = len(points)
        points.extend(peg_points)
        faces.extend(tuple(start + i for i in face) for face in peg_faces)
    replace_mesh(obj, points, faces, board.data.materials[0])
    return obj


def timber(point, normal, post=False):
    x, y, z = point
    along, cross = (z, x + y * 0.60) if post else (x, z + y * 0.28)
    wave = math.sin(along * 13 + cross * 27) * 0.010
    fiber = grain(cross * 132 + 132 * wave, along * 22, y * 19)
    split = grain(cross * 43 + math.sin(along * 7) * 0.89, along * 7, 13 * y)
    spot = grain(x * 23, y * 38, z * 25)
    light = 0.137 * fiber + 0.119 * split + 0.112 * spot
    light += 0.079 * max(0, normal.z) - 0.036 * max(0, normal.x) - 0.058 * max(0, normal.y)
    tone = (0.267, 0.168, 0.082) if post else (0.318, 0.200, 0.092)
    return (tone[0] + light, tone[1] + 0.85 * light, tone[2] + 0.56 * light, 1)


def iron(point, normal):
    fleck = grain(point.x * 188, point.y * 159, point.z * 183)
    light = 0.037 * fleck + 0.109 * max(0.0, normal.z) - 0.066 * max(0.0, -normal.z)
    return (0.123 + light, 0.134 + light, 0.149 + light, 1)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    joinery(parts)
    parts["fasteners"] = fit_fasteners(parts["board"])
    for name, obj in parts.items():
        sampler = iron if name == "fasteners" else lambda point, normal: timber(point, normal, name == "post")
        bake(obj, obj.data.materials[0], tile=14 if name == "fasteners" else 24, image_name=f"Sign {name}",
             face_sample=sampler)
        obj.data.materials[0].name = f"Sign {name}"
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["board"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], reference="res://library/refs/signs_ref.png",
                parts={name: "#bcbcbc" for name in parts},
                describe="Blank wooden signpost with a weathered bevel and two iron pegs",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
