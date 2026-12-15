"""Hang a woven banner from fabric loops and a sagging rope."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy
import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_uvs
from model_editor_catalogue import image_from_pixels, texture_nodes
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import grain
from model_editor_horse_saddle import replace_mesh
from model_editor_sack_cloth import tube
from model_editor_sheep_wool import bake
from model_editor_signpost_iron_pegs import timber
from model_editor_splash_demo import select

SOURCE = LEVEL / "sg_banner/sg_banner.glb"
NAME = "sg_banner_hanging_loops"


def build_hanging_parts(parts):
    posts = parts["posts"]
    points = [posts.matrix_world @ v.co for v in posts.data.vertices]
    left, right = min(v.x for v in points), max(v.x for v in points)
    pole_midpoint = (left + right) * 0.5
    halves = ([v for v in points if v.x < pole_midpoint], [v for v in points if v.x >= pole_midpoint])
    axes = [(min(v.x for v in half) + max(v.x for v in half)) / 2 for half in halves]
    y = (min(v.y for v in points) + max(v.y for v in points)) / 2
    span = axes[1] - axes[0]
    height = max(v.z for v in points) - 0.135

    def rope_z(u):
        return height - 0.187 * (1 - (2 * u - 1) ** 2) + 0.027 * (u - 0.5)

    rope_points, rope_faces = [], []
    levels = [i / 12 for i in range(13)]
    cable = [(axes[0] + span * u, y, rope_z(u)) for u in levels]
    tube(rope_points, rope_faces, cable, (0.016,) * len(cable), (0, 0, 1))
    for index, x in enumerate(axes):
        radius = max(abs(v.x - x) for v in halves[index]) + 0.009
        z = rope_z(index)
        for offset in (-0.017, 0.015):
            bound = [(x + dx * radius, y + dy * radius, z + offset + 0.005 * (i % 2))
                     for i, (dx, dy) in enumerate(((-1, -1), (1, -1), (1, 1), (-1, 1)))]
            tube(rope_points, rope_faces, bound, (0.012,) * 4, (0, 0, 1), closes=True)
    rope = parts["rope"]
    replace_mesh(rope, rope_points, rope_faces, rope.data.materials[0])

    points, faces, uv = [], [], []
    columns, rows = 16, 5
    for col in range(columns + 1):
        u = col / columns
        cable_u = 0.11 + 0.78 * u
        upper = rope_z(cable_u) - 0.106
        lower = upper - 0.590 - 0.045 * math.sin(math.pi * u) + 0.021 * math.sin(u * 17.5)
        for row in range(rows + 1):
            v = row / rows
            fold = (0.019 * math.sin(16 * u + 1.3 * v) + 0.043 * math.sin(math.pi * u)) * math.sin(math.pi * (1 - v) / 2)
            points.append((axes[0] + span * cable_u + 0.014 * math.sin(v * math.pi) * (2 * u - 1),
                           y - 0.033 + fold, lower + (upper - lower) * v))
            uv.append((u, v))
    for col in range(columns):
        for row in range(rows):
            a = col * (rows + 1) + row
            b = a + rows + 1
            faces.extend(((a, b, a + 1), (b, b + 1, a + 1)))
    cloth = parts["cloth"]
    replace_mesh(cloth, points, faces, cloth.data.materials[0])
    set_uvs(cloth.data.uv_layers.active, {loop.index: uv[loop.vertex_index] for loop in cloth.data.loops})

    points, faces = [], []
    for u in (0.16, 0.50, 0.84):
        x = axes[0] + span * u
        z = rope_z(u)
        start = len(points)
        for depth, rise in ((-0.043, -0.140), (-0.042, 0.015), (-0.013, 0.030),
                            (0.018, 0.027), (0.038, 0.008), (0.017, -0.140)):
            points.extend(((x - 0.034, y + depth, z + rise), (x + 0.034, y + depth, z + rise)))
        for i in range(5):
            a = start + 2 * i
            faces.extend(((a, a + 1, a + 2), (a + 1, a + 3, a + 2)))
    loops = bpy.data.objects.new("loops", bpy.data.meshes.new("Hanging loops"))
    bpy.context.scene.collection.objects.link(loops)
    loops.parent = cloth.parent
    bpy.context.view_layer.update()
    replace_mesh(loops, points, faces, cloth.data.materials[0])
    parts["loops"] = loops


def weave(cloth):
    width, height = 96, 64
    pixels = np.empty((height, width, 4), dtype=np.float32)
    for row in range(height):
        v = row / (height - 1)
        for col in range(width):
            u = col / (width - 1)
            fleck = grain(u * 31, v * 27, 21)
            thread = grain(u * 103, v * 61, 38)
            folds = 0.066 * math.sin(u * 15 + v * 5) + 0.040 * math.sin((v + 0.15 * u * u) * 23)
            edge = max(0.0, 1 - min(v, 1 - v) / 0.067)
            tone = 0.129 * fleck + 0.062 * thread + folds - 0.076 * edge - 0.043 * v
            pixels[row, col] = (0.581 + tone, 0.465 + 0.94 * tone, 0.322 + 0.79 * tone, 1)
    atlas = image_from_pixels("Draped flax canvas", pixels)
    for index, node in texture_nodes(cloth).items():
        material = cloth.data.materials[index].copy()
        cloth.data.materials[index] = material
        material.use_backface_culling = False
        texture = material.node_tree.nodes[node.name]
        texture.image = atlas
        texture.interpolation = "Closest"
        texture.extension = "EXTEND"


def cord(point, normal):
    fleck = grain(point.x * 92 + point.z * 34, point.y * 129, point.z * 87)
    shade = 0.140 * fleck + 0.069 * normal.z
    return 0.347 + shade, 0.230 + 0.91 * shade, 0.105 + 0.68 * shade, 1


def linen_loop(point, normal):
    fleck = grain(point.x * 116, point.y * 113, point.z * 88)
    shade = 0.086 * fleck + 0.078 * normal.z
    return 0.521 + shade, 0.411 + 0.91 * shade, 0.272 + 0.68 * shade, 1


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    build_hanging_parts(parts)
    weave(parts["cloth"])
    for key, sample, tile in (("rope", cord, 8), ("loops", linen_loop, 13),
                              ("posts", lambda point, normal: timber(point, normal, post=True), 20)):
        obj = parts[key]
        bake(obj, obj.data.materials[0], tile=tile, image_name=f"Banner {key}", face_sample=sample)
    parts["loops"].data.materials[0].use_backface_culling = False
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["cloth"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], reference="res://library/refs/signs_ref.png",
                parts={name: "#bcbcbc" for name in parts},
                describe="Blank draped canvas banner with three visible hanging loops and wrapped rope",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
