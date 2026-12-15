"""Fit separate timber planks onto the square table and repaint its wood."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bmesh
import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_crate_top import box
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import components, select

PROPS = Path(__file__).resolve().parents[2] / "assets/props"
SOURCE = PROPS / "fu_table_refined/fu_table_refined.glb"
NAME = "fu_table_planks"
EDGE = 0.509
PITCH = EDGE * 2 / 5


def find_legs(obj):
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    bmesh.ops.remove_doubles(mesh, verts=list(mesh.verts), dist=1e-6)
    world = obj.matrix_world
    bounds = []
    for part in components(mesh):
        points = [world @ vertex.co for vertex in part]
        if min(point.z for point in points) < 0.001:
            bounds.append(tuple(value for axis in range(3)
                                for value in (min(p[axis] for p in points), max(p[axis] for p in points))))
    mesh.free()
    assert len(bounds) == 4
    return bounds


def shape_table(obj, material):
    points, faces = [], []
    for x0, x1, y0, y1, z0, z1 in find_legs(obj):
        box(points, faces, x0, x1, y0, y1, z0, z1)
    box(points, faces, -0.496, 0.496, -0.496, 0.496, 0.679, 0.748)
    for plank in range(5):
        low, high = -EDGE + plank * PITCH, -EDGE + (plank + 1) * PITCH
        box(points, faces, -EDGE, EDGE, low + (0.008 if plank else 0), high - (0.008 if plank < 4 else 0),
            0.683, 0.760 + (0.0015 if plank in (1, 3) else 0.0))
    replace_mesh(obj, points, faces, material)


def grain(point):
    x, y, z = point
    plank = (y + EDGE) / PITCH
    number = math.floor(plank)
    fleck = hash_cell(math.floor(x * 58), math.floor(y * 61), math.floor(z * 65)) - 0.5
    if z < 0.679:
        along = hash_cell(math.floor(z * 19), math.floor(x * 113 + y * 123), 5) - 0.5
        shade = along * 0.092 + fleck * 0.036 - max(0.0, 0.19 - z) * 0.32
        return (0.329 + shade, 0.216 + shade * 0.85, 0.118 + shade * 0.74, 1.0)
    thread = hash_cell(math.floor(x * 17),
                       math.floor(y * 67 + math.sin(21 * x) * 0.44), number) - 0.5
    variation = (hash_cell(number, 8, 20) - 0.5) * 0.109
    joint = abs(plank - round(plank))
    joint_shade = 0.141 * max(0.0, 1.0 - joint / 0.12) if abs(y) < 0.486 else 0.0
    shade = thread * 0.112 + fleck * 0.046 + variation - joint_shade
    shade -= 0.065 * max(0.0, 1.0 - (z - 0.68) / 0.079)
    return (0.442 + shade, 0.296 + shade * 0.85, 0.161 + shade * 0.70, 1.0)


def mature_wood(point):
    x, y, z = point
    red, green, blue, alpha = grain(point)
    if z < 0.679:
        return red, green, blue, alpha
    end = max(0.0, min(1.0, (abs(x) - 0.492) / 0.015)) * (z < 0.758)
    side = max(0.0, min(1.0, (abs(y) - 0.495) / 0.014)) * (z < 0.757)
    shade = 0.051 * end + 0.029 * side
    return (red - 0.037 - shade, green - 0.022 - shade * 0.82,
            blue - 0.008 - shade * 0.61, alpha)


if __name__ == "__main__":
    started = perf_counter()
    finish = sys.argv[-2:] == ["--", "cool-finish"]
    name = "fu_table_finish" if finish else NAME
    source = PROPS / NAME / (NAME + ".blend") if finish else SOURCE
    if finish:
        bpy.ops.wm.open_mainfile(filepath=str(source))
    else:
        bpy.ops.wm.read_factory_settings(use_empty=True)
        bpy.ops.import_scene.gltf(filepath=str(source))
    register()
    table = bpy.data.objects["wood"]
    material = table.data.materials[0]
    if not finish:
        shape_table(table, material)
    sample = mature_wood if finish else grain
    image_name = "Table weathered wood finish" if finish else "Table plank and leg grain"
    bake(table, material, sample=sample, tile=42, image_name=image_name)
    out = PROPS / name
    out.mkdir(exist_ok=True)
    select([table], table)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{name}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{name}.blend"))
    meta = json.loads(source.with_suffix(".json").read_text())
    meta["size"][1] = 0.7615
    description = ("Cooler timber with darker exposed board ends" if finish
                   else "Five timber planks with dark joins and worn square legs")
    meta.update(name=name, path=f"res://assets/props/{name}/{name}.glb", score=0,
                triangles=len(table.data.polygons), variant_of=meta["path"],
                describe=description)
    meta["parts"]["wood"] = "#bcbcbc"
    (out / f"{name}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
