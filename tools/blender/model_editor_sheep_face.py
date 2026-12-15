"""Refine the sheep's ears, fleece cap and eyes from its wool revision."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bmesh
import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_positions, set_uvs
from model_editor_sheep_wool import ENEMIES, bake
from model_editor_splash_demo import components, select

NAME = "sheep_face"
SOURCE = ENEMIES / "sheep_wool/sheep_wool.blend"


def shape_ears(obj):
    welded = bmesh.new()
    welded.from_mesh(obj.data)
    bmesh.ops.remove_doubles(welded, verts=list(welded.verts), dist=0.00001)
    ears = {tuple(v.co) for group in components(welded) if len(group) == 7 for v in group}
    welded.free()
    assert len(ears) == 14
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    positions = {}
    for v in obj.data.vertices:
        if tuple(v.co) in ears:
            x, y, z = world @ v.co
            tip = max(0.0, (abs(x) - 0.14) / 0.182)
            x *= 1.0 + 0.16 * tip
            y -= 0.059 * tip
            z += 0.036 * tip
            y += (y + 0.42 + 0.059 * tip) * 0.55 * tip
            positions[v.index] = local @ Vector((x, y, z))
    set_positions(obj.data.vertices, positions)
    obj.data.update()


def shape_cap(obj):
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    bmesh.ops.remove_doubles(mesh, verts=list(mesh.verts), dist=0.00001)
    bmesh.ops.subdivide_edges(mesh, edges=list(mesh.edges), cuts=1, use_grid_fill=True)
    bmesh.ops.triangulate(mesh, faces=list(mesh.faces))
    for vertex in mesh.verts:
        x, y, z = world @ vertex.co
        base = max(0.0, (0.87 - z) / 0.079)
        peak = max(0.0, (z - 0.90) / 0.055)
        front = max(0.0, (-y - 0.36) / 0.146)
        crown = min(1.0, max(0.0, (z - 0.83) / 0.071))
        x *= 1.0 - 0.14 * base - 0.24 * crown
        y = -0.385 + (y + 0.356) * (1.0 - 0.16 * base - 0.23 * crown)
        z += 0.007 * peak - 0.020 * base * front
        vertex.co = local @ Vector((x, y, z))
    bmesh.ops.recalc_face_normals(mesh, faces=list(mesh.faces))
    mesh.to_mesh(obj.data)
    mesh.free()
    obj.data.update()
    bake(obj, obj.data.materials[0])


def apply_eye_texture(obj, name="Sheep eye glints"):
    atlas = bpy.data.images.new(name, width=8, height=8, alpha=False)
    pixels = []
    for row in range(8):
        for col in range(8):
            tone = (0.90, 0.83, 0.70) if (col, row) in {(2, 5), (2, 6), (3, 5)} else (0.08, 0.055, 0.04)
            pixels.extend((*tone, 1.0))
    atlas.pixels.foreach_set(pixels)
    atlas.update()
    atlas.pack()
    material = obj.data.materials[0].copy()
    texture = next(node for node in material.node_tree.nodes if node.type == "TEX_IMAGE")
    texture.image = atlas
    texture.interpolation = "Closest"
    obj.data.materials[0] = material


def paint_eyes(obj):
    apply_eye_texture(obj)
    coordinates = {}
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    for v in obj.data.vertices:
        x, y, z = world @ v.co
        v.co = local @ Vector((x * 1.018, y, 0.689 + (z - 0.689) * 1.26))
    for loop in obj.data.loops:
        _, y, z = world @ obj.data.vertices[loop.vertex_index].co
        coordinates[loop.index] = ((y + 0.521) / 0.040, (z - 0.667) / 0.044)
    set_uvs(obj.data.uv_layers.active, coordinates)
    obj.data.update()


if __name__ == "__main__":
    start = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {o.name: o for o in bpy.context.scene.objects if o.type == "MESH" and not o.hide_get()}
    shape_ears(parts["head"])
    shape_cap(parts["fleece_cap"])
    paint_eyes(parts["eyes"])
    out = ENEMIES / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["head"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(f.vertices) - 2 for obj in parts.values() for f in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/enemies/{NAME}/{NAME}.glb", size=size, triangles=triangles,
                variant_of=meta["path"], describe="Rounded wool cap, wider-set ears and small eye glints")
    meta["parts"]["eyes"] = "#bcbcbc"
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - start:.2f} seconds")
