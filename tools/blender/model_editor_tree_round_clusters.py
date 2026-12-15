"""Break up the round tree silhouette with layered leafy clusters."""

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
from model_editor import register, set_positions
from model_editor_chest_ironwork import LEVEL
from model_editor_cow_face import shape_part
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import components, select

SOURCE = LEVEL / "na_tree_round_canopy/na_tree_round_canopy.blend"
NAME = "na_tree_round_clusters"
CLUSTERS = (
    ((-0.52, -0.43, 3.30), (0.64, 0.55, 0.42)),
    ((0.56, -0.42, 3.21), (0.59, 0.57, 0.46)),
    ((-0.76, -0.58, 2.66), (0.67, 0.69, 0.55)),
    ((0.30, -0.99, 2.48), (0.64, 0.53, 0.49)),
    ((1.02, 0.41, 2.51), (0.59, 0.67, 0.54)),
    ((0.08, 0.40, 3.41), (0.72, 0.65, 0.39)),
)


def open_crown(obj):
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    positions = {}
    for group in components(mesh):
        points = [world @ v.co for v in group]
        center = sum(points, Vector()) / len(points)
        for vertex, point in zip(group, points):
            if len(group) > 120:
                point.x *= 0.885
                point.y *= 0.890
                point.z += max(0.0, 1.61 - point.z) * 0.76
            else:
                point.x = center.x * 1.06 + (point.x - center.x) * 1.13
                point.y = center.y * 1.06 + (point.y - center.y) * 1.13
            positions[vertex.index] = local @ point
    mesh.free()
    set_positions(obj.data.vertices, positions)
    obj.data.update()


def extend_forks(point):
    x, y, z = point
    lift = min(0.22, max(0.0, (z - 1.02) * 0.53))
    return x, y, z + lift


def new_clusters(parent, material):
    points, faces = [], []
    for i, (center, radii) in enumerate(CLUSTERS):
        mesh = bmesh.new()
        bmesh.ops.create_icosphere(mesh, subdivisions=2, radius=1)
        mesh.verts.index_update()
        start = len(points)
        for vertex in mesh.verts:
            scale = 1.0 + (hash_cell(i, vertex.index, 41) - 0.5) * 0.22
            points.append(tuple(origin + distance * value * scale
                                for origin, distance, value in zip(center, radii, vertex.co)))
        faces.extend(tuple(start + v.index for v in face.verts) for face in mesh.faces)
        mesh.free()
    obj = bpy.data.objects.new("leaf_clusters", bpy.data.meshes.new("Leaf cluster setup"))
    bpy.context.scene.collection.objects.link(obj)
    obj.parent = parent
    bpy.context.view_layer.update()
    replace_mesh(obj, points, faces, material)
    bake(obj, material, sample=leaf_color, tile=14, image_name="Round tree cluster highlights")
    return obj


def leaf_color(point):
    x, y, z = point
    grain, height = mottling(point * 0.42)
    fleck = hash_cell(math.floor(x * 41), math.floor(y * 39), math.floor(z * 43)) - 0.5
    macro = hash_cell(math.floor(x * 6 + z * 1.9), math.floor(y * 6 + x * 1.1), math.floor(z * 6)) - 0.5
    top = min(1.0, max(0.0, (z - 1.79) / 1.95))
    shade = (grain - 0.5) * 0.154 + height * 0.037 + macro * 0.112 + fleck * 0.030 + top * 0.124
    return (max(0.041, 0.164 + shade), max(0.069, 0.252 + shade * 0.96),
            max(0.023, 0.052 + shade * 0.37), 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    leaf, trunk = parts["leaf"], parts["trunk"]
    open_crown(leaf)
    shape_part(trunk, extend_forks)
    parts["leaf_clusters"] = new_clusters(leaf.parent, leaf.data.materials[0])
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), leaf)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(f.vertices) - 2 for obj in parts.values() for f in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Layered leaf clusters and exposed trunk forks")
    meta["parts"]["leaf_clusters"] = "#bcbcbc"
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
