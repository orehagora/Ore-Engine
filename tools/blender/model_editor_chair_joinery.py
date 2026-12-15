"""Add an inset back panel and a board seat to the square timber chair."""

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
from model_editor_crate_top import box
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

PROPS = Path(__file__).resolve().parents[2] / "assets/props"
SOURCE = PROPS / "fu_chair_refined/fu_chair_refined.glb"
NAME = "fu_chair_joinery"
SEAT = 0.239
PITCH = 2 * SEAT / 4


def beveled_panel(points, faces):
    start = len(points)
    for y, x0, z0, z1 in ((0.222, 0.154, 0.802, 0.943), (0.177, 0.154, 0.802, 0.943),
                          (0.199, 0.129, 0.822, 0.922)):
        points.extend(((-x0, y, z0), (x0, y, z0), (x0, y, z1), (-x0, y, z1)))
    connect_rings(faces, start, 4)
    connect_rings(faces, start + 4, 4)
    faces.extend(tuple(start + i for i in tri) for tri in ((0, 2, 1), (0, 3, 2),
                                                          (8, 9, 10), (8, 10, 11)))


def joinery(obj, material, finish=False):
    points, faces = [], []
    for x0, x1 in ((-0.230, -0.153), (0.153, 0.230)):
        box(points, faces, x0, x1, -0.231, -0.153, 0.0, 0.430)
        box(points, faces, x0, x1, 0.161, 0.237, 0.0, 1.0)
    box(points, faces, -0.228, 0.228, -0.228, 0.228, 0.419, 0.474)
    for index in range(4):
        low = -SEAT + index * PITCH
        high = low + PITCH
        if finish and index == 0:
            low = -0.213
        box(points, faces, -SEAT, SEAT, low + (0.003 if index else 0),
            high - (0.003 if index < 3 else 0), 0.435, 0.483)
    if finish:
        box(points, faces, -SEAT, SEAT, -SEAT, -0.213, 0.413, 0.483)
    for low, high in ((0.771, 0.805), (0.940, 0.980)):
        box(points, faces, -0.154, 0.154, 0.166, 0.230, low, high)
    if finish:
        beveled_panel(points, faces)
    else:
        box(points, faces, -0.154, 0.154, 0.183, 0.222, 0.802, 0.943)
    replace_mesh(obj, points, faces, material)


def timber(point):
    x, y, z = point
    board = (y + SEAT) / PITCH
    number = math.floor(board)
    fine = hash_cell(math.floor(x * 84), math.floor(y * 81), math.floor(z * 78)) - 0.5
    seat = 0.418 < z < 0.484
    slat = z > 0.77 and abs(x) < 0.154
    if seat or slat:
        across = y if seat else z
        grain = hash_cell(math.floor(x * 25), math.floor(across * 98 + 0.33 * math.sin(x * 34)), 12) - 0.5
    else:
        grain = hash_cell(math.floor(z * 22), math.floor(x * 125 + y * 121), 6) - 0.5
    shade = grain * 0.103 + fine * 0.051 - max(0.0, 0.22 - z) * 0.18
    if seat:
        shade += (hash_cell(number, 18, 21) - 0.5) * 0.088
        if abs(y) < 0.223:
            joint = abs(board - round(board))
            shade -= 0.086 * max(0.0, 1 - joint / 0.10)
        shade -= 0.043 if z < 0.477 else 0
    elif slat:
        if 0.805 < z < 0.940:
            shade -= 0.056
            edge = min(abs(0.154 - abs(x)), z - 0.805, 0.940 - z)
            shade -= 0.035 * max(0.0, 1 - edge / 0.019)
        else:
            shade += 0.020
    else:
        shade -= 0.028
    return (0.409 + shade, 0.267 + shade * 0.86, 0.147 + shade * 0.71, 1.0)


def weathered_timber(point):
    x, y, z = point
    red, green, blue, alpha = timber(point)
    grain, height = mottling(point * 0.75)
    shade = (grain - 0.5) * 0.072 + height * 0.021
    if 0.802 < z < 0.943 and abs(x) < 0.154:
        shade += 0.07 if y < 0.191 else 0.018
    if y < -0.212 and 0.413 < z < 0.477:
        shade -= 0.035
    return (red - 0.058 + shade, green - 0.028 + shade * 0.81,
            blue - 0.007 + shade * 0.64, alpha)


if __name__ == "__main__":
    started = perf_counter()
    finish = sys.argv[-2:] == ["--", "weathered-finish"]
    name = "fu_chair_finish" if finish else NAME
    source = PROPS / NAME / (NAME + ".blend") if finish else SOURCE
    if finish:
        bpy.ops.wm.open_mainfile(filepath=str(source))
    else:
        bpy.ops.wm.read_factory_settings(use_empty=True)
        bpy.ops.import_scene.gltf(filepath=str(source))
    register()
    chair = bpy.data.objects["wood"]
    material = chair.data.materials[0]
    joinery(chair, material, finish=finish)
    sample = weathered_timber if finish else timber
    image_name = "Chair finished timber" if finish else "Chair inset timber and seat grain"
    bake(chair, material, sample=sample, tile=30, image_name=image_name)
    out = PROPS / name
    out.mkdir(exist_ok=True)
    select([chair], chair)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{name}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{name}.blend"))
    meta = json.loads(source.with_suffix(".json").read_text())
    description = ("Weathered timber, beveled inset and solid front seat rail" if finish
                   else "Inset back panel, thicker posts and four timber seat boards")
    meta.update(name=name, path=f"res://assets/props/{name}/{name}.glb", size=[0.478, 1.0, 0.478], score=0,
                triangles=len(chair.data.polygons), variant_of=meta["path"],
                describe=description)
    meta["parts"]["wood"] = "#bcbcbc"
    (out / f"{name}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
