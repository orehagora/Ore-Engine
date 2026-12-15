"""Give a timber crate a framed board top and small corner fasteners."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL, connect_rings
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "c_crate_refined/c_crate_refined.glb"
NAME = "c_crate_top"
RIM = 0.444
OPENING = 0.337
PEAK = 0.897


def box(points, faces, x0, x1, y0, y1, z0, z1):
    start = len(points)
    for z in (z0, z1):
        points.extend(((x0, y0, z), (x1, y0, z), (x1, y1, z), (x0, y1, z)))
    faces.extend(tuple(start + i for i in tri) for tri in
                 ((0, 2, 1), (0, 3, 2), (4, 5, 6), (4, 6, 7),
                  (0, 1, 4), (4, 1, 5), (1, 2, 5), (5, 2, 6),
                  (2, 3, 6), (6, 3, 7), (3, 0, 7), (7, 0, 4)))


def top_mesh(obj, material):
    vertices, faces = [], []
    box(vertices, faces, -RIM, RIM, -RIM, -OPENING, 0.858, PEAK)
    box(vertices, faces, -RIM, RIM, OPENING, RIM, 0.858, PEAK)
    box(vertices, faces, -RIM, -OPENING, -OPENING, OPENING, 0.858, PEAK)
    box(vertices, faces, OPENING, RIM, -OPENING, OPENING, 0.858, PEAK)
    box(vertices, faces, -OPENING, OPENING, -OPENING, OPENING, 0.851, 0.868)
    pitch = OPENING * 2 / 5
    for row in range(5):
        y = -OPENING + row * pitch
        box(vertices, faces, -OPENING, OPENING, y + 0.010, y + pitch - 0.010, 0.868,
            0.880 + (0.002 if row % 2 else 0.0))
    replace_mesh(obj, vertices, faces, material)


def wood(point):
    x, y, z = point
    rim = max(abs(x), abs(y)) > OPENING
    if not rim and z < 0.870:
        return (0.184, 0.112, 0.066, 1.0)
    along, cross = (y, x) if abs(x) > OPENING and abs(y) < OPENING else (x, y)
    plank = (y + OPENING) * 5 / (2 * OPENING)
    row = math.floor(plank)
    fleck = hash_cell(math.floor(x * 61), math.floor(y * 61), math.floor(z * 60)) - 0.5
    grain = hash_cell(math.floor(along * 25),
                      math.floor(cross * 86 + 0.35 * math.sin(along * 24)), row) - 0.5
    difference = (hash_cell(row, 14, 6) - 0.5) * (0.04 if rim else 0.09)
    edge = 0.034 if rim and (abs(abs(x) - RIM) < 0.012 or abs(abs(y) - RIM) < 0.012) else 0
    shade = grain * 0.090 + fleck * 0.040 + difference + edge
    if not rim:
        joint = min(plank - row, 1.0 - (plank - row))
        shade -= 0.105 * max(0.0, 1.0 - joint / 0.16)
    tone = (0.448, 0.292, 0.156) if rim else (0.396, 0.252, 0.132)
    return (tone[0] + shade, tone[1] + shade * 0.78, tone[2] + shade * 0.57, 1.0)


def make_fasteners(parent, material):
    points, faces = [], []

    def stud(center, normal, horizontal, vertical):
        start = len(points)
        center, normal, horizontal, vertical = map(Vector, (center, normal, horizontal, vertical))
        for depth, radius in ((0.0, 0.018), (0.008, 0.012)):
            points.extend(center + normal * depth + radius * (horizontal * x + vertical * y)
                          for x, y in ((-1, -1), (1, -1), (1, 1), (-1, 1)))
        connect_rings(faces, start, 4)
        faces.extend(((start + 4, start + 6, start + 5), (start + 4, start + 7, start + 6)))

    for first in (-1, 1):
        for second in (-1, 1):
            stud((first * 0.388, second * 0.388, PEAK), (0, 0, 1), (1, 0, 0), (0, -1, 0))
            for z in (0.059, 0.812):
                stud((first * 0.388, second * 0.443, z), (0, second, 0), (-second, 0, 0), (0, 0, 1))
                stud((first * 0.443, second * 0.388, z), (first, 0, 0), (0, first, 0), (0, 0, 1))
    obj = bpy.data.objects.new("fasteners", bpy.data.meshes.new("Fastener setup"))
    bpy.context.scene.collection.objects.link(obj)
    obj.parent = parent
    bpy.context.view_layer.update()
    replace_mesh(obj, points, faces, material)
    bake(obj, material, sample=iron, tile=8, image_name="Crate corner iron")
    return obj


def iron(point):
    cell = [math.floor(value * 97) for value in point]
    shade = (hash_cell(*cell) - 0.5) * 0.15
    return (0.398 + shade, 0.368 + shade, 0.326 + shade, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    top = parts["top"]
    material = top.data.materials[0]
    top_mesh(top, material)
    bake(top, material, sample=wood, tile=40, image_name="Crate lid boards")
    parts["fasteners"] = make_fasteners(top.parent, material)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), top)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    vertices = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in vertices) - min(v[i] for v in vertices), 4) for i in (0, 2, 1)]
    triangles = sum(len(f.vertices) - 2 for obj in parts.values() for f in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Recessed plank top and square corner fasteners")
    meta["parts"].update(top="#bcbcbc", fasteners="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
