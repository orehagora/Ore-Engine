"""Fit a recessed lid, vertical staves and riveted iron hoops to the barrel."""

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

SOURCE = LEVEL / "c_barrel_refined/c_barrel_refined.glb"
NAME = "c_barrel_staves"
CENTER_Y = 0.021


def ring_at(obj, height):
    world = [obj.matrix_world @ vertex.co for vertex in obj.data.vertices]
    unique = {tuple(point) for point in world if abs(point.z - height) < 0.001}
    return sorted(map(Vector, unique), key=lambda point: math.atan2(point.y - CENTER_Y, point.x))


def fit_lid(obj, material):
    original = ring_at(obj, 0.98)
    assert len(original) == 7
    points, faces = [], []
    for radius, z in ((1.0, 0.968), (1.0, 0.984), (0.858, 0.984), (0.858, 0.918)):
        points.extend((p.x * radius, CENTER_Y + (p.y - CENTER_Y) * radius, z) for p in original)
    for start in (0, 7, 14):
        connect_rings(faces, start, 7)
    faces.extend((21, corner, corner + 1) for corner in range(22, 27))
    replace_mesh(obj, points, faces, material)


def woodgrain(u, v, board):
    grain = hash_cell(math.floor(u * 8 + 0.37 * math.sin(v * 19)), math.floor(v * 24), board) - 0.5
    fleck = hash_cell(math.floor(u * 17), math.floor(v * 66), board + 30) - 0.5
    difference = hash_cell(board, 18, 3) - 0.5
    joint = abs(u - round(u))
    return (grain * 0.094 + fleck * 0.037 + difference * 0.115
            - 0.135 * max(0.0, 1.0 - joint / 0.18))


def staves(point):
    x, y, z = point
    turn = ((math.atan2(y - CENTER_Y, x) + math.pi * 0.5) % math.tau) * 14 / math.tau
    detail = woodgrain(turn, z, math.floor(turn)) - max(0.0, 0.59 - z) * 0.11
    return (0.422 + detail, 0.245 + 0.83 * detail, 0.127 + 0.59 * detail, 1.0)


def lid_color(point):
    x, y, z = point
    if z > 0.924:
        red, green, blue, _ = staves(point)
        lip = max(0.0, (z - 0.958) / 0.026) * 0.085
        return (red - 0.08 + lip, green - 0.06 + lip, blue - 0.03 + lip, 1.0)
    board = (y + 0.247) / 0.109
    shade = woodgrain(board, x, math.floor(board))
    return (0.433 + shade, 0.266 + shade * 0.80, 0.153 + shade * 0.58, 1.0)


def dark_iron(point):
    x, y, z = point
    fleck = hash_cell(math.floor(x * 53), math.floor(y * 53), math.floor(z * 61)) - 0.5
    edge = min(abs(z - 0.241), abs(z - 0.818))
    shade = fleck * 0.075 + 0.073 * max(0.0, 1.0 - edge / 0.018)
    return (0.209 + shade, 0.188 + shade, 0.177 + shade, 1.0)


def make_fasteners(hoops, material, bands=((0.157, 0.245), (0.735, 0.823)), offsets=(0.26, 0.74), obj=None):
    points, faces = [], []
    for bottom, top in bands:
        lower, upper = ring_at(hoops, bottom), ring_at(hoops, top)
        assert len(lower) == len(upper) and len(lower) >= 3
        for i in range(len(lower)):
            j = (i + 1) % len(lower)
            tangent = (lower[j] - lower[i]).normalized()
            for factor in offsets:
                low, high = lower[i].lerp(lower[j], factor), upper[i].lerp(upper[j], factor)
                vertical = (high - low).normalized()
                normal = tangent.cross(vertical).normalized()
                center = low.lerp(high, 0.50)
                start = len(points)
                for depth, width in ((0.001, 0.013), (0.010, 0.0095)):
                    points.extend(center + depth * normal + width * (x * tangent + z * vertical)
                                  for x, z in ((-1, -1), (1, -1), (1, 1), (-1, 1)))
                connect_rings(faces, start, 4)
                faces.extend(((start + 4, start + 5, start + 6), (start + 4, start + 6, start + 7)))
    if obj is None:
        obj = bpy.data.objects.new("rivets", bpy.data.meshes.new("Hoop rivet setup"))
        bpy.context.scene.collection.objects.link(obj)
        obj.parent = hoops.parent
        bpy.context.view_layer.update()
    replace_mesh(obj, points, faces, material)
    bake(obj, material, sample=rivet_color, tile=8, image_name="Barrel hammered rivets")
    return obj


def rivet_color(point):
    grain = hash_cell(*(math.floor(v * 92) for v in point)) - 0.5
    return (0.359 + grain * 0.12, 0.334 + grain * 0.12, 0.300 + grain * 0.12, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    lid = parts["lid"]
    material = lid.data.materials[0]
    fit_lid(lid, material)
    for name, sampler, tile in (("wood", staves, 56), ("lid", lid_color, 40), ("hoops", dark_iron, 32)):
        obj = parts[name]
        bake(obj, obj.data.materials[0], sample=sampler, tile=tile, image_name="Barrel surface " + name)
    parts["rivets"] = make_fasteners(parts["hoops"], material)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), lid)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    vertices = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in vertices) - min(v[i] for v in vertices), 4) for i in (0, 2, 1)]
    triangles = sum(len(f.vertices) - 2 for obj in parts.values() for f in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Vertical staves, recessed lid and riveted hoops")
    meta["parts"].update({name: "#bcbcbc" for name in parts})
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
