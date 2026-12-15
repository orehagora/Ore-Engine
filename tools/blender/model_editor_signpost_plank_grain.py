"""Map continuous plank grain onto the sign and slim the square post."""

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
from model_editor_splash_demo import select

SOURCE = LEVEL / "sg_signpost_iron_pegs/sg_signpost_iron_pegs.blend"
NAME = "sg_signpost_plank_grain"
WIDTH = 96
HEIGHT = 96
REGIONS = ((0, 48), (48, 24), (72, 24))


def paint_wood(u, v, region):
    if region == 1:
        wave = math.sin(u * 5.4 + v * 4.8) * 0.036
        lines = 0.045 * math.sin(math.tau * (u * 3.5 + 0.08 * v) + wave)
        grain_scale = (23, 24)
        base = (0.276, 0.170, 0.075)
    else:
        wave = 0.034 * math.sin(9 * u + 4 * v) + 0.012 * math.sin(17 * u - 6 * v)
        band = v + wave
        lines = 0.042 * math.sin(math.tau * (4.4 * band + 0.04 * u))
        lines += 0.022 * math.sin(math.tau * (10.8 * band - 0.13 * u))
        grain_scale = (14, 32)
        base = (0.356, 0.227, 0.105) if region == 0 else (0.405, 0.268, 0.132)
    patch = grain(u * 13, v * 14, region * 5)
    chips = grain(u * grain_scale[0], (v + wave) * grain_scale[1], 9 + region)
    fine = grain(u * 54, v * 37, 31 + region)
    shade = lines + 0.072 * patch + 0.108 * chips + 0.032 * fine
    return (base[0] + shade, base[1] + shade * 0.80, base[2] + shade * 0.55, 1)


def plank_map(board):
    pixels = np.empty((HEIGHT, WIDTH, 4), dtype=np.float32)
    for region, (start, height) in enumerate(REGIONS):
        for row in range(height):
            v = min(1, max(0, (row - 1) / (height - 3)))
            for col in range(WIDTH):
                u = min(1, max(0, (col - 1) / (WIDTH - 3)))
                pixels[start + row, col] = paint_wood(u, v, region)
    atlas = image_from_pixels("Continuous plank grain", pixels)
    for index, node in texture_nodes(board).items():
        material = board.data.materials[index].copy()
        board.data.materials[index] = material
        material.name = "Weathered horizontal grain"
        new = material.node_tree.nodes[node.name]
        new.image = atlas
        new.interpolation = "Closest"
    mesh = board.data
    points = [board.matrix_world @ vertex.co for vertex in mesh.vertices]
    low = tuple(min(point[i] for point in points) for i in range(3))
    extents = tuple(max(point[i] for point in points) - low[i] for i in range(3))
    normal_matrix = board.matrix_world.to_3x3().inverted().transposed()
    coordinates = {}
    for face in mesh.polygons:
        normal = normal_matrix @ face.normal
        primary = max(range(3), key=lambda i: abs(normal[i]))
        region, a, b = ((1, 1, 2), (0, 0, 2), (2, 0, 1))[primary]
        start, height = REGIONS[region]
        for loop, index in zip(face.loop_indices, face.vertices):
            point = points[index]
            u = (point[a] - low[a]) / extents[a]
            v = (point[b] - low[b]) / extents[b]
            coordinates[loop] = ((1.5 + u * (WIDTH - 3)) / WIDTH,
                                 (start + 1.5 + v * (height - 3)) / HEIGHT)
    set_uvs(mesh.uv_layers.active, coordinates)


def slim_post(post):
    matrix, inverse = post.matrix_world, post.matrix_world.inverted()
    for vertex in post.data.vertices:
        x, y, z = matrix @ vertex.co
        vertex.co = inverse @ Vector((x * 0.85, 0.019 + (y - 0.019) * 0.96, z - 0.014 * (z / 1.5)))
    post.data.update()


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    plank_map(parts["board"])
    slim_post(parts["post"])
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
                variant_of=meta["path"], describe="Blank signpost with continuous plank grain and two iron fasteners")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
