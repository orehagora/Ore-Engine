"""Fit four recessed timber panels and a brass pull into the door's frame."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import connect_rings
from model_editor_cow_face import shape_part
from model_editor_crate_top import box
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

PROPS = Path(__file__).resolve().parents[2] / "assets/props"
SOURCE = PROPS / "fu_door_refined/fu_door_refined.glb"
NAME = "fu_door_panels"
HORIZONTAL = ((0.0, 0.236), (0.789, 1.069), (1.787, 1.995))
OPENINGS = ((-0.348, -0.044), (0.044, 0.348))
PANEL_HEIGHTS = ((0.236, 0.789), (1.069, 1.787))


def door_frame(obj, material):
    points, faces = [], []
    for left, right in ((-0.5454, -0.448), (0.448, 0.5454)):
        box(points, faces, left, right, -0.059, 0.092, 0.0, 2.0)
    box(points, faces, -0.5454, 0.5454, -0.059, 0.092, 2.0, 2.1)
    for left, right in ((-0.438, -0.348), (-0.044, 0.044), (0.348, 0.438)):
        box(points, faces, left, right, -0.024, 0.051, 0.0, 1.995)
    for z0, z1 in HORIZONTAL:
        for left, right in OPENINGS:
            box(points, faces, left, right, -0.024, 0.051, z0, z1)
    replace_mesh(obj, points, faces, material)


def panel_insets(obj, material):
    points, faces = [], []
    for x0, x1 in OPENINGS:
        for z0, z1 in PANEL_HEIGHTS:
            start = len(points)
            for y, inset in ((-0.000, 0.028), (-0.017, 0.006), (-0.023, 0.0), (0.050, 0.0),
                             (0.042, 0.006), (0.028, 0.028)):
                points.extend(((x0 + inset, y, z0 + inset), (x1 - inset, y, z0 + inset),
                               (x1 - inset, y, z1 - inset), (x0 + inset, y, z1 - inset)))
            for ring in range(5):
                connect_rings(faces, start + ring * 4, 4)
            faces.extend(tuple(start + index for index in face)
                         for face in ((0, 1, 2), (0, 2, 3), (20, 22, 21), (20, 23, 22)))
    replace_mesh(obj, points, faces, material)


def timber(point):
    x, y, z = point
    jamb = abs(x) > 0.447 or z >= 2.0
    horizontal = ((z >= 2.0 and abs(x) < 0.448) or
                  (not jamb and 0.044 < abs(x) < 0.348 and any(low <= z <= high for low, high in HORIZONTAL)))
    along, across = (x, z) if horizontal else (z, x if abs(y) > 0.025 or not jamb else y)
    grain = hash_cell(math.floor(along * 18), math.floor(across * 75 + math.sin(23 * along) * 0.48), 14) - 0.5
    body = hash_cell(math.floor(along * 13), math.floor(across * 30), 9) - 0.5
    wear = grain * 0.074 + body * 0.074
    wear -= max(0.0, 0.18 - z) * 0.19
    if jamb:
        edge = min(abs(abs(x) - 0.450), abs(z - 2.0))
        wear -= 0.085 * max(0.0, 1.0 - edge / 0.023)
    return (0.365 + wear, 0.238 + wear * 0.85, 0.125 + wear * 0.68, 1.0)


def panel_paint(point):
    x, y, z = point
    grain = hash_cell(math.floor(z * 20), math.floor(x * 73 + math.sin(21 * z)), 34) - 0.5
    coarse = hash_cell(math.floor(x * 29), math.floor(z * 17), 35) - 0.5
    shade = grain * 0.086 + coarse * 0.093
    x0, x1 = OPENINGS[0 if x < 0 else 1]
    z0, z1 = PANEL_HEIGHTS[0 if z < 1.0 else 1]
    edge = min(x - x0, x1 - x, z - z0, z1 - z)
    if edge < 0.027:
        shade -= 0.121 * max(0.0, 1.0 - edge / 0.027)
    if 0.0 < y < 0.029:
        shade -= 0.015
    return (0.387 + shade, 0.253 + shade * 0.87, 0.135 + shade * 0.68, 1.0)


def fit_brass(point):
    x, y, z = point
    return 0.320 + (x - 0.313) * 0.87, -0.015 + (y + 0.010) * 0.78, 1.002 + (z - 1.0) * 0.80


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    wood, panel = parts["wood"], parts["panel"]
    door_frame(wood, wood.data.materials[0])
    panel_insets(panel, panel.data.materials[0])
    shape_part(parts["knob"], fit_brass)
    for obj, sample, tile in ((wood, timber, 40), (panel, panel_paint, 32)):
        bake(obj, obj.data.materials[0], sample=sample, tile=tile, image_name="Door timber " + obj.name)
    out = PROPS / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), wood)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vert.co for obj in parts.values() for vert in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/props/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Four recessed panels and solid timber rails")
    meta["parts"].update(wood="#bcbcbc", panel="#bcbcbc", knob="#a68237")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
