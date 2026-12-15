"""Seat the cow's horns and ears, and paint an eye patch onto the head."""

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
from model_editor_sheep_coat import mottling
from model_editor_sheep_face import apply_eye_texture
from model_editor_sheep_wool import ENEMIES, bake
from model_editor_splash_demo import select

SOURCE = ENEMIES / "cow_refined/cow_refined.glb"
NAME = "cow_face"


def shape_part(obj, transform):
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    for vertex in obj.data.vertices:
        vertex.co = local @ Vector(transform(world @ vertex.co))
    obj.data.update()


def brow(point):
    x, y, z = point
    widen = max(0.0, min(1.0, (z - 1.07) / 0.17))
    return x * (1.0 + 0.16 * widen), y, z


def horn(point):
    x, y, z = point
    side = 1 if x > 0 else -1
    bend = max(0.0, min(1.0, (abs(x) - 0.13) / 0.165))
    return x - side * (0.012 + 0.065 * bend), y - 0.060, z - 0.100 + 0.077 * bend


def ear(point):
    x, y, z = point
    side = 1 if x > 0 else -1
    tip = max(0.0, (abs(x) - 0.14) / 0.232)
    return x - side * 0.048 * (1.0 - tip), y - 0.051 - 0.040 * tip, z + 0.023 * tip


def hide_color(point):
    x, y, z = point
    grain, height = mottling(point)
    detail = (grain - 0.5) * 0.088 + height * 0.025
    patch = ((y + 0.641) / 0.194) ** 2 + ((z - 1.157) / 0.141) ** 2
    if abs(x) > 0.055 + 0.020 * grain and patch < 0.99 + detail:
        return (0.145 + detail * 0.55, 0.124 + detail * 0.55, 0.116 + detail * 0.55, 1.0)
    return (0.677 + detail, 0.566 + detail, 0.456 + detail, 1.0)


def fit_eyes(obj, head):
    points = [head.matrix_world @ vertex.co for vertex in head.data.vertices]
    faces = [tuple(face.vertices) for face in head.data.polygons]
    surface = BVHTree.FromPolygons(points, faces, all_triangles=True)
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    uv = {}
    for vertex in obj.data.vertices:
        x, y, z = world @ vertex.co
        side = 1 if x > 0 else -1
        u, v = (y + 0.715) / 0.049, (z - 1.074) / 0.043
        y = -0.722 + u * 0.051
        z = 1.095 + v * 0.056
        point, _, _, _ = surface.ray_cast((side, y, z), (-side, 0, 0))
        assert point is not None
        vertex.co = local @ Vector((point.x + side * 0.006, y, z))
        uv[vertex.index] = (u, v)
    set_uvs(obj.data.uv_layers.active, {loop.index: uv[loop.vertex_index] for loop in obj.data.loops})
    apply_eye_texture(obj, "Cow eye glints")
    obj.data.update()


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name, transform in (("head", brow), ("horns", horn), ("ears", ear)):
        shape_part(parts[name], transform)
    overlay = parts.pop("eye_patch")
    overlay.hide_set(True)
    overlay.hide_render = True
    head = parts["head"]
    fit_eyes(parts["eyes"], head)
    bake(head, head.data.materials[0], sample=hide_color, tile=48, image_name="Cow painted eye patches")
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
    triangles = sum(len(face.vertices) - 2 for part in parts.values() for face in part.data.polygons)
    meta.update(name=NAME, path=f"res://assets/enemies/{NAME}/{NAME}.glb", size=size, triangles=triangles,
                variant_of=meta["path"], describe="Attached horns and ears with painted eye patches")
    meta["parts"].pop("eye_patch")
    meta["parts"].update(head="#bcbcbc", eyes="#bcbcbc", horns="#c4ad83")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
