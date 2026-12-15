"""Fit a folded red pennant with a tapered tip and capped wooden pole."""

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
from model_editor_sheep_wool import bake
from model_editor_signpost_iron_pegs import capped_rings, timber
from model_editor_splash_demo import select

SOURCE = LEVEL / "sg_flag/sg_flag.glb"
NAME = "sg_flag_woven_pennant"
# Horizontal position, depth, lower hem, and upper hem.
FOLDS = (
    (0.028, -0.000, 1.231, 1.907),
    (0.122, -0.048, 1.259, 1.888),
    (0.235, -0.080, 1.299, 1.871),
    (0.365, -0.021, 1.373, 1.845),
    (0.476, 0.056, 1.410, 1.772),
    (0.607, 0.071, 1.398, 1.735),
    (0.741, 0.027, 1.449, 1.730),
    (0.870, -0.047, 1.530, 1.760),
    (0.958, -0.067, 1.587, 1.729),
    (1.015, -0.041, 1.646, 1.682),
)


def shape_cloth(obj, pole_center):
    points, faces, uv = [], [], []
    rows = (0.0, 0.26, 0.55, 0.81, 1.0)
    width = len(rows)
    for column, (x, y, lower, upper) in enumerate(FOLDS):
        for v in rows:
            billow = 0.038 * math.sin(math.pi * v) * math.sin(column * 0.84)
            points.append((pole_center[0] + x - 0.031 * math.sin(math.pi * v) * math.sin(column * 0.4),
                           pole_center[1] + y + billow, lower + (upper - lower) * v))
            uv.append((column / (len(FOLDS) - 1), v))
    for column in range(len(FOLDS) - 1):
        for row in range(width - 1):
            a = column * width + row
            b = a + width
            faces.extend(((a, b, a + 1), (b, b + 1, a + 1)))
    replace_mesh(obj, points, faces, obj.data.materials[0])
    set_uvs(obj.data.uv_layers.active, {loop.index: uv[loop.vertex_index] for loop in obj.data.loops})


def cloth_atlas(obj):
    width, height = 96, 48
    pixels = np.empty((height, width, 4), dtype=np.float32)
    for row in range(height):
        v = row / (height - 1)
        for col in range(width):
            u = col / (width - 1)
            fold = math.sin(11.4 * u + 0.57 * math.sin(v * 3.6)) * 0.118
            fold += math.sin(19.5 * u - 0.51 * v) * 0.046
            fold -= max(0, 1 - u / 0.26) * 0.155
            fleck = grain(u * 38 + v * 4, v * 32, 9)
            weave = grain(u * 85, v * 42, 7)
            hem = max(0.0, 1 - min(v, 1 - v) / 0.044) * 0.041
            light = fold + 0.103 * fleck + 0.031 * weave - hem
            pixels[row, col] = (0.478 + light, 0.051 + light * 0.14, 0.028 + light * 0.080, 1.0)
    atlas = image_from_pixels("Folded red cloth and stitched hem", pixels)
    for index, node in texture_nodes(obj).items():
        material = obj.data.materials[index].copy()
        obj.data.materials[index] = material
        material.use_backface_culling = False
        texture = material.node_tree.nodes[node.name]
        texture.image = atlas
        texture.interpolation = "Closest"
        texture.extension = "EXTEND"


def finial(pole, pole_center):
    obj = bpy.data.objects.new("finial", bpy.data.meshes.new("Pennant finial"))
    bpy.context.scene.collection.objects.link(obj)
    obj.parent = pole.parent
    bpy.context.view_layer.update()
    rings = [
        [(pole_center[0] + radius * math.cos(i * math.tau / 6),
          pole_center[1] + radius * math.sin(i * math.tau / 6), z) for i in range(5, -1, -1)]
        for z, radius in ((1.926, 0.041), (1.938, 0.053), (1.969, 0.050), (1.986, 0.033))
    ]
    points, faces = capped_rings(rings)
    replace_mesh(obj, points, faces, pole.data.materials[0])
    return obj


def cap_material(point, normal):
    fleck = grain(point.x * 111, point.y * 106, point.z * 113)
    light = 0.139 * max(0, normal.z) + 0.070 * fleck + 0.042 * max(0, -normal.x)
    return (0.385 + light, 0.240 + light * 0.89, 0.105 + light * 0.57, 1)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    cloth, pole = parts["cloth"], parts["pole"]
    pole_points = [pole.matrix_world @ v.co for v in pole.data.vertices]
    pole_center = tuple((min(v[i] for v in pole_points) + max(v[i] for v in pole_points)) / 2 for i in (0, 1))
    shape_cloth(cloth, pole_center)
    cloth_atlas(cloth)
    parts["finial"] = cap = finial(pole, pole_center)
    bake(pole, pole.data.materials[0], tile=20, image_name="Weathered pennant pole",
         face_sample=lambda point, normal: timber(point, normal, post=True))
    bake(cap, cap.data.materials[0], tile=11, image_name="Worn brass cap", face_sample=cap_material)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), cloth)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], reference="res://library/refs/signs_ref.png",
                parts={name: "#bcbcbc" for name in parts},
                describe="Folded red pennant with a curled tip, cloth hem, and capped wooden pole",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
