"""Refit the timber gateway with fitted knee braces and a weathered lintel."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy
import numpy as np
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_uvs
from model_editor_catalogue import image_from_pixels, texture_nodes
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import grain
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake
from model_editor_signpost_iron_pegs import capped_rings, iron
from model_editor_signpost_plank_grain import paint_wood
from model_editor_splash_demo import select

SOURCE = LEVEL / "sg_arch/sg_arch.glb"
NAME = "sg_arch_braced"
OUTLINE = ((-1, -0.82), (-0.84, -1), (0.82, -1), (1, -0.81),
           (1, 0.78), (0.84, 1), (-0.84, 1), (-1, 0.78))
MEMBERS = (
    ((-0.85, 0, 0.18), (-0.84, 0, 2.057), 0.103, 0.104),
    ((0.85, 0, 0.18), (0.854, 0, 2.057), 0.103, 0.104),
    ((-1.14, 0, 2.096), (1.14, 0, 2.113), 0.092, 0.139),
    ((-0.815, -0.008, 1.52), (-0.403, -0.010, 2.052), 0.063, 0.079),
    ((0.811, 0.008, 1.536), (0.447, 0.007, 2.058), 0.064, 0.078),
)
LANES = ((0, 48), (48, 24), (72, 24))


def member(start, end, width, depth):
    origin = Vector(start)
    axis = (Vector(end) - origin).normalized()
    cross = Vector((0, 1, 0)).cross(axis).normalized()
    normal = axis.cross(cross)
    length = (Vector(end) - origin).length
    rings = []
    for t, cut in ((0, 0.87), (0.025, 1.0), (0.975, 1.0), (1, 0.88)):
        rings.append([origin + axis * (length * t) + cross * (width * x * cut) + normal * (depth * y * cut)
                      for x, y in reversed(OUTLINE)])
    points, faces = capped_rings(rings)
    points = [Vector(point) for point in points]
    face_uvs = []
    for face in faces:
        a, b, c = (points[i] for i in face)
        direction = (b - a).cross(c - a).normalized()
        endgrain = abs(direction.dot(axis)) > 0.75
        sunlit = direction.z > 0.35
        region = 1 if endgrain else 2 if sunlit else 0
        row, height = LANES[region]
        along_cross = abs(direction.dot(normal)) > abs(direction.dot(cross))
        coords = []
        for index in face:
            delta = points[index] - origin
            if endgrain:
                u, v = 0.5 + 0.5 * delta.dot(cross) / width, 0.5 + 0.5 * delta.dot(normal) / depth
            else:
                u = delta.dot(axis) / length
                v = 0.5 + 0.5 * (delta.dot(cross) / width if along_cross else delta.dot(normal) / depth)
            coords.append(((1.5 + 93 * u) / 96, (row + 1.5 + (height - 3) * v) / 96))
        face_uvs.append(coords)
    return points, faces, face_uvs


def build_arch(parts):
    points, faces, coordinates = [], [], []
    for start, end, width, depth in MEMBERS:
        vertices, polygons, uv = member(start, end, width, depth)
        offset = len(points)
        points.extend(vertices)
        faces.extend(tuple(offset + i for i in triangle) for triangle in polygons)
        coordinates.extend(uv)
    wood = parts["wood"]
    replace_mesh(wood, points, faces, wood.data.materials[0])
    set_uvs(wood.data.uv_layers.active, {
        loop: point for face, uv in zip(wood.data.polygons, coordinates) for loop, point in zip(face.loop_indices, uv)
    })

    points, faces = [], []
    feet = parts["feet"]
    for x in (-0.85, 0.85):
        rings = [[(x + a * side, b * side, z) for a, b in reversed(OUTLINE)]
                 for z, side in ((0, 0.169), (0.031, 0.174), (0.218, 0.125), (0.253, 0.113))]
        vertices, polygons = capped_rings(rings)
        offset = len(points)
        points.extend(vertices)
        faces.extend(tuple(offset + i for i in triangle) for triangle in polygons)
    replace_mesh(feet, points, faces, feet.data.materials[0])

    fasteners = bpy.data.objects.new("fasteners", bpy.data.meshes.new("Gateway iron pegs"))
    bpy.context.scene.collection.objects.link(fasteners)
    fasteners.parent = wood.parent
    bpy.context.view_layer.update()
    points, faces = [], []
    for x, y, z in ((-0.84, -0.142, 2.082), (0.855, -0.142, 2.094),
                    (-0.724, -0.087, 1.650), (0.728, -0.071, 1.650)):
        rings = [[(x + radius * math.cos(i * math.tau / 6), y + depth,
                   z + radius * math.sin(i * math.tau / 6)) for i in range(6)]
                 for depth, radius in ((-0.010, 0.020), (0, 0.028), (0.008, 0.028))]
        vertices, polygons = capped_rings(rings)
        offset = len(points)
        points.extend(vertices)
        faces.extend(tuple(offset + i for i in triangle) for triangle in polygons)
    replace_mesh(fasteners, points, faces, wood.data.materials[0])
    parts["fasteners"] = fasteners


def wood_atlas(wood):
    pixels = np.empty((96, 96, 4), dtype=np.float32)
    for region, (start, height) in enumerate(LANES):
        for row in range(height):
            v = min(1, max(0, (row - 1) / (height - 3)))
            for col in range(96):
                u = min(1, max(0, (col - 1) / 93))
                r, g, b, alpha = paint_wood(u, v, region)
                worn = grain(u * 25, v * 26, region + 9)
                edge = max(0, 1 - min(v, 1 - v) * 7) * 0.026
                shade = worn * 0.075 + edge
                pixels[start + row, col] = (r * 0.96 + shade, g + 0.9 * shade, b + 0.55 * shade, alpha)
    atlas = image_from_pixels("Braced arch timber grain", pixels)
    for index, node in texture_nodes(wood).items():
        material = wood.data.materials[index].copy()
        wood.data.materials[index] = material
        texture = material.node_tree.nodes[node.name]
        texture.image = atlas
        texture.interpolation = "Closest"


def foot_finish(point, normal):
    fleck = grain(point.x * 31, point.y * 42, point.z * 32)
    shade = 0.11 * fleck + 0.10 * max(0, normal.z) - 0.025 * max(0, normal.x)
    return 0.228 + shade, 0.159 + 0.9 * shade, 0.103 + 0.71 * shade, 1


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    build_arch(parts)
    wood_atlas(parts["wood"])
    for name, sampler, tile in (("feet", foot_finish, 14), ("fasteners", iron, 9)):
        part = parts[name]
        bake(part, part.data.materials[0], tile=tile, image_name=f"Gateway {name}", face_sample=sampler)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["wood"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], reference="res://library/refs/signs_ref.png",
                parts={name: "#bcbcbc" for name in parts},
                describe="Wooden gateway with fitted knee braces, an overhanging timber, and dark foot blocks",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
