"""Recover the pig's eye contact and snout profile from its first-pass model."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bmesh
import bpy
from mathutils import Vector
from mathutils.bvhtree import BVHTree

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_positions, set_uvs
from model_editor_sheep_face import apply_eye_texture
from model_editor_sheep_wool import ENEMIES
from model_editor_splash_demo import components, select

SOURCE = ENEMIES / "pig_refined/pig_refined.glb"
NAME = "pig_face"


def shape_head(obj):
    welded = bmesh.new()
    welded.from_mesh(obj.data)
    bmesh.ops.remove_doubles(welded, verts=list(welded.verts), dist=1e-5)
    ears = {tuple(v.co) for group in components(welded) if len(group) == 7 for v in group}
    welded.free()
    assert len(ears) == 14
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    positions = {}
    for vertex in obj.data.vertices:
        x, y, z = world @ vertex.co
        if tuple(vertex.co) in ears:
            tip = max(0.0, (abs(x) - 0.15) / 0.207)
            flap = max(0.0, (-y - 0.5) / 0.147)
            x *= 1.0 + 0.15 * flap - 0.05 * tip
            z -= 0.065 * flap
        else:
            nose = max(0.0, (-y - 0.56) / 0.16)
            z += 0.045 * nose
        positions[vertex.index] = local @ Vector((x, y, z))
    set_positions(obj.data.vertices, positions)
    obj.data.update()


def shape_snout(obj):
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    for vertex in obj.data.vertices:
        x, y, z = world @ vertex.co
        vertex.co = local @ Vector((x, y + 0.18 * (z - 0.475) - 0.010, z + 0.043))
    obj.data.update()


def fit_eyes(obj, head):
    points = [head.matrix_world @ vertex.co for vertex in head.data.vertices]
    triangles = [tuple(face.vertices) for face in head.data.polygons]
    surface = BVHTree.FromPolygons(points, triangles, all_triangles=True)
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    uv_by_vertex = {}
    for vertex in obj.data.vertices:
        x, y, z = world @ vertex.co
        side = 1 if x > 0 else -1
        u = (y + 0.582) / 0.039
        v = (z - 0.620) / 0.034
        y = -0.607 + 0.043 * u
        z = 0.639 + 0.047 * v
        point, _, _, _ = surface.ray_cast((side, y, z), (-side, 0, 0))
        assert point is not None
        vertex.co = local @ Vector((point.x + side * 0.013, y, z))
        uv_by_vertex[vertex.index] = (u, v)
    set_uvs(obj.data.uv_layers.active, {loop.index: uv_by_vertex[loop.vertex_index] for loop in obj.data.loops})
    apply_eye_texture(obj, "Pig eye glints")
    obj.data.update()


if __name__ == "__main__":
    start = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    shape_head(parts["head"])
    shape_snout(parts["snout"])
    fit_eyes(parts["eyes"], parts["head"])
    out = ENEMIES / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["head"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/enemies/{NAME}/{NAME}.glb", size=size,
                variant_of=meta["path"], describe="Clearer eyes, raised snout and drooping ears")
    meta["parts"]["eyes"] = "#bcbcbc"
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - start:.2f} seconds")
