"""Fit a rounded shrub with overlapping, folded leaves and a shared atlas."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bmesh
import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_uvs
from model_editor_chest_ironwork import LEVEL
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_bush_refined/na_bush_refined.glb"
NAME = "na_bush_leaf_tiers"
TIERS = (
    (23, 0.50, 0.28, 0.19, 0.21, 0.23, 0.06),
    (24, 0.59, 0.49, 0.23, 0.29, 0.25, 0.19),
    (21, 0.55, 0.73, 0.23, 0.30, 0.25, 0.31),
    (16, 0.41, 0.94, 0.24, 0.28, 0.22, 0.10),
    (9, 0.18, 1.06, 0.23, 0.22, 0.16, 0.23),
)
OUTLINE = (
    (0, 0.00, 0), (0.32, -0.88, 0), (0.34, 0, 1), (0.42, 0.95, 0),
    (0.70, -0.52, 0), (0.72, 0, 0.77), (0.75, 0.47, 0), (1, 0.12, 0),
)
FACES = ((0, 1, 2), (0, 2, 3), (1, 4, 2), (2, 4, 5),
         (2, 5, 3), (3, 5, 6), (4, 7, 5), (5, 7, 6))
PALETTE = ((0.118, 0.192, 0.043), (0.170, 0.264, 0.057),
           (0.237, 0.326, 0.068), (0.305, 0.386, 0.079))


def core_color(point):
    x, y, z = point
    grain = hash_cell(math.floor(x * 34), math.floor(y * 34), math.floor(z * 34))
    shade = (grain - 0.5) * 0.052 + z * 0.046
    return (0.085 + shade, 0.141 + shade, 0.026 + shade * 0.35, 1)


def fit_core(obj, material):
    mesh = bmesh.new()
    bmesh.ops.create_icosphere(mesh, subdivisions=2, radius=1)
    mesh.verts.index_update()
    points = [(0.50 * v.co.x, 0.47 * v.co.y, max(0.0, 0.49 + 0.50 * v.co.z)) for v in mesh.verts]
    faces = [tuple(v.index for v in face.verts) for face in mesh.faces]
    mesh.free()
    replace_mesh(obj, points, faces, material)
    bake(obj, material, sample=core_color, tile=12, image_name="Shrub shaded interior")


def leaf_material(original):
    side, tile = 128, 32
    pixels = []
    for row in range(side):
        v, tone = (row % tile) / (tile - 1), row // tile
        for column in range(side):
            u, variant = (column % tile) / (tile - 1), column // tile
            light = hash_cell(column, row, 173) * 0.034
            light += (hash_cell(column // 3, row // 3, 621) - 0.5) * 0.109
            light += 0.040 * v - 0.054 * abs(u * 2 - 1)
            if abs(u - 0.50 - 0.04 * v) < 0.049:
                light += 0.042 * (1 - v)
            light += (variant - 1.5) * 0.023
            r, g, b = PALETTE[tone]
            pixels.extend((r + light, g + light * 0.93, b + light * 0.36, 1))
    image = bpy.data.images.new("Shrub flecked leaf atlas", side, side, alpha=False)
    image.pixels.foreach_set(pixels)
    image.update()
    image.pack()
    material = original.copy()
    material.name = "Folded shrub leaves"
    material.use_backface_culling = False
    texture = next(node for node in material.node_tree.nodes if node.type == "TEX_IMAGE")
    texture.image = image
    texture.interpolation = "Closest"
    return material


def make_leaves(parent, material, tiers=TIERS, first_level=0, name="leaf_blades"):
    points, faces, uv = [], [], []
    for level, (count, radius, height, reach, drop, width, phase) in enumerate(tiers, first_level):
        for leaf in range(count):
            jitter = hash_cell(level, leaf, 71)
            tilt = hash_cell(level, leaf, 19) - 0.5
            angle = math.tau * (leaf / count + phase) + tilt * 0.19
            forward = Vector((math.cos(angle), math.sin(angle), 0))
            across = Vector((-forward.y, forward.x, 0))
            size = 0.79 + 0.38 * jitter
            sweep = 0.14 * tilt
            tone = min(3, max(0, level - 1 + (jitter > 0.66) - (jitter < 0.13)))
            variant = leaf % 4
            start = len(points)
            for along, edge, ridge in OUTLINE:
                distance = radius + (along - 0.34) * reach * size
                point = forward * distance + across * (edge * width * 0.5 * size + sweep * along)
                point.y *= 0.94
                point.z = max(0.018, height + tilt * 0.14 - drop * size * along ** 1.53 + ridge * 0.038)
                points.append(point)
                uv.append(((32 * variant + 16 + edge * 12.6) / 128,
                           (32 * tone + 2 + along * 27) / 128))
            faces.extend(tuple(start + corner for corner in face) for face in FACES)
    obj = bpy.data.objects.new(name, bpy.data.meshes.new("Folded foliage"))
    bpy.context.scene.collection.objects.link(obj)
    obj.parent = parent
    bpy.context.view_layer.update()
    replace_mesh(obj, points, faces, material)
    set_uvs(obj.data.uv_layers.active, {loop.index: uv[loop.vertex_index] for loop in obj.data.loops})
    return obj


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    core = bpy.data.objects["leaf"]
    original = core.data.materials[0]
    fit_core(core, original)
    blades = make_leaves(core.parent, leaf_material(original))
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select([core, blades], core)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in (core, blades) for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(obj.data.polygons) for obj in (core, blades))
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0, size=size,
                variant_of=meta["path"], triangles=triangles,
                describe="Rounded shrub with five tiers of folded, tapered foliage")
    meta["parts"]["leaf_blades"] = "#bcbcbc"
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
