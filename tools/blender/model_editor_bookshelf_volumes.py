"""Fill the existing bookcase with varied, labeled timber-shelf volumes."""

import json
import math
import sys
from dataclasses import dataclass
from functools import partial
from pathlib import Path
from time import perf_counter

import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_crate_top import box
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

PROPS = Path(__file__).resolve().parents[2] / "assets/props"
SOURCE = PROPS / "fu_bookshelf_refined/fu_bookshelf_refined.glb"
NAME = "fu_bookshelf_volumes"
LEVELS = (0.089, 0.525, 0.960, 1.396)
COLORS = {
    "books_red": (0.383, 0.139, 0.106),
    "books_blue": (0.143, 0.243, 0.412),
    "books_green": (0.163, 0.277, 0.165),
    "books_yellow": (0.403, 0.313, 0.116),
}
ORDERS = ("yrgrbybgr", "gbrgyrrby", "ybgrbgyrg", "rbyrgbygr")


@dataclass(frozen=True)
class Volume:
    x0: float
    x1: float
    front: float
    bottom: float
    top: float
    lean: float
    serial: int


def arrange():
    volumes = {name: [] for name in COLORS}
    for row, (bottom, order) in enumerate(zip(LEVELS, ORDERS)):
        next_x = -0.515
        for i, letter in enumerate(order):
            serial = 10 * row + i
            width = 0.086 + 0.033 * hash_cell(serial, 5, 3)
            height = 0.245 + 0.095 * hash_cell(serial, 8, 7)
            front = -0.130 + 0.057 * hash_cell(serial, 2, 6)
            lean = -0.19 if row == 2 and i == len(order) - 1 else 0.0
            if lean:
                next_x += 0.047
            end = min(0.521, next_x + width)
            if end - next_x < 0.055:
                break
            name = next(name for name in COLORS if name[6] == letter)
            volumes[name].append(Volume(next_x, end, front, bottom, bottom + height, lean, serial))
            next_x = end + (0.009 if i % 4 else 0.013)
    return volumes


def make_books(obj, material, volumes):
    points, faces = [], []
    for book in volumes:
        start = len(points)
        box(points, faces, book.x0, book.x1, book.front, 0.117, book.bottom, book.top)
        for i in range(start, len(points)):
            x, y, z = points[i]
            points[i] = x + book.lean * (z - book.bottom), y, z
    replace_mesh(obj, points, faces, material)


def paint_book(point, volumes, pigment):
    x, y, z = point
    book = next((b for b in volumes if b.bottom - 0.001 < z < b.top + 0.001
                 and b.x0 - 0.001 < x - b.lean * (z - b.bottom) < b.x1 + 0.001), None)
    if book is None:
        return (*pigment, 1.0)
    x -= book.lean * (z - book.bottom)
    u, v = (x - book.x0) / (book.x1 - book.x0), (z - book.bottom) / (book.top - book.bottom)
    grain = (hash_cell(math.floor(x * 87), math.floor(y * 82), math.floor(z * 74)) - 0.5) * 0.055
    shadow = -0.058 * max(0.0, 1.0 - min(u, 1.0 - u) / 0.17)
    shadow -= 0.05 * max(0.0, (0.26 - v) / 0.26)
    variation = (hash_cell(book.serial, 13, 4) - 0.5) * 0.086
    shade = grain + shadow + variation
    if y > book.front + 0.025 and v > 0.976 and 0.08 < u < 0.92:
        return (0.473 + grain, 0.400 + grain, 0.282 + grain, 1.0)
    if y < book.front + 0.006:
        label = book.serial % 4
        if label in (0, 1) and 0.16 < u < 0.84 and 0.54 + 0.038 * label < v < 0.64 + 0.038 * label:
            return (0.476 + grain, 0.416 + grain, 0.286 + grain, 1.0)
        if label != 3 and (abs(v - 0.78) < 0.014 or abs(v - 0.17) < 0.011):
            shade += 0.063
    return tuple(channel + shade for channel in pigment) + (1.0,)


def paint_wood(point):
    x, y, z = point
    side = abs(x) > 0.542
    face = side or abs(y - 0.155) < 0.003
    along, across = (z, y if side else x) if face else (x, z)
    grain = hash_cell(math.floor(along * 18),
                      math.floor(across * 79 + 0.3 * math.sin(along * 27)), 14) - 0.5
    fleck = hash_cell(math.floor(x * 66), math.floor(y * 67), math.floor(z * 69)) - 0.5
    shade = grain * 0.098 + fleck * 0.046
    if abs(y - 0.155) < 0.003 and abs(x) < 0.547 and 0.087 < z < 1.831:
        shade -= 0.119
    elif y < -0.159 and not side:
        shade += 0.021
    shade -= max(0.0, 0.19 - z) * 0.21
    return (0.355 + shade, 0.233 + shade * 0.87, 0.128 + shade * 0.67, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name, volumes in arrange().items():
        obj = parts[name]
        material = obj.data.materials[0]
        make_books(obj, material, volumes)
        sampler = partial(paint_book, volumes=volumes, pigment=COLORS[name])
        bake(obj, material, sample=sampler, tile=18, image_name="Bookshelf " + name)
    wood = parts["wood"]
    bake(wood, wood.data.materials[0], sample=paint_wood, tile=62, image_name="Bookshelf walnut")
    out = PROPS / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), wood)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/props/{NAME}/{NAME}.glb", score=0, triangles=triangles,
                variant_of=meta["path"], describe="Varied labeled book spines in a shaded timber case")
    meta["parts"].update({name: "#bcbcbc" for name in parts})
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
