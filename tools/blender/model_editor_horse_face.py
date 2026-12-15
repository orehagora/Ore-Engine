"""Refine the horse's ears and paint the blaze, muzzle and visible eyes."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy
from mathutils import Vector
from mathutils.bvhtree import BVHTree

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_uvs
from model_editor_cow_face import shape_part
from model_editor_sheep_coat import mottling
from model_editor_sheep_face import apply_eye_texture
from model_editor_sheep_wool import ENEMIES, bake
from model_editor_splash_demo import select

SOURCE = ENEMIES / "horse_refined/horse_refined.glb"
NAME = "horse_face"


def shape_head(point):
    x, y, z = point
    if z > 1.965 and abs(x) > 0.035 and y > -0.95:
        tip = min(1.0, max(0.0, (z - 1.973) / 0.092))
        side = 1 if x > 0 else -1
        width = 0.090 + (abs(x) - 0.082) * (1.55 - 0.42 * tip)
        depth = -0.951 + (y + 0.922) * (2.7 - 1.7 * tip) - 0.067 * tip
        return side * width, depth, z - 0.037 + 0.071 * tip
    taper = min(1.0, max(0.0, (-y - 1.18) / 0.24))
    return x * (1.0 + 0.14 * taper), y, z + 0.014 * taper


def paint_head(point):
    x, y, z = point
    grain, height = mottling(point)
    detail = (grain - 0.5) * 0.092 + height * 0.019
    if z > 1.966 and y > -1.02 and abs(x) > 0.045:
        return (0.29 + detail, 0.146 + detail, 0.088 + detail, 1.0)
    nose = ((abs(x) - 0.085) / 0.034) ** 2 + ((y + 1.385) / 0.041) ** 2 + ((z - 1.45) / 0.044) ** 2
    if nose < 1.0 + grain * 0.2:
        return (0.128 + detail * 0.5, 0.065 + detail * 0.5, 0.043 + detail * 0.5, 1.0)
    front = y < -1.38 + 0.48 * (z - 1.48)
    stripe = abs(x - (grain - 0.5) * 0.015) < 0.039 + max(0.0, z - 1.64) * 0.044
    if front and stripe and 1.514 < z < 1.902 + 0.021 * grain:
        return (0.75 + detail, 0.655 + detail, 0.514 + detail, 1.0)
    shade = detail - max(0.0, 1.58 - z) * 0.32
    return (0.471 + shade, 0.244 + shade, 0.131 + shade, 1.0)


def fit_eyes(obj, head):
    points = [head.matrix_world @ vertex.co for vertex in head.data.vertices]
    faces = [tuple(f.vertices) for f in head.data.polygons]
    surface = BVHTree.FromPolygons(points, faces, all_triangles=True)
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    coordinates = {}
    for vertex in obj.data.vertices:
        x, y, z = world @ vertex.co
        side = 1 if x > 0 else -1
        u, v = (y + 1.081) / 0.048, (z - 1.838) / 0.041
        y = -1.135 + u * 0.065
        z = 1.797 + v * 0.059
        point, _, _, _ = surface.ray_cast((side, y, z), (-side, 0, 0))
        assert point is not None
        vertex.co = local @ Vector((point.x + side * 0.012, y, z))
        coordinates[vertex.index] = (u, v)
    set_uvs(obj.data.uv_layers.active,
            {loop.index: coordinates[loop.vertex_index] for loop in obj.data.loops})
    apply_eye_texture(obj, "Horse eye glints")
    obj.data.update()


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    overlay = parts.pop("blaze")
    overlay.hide_set(True)
    overlay.hide_render = True
    head = parts["head"]
    shape_part(head, shape_head)
    fit_eyes(parts["eyes"], head)
    bake(head, head.data.materials[0], sample=paint_head, tile=48, image_name="Horse head paint")
    out = ENEMIES / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), head)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(f.vertices) - 2 for obj in parts.values() for f in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/enemies/{NAME}/{NAME}.glb", size=size, triangles=triangles,
                variant_of=meta["path"], describe="Painted blaze, visible eyes and taller ears")
    meta["parts"].pop("blaze")
    meta["parts"].update(head="#bcbcbc", eyes="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
