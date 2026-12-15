"""Round the barrel silhouette and seat bevelled hoops on the new profile."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_barrel_staves import CENTER_Y, lid_color, make_fasteners, staves
from model_editor_chest_ironwork import LEVEL, connect_rings
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "c_barrel_staves/c_barrel_staves.blend"
NAME = "c_barrel_profile"
COUNT = 14
PROFILE = ((0.0, 0.285), (0.11, 0.325), (0.19, 0.356), (0.288, 0.384), (0.49, 0.415),
           (0.68, 0.392), (0.735, 0.378), (0.823, 0.353), (0.90, 0.325), (0.98, 0.295))
BANDS = ((0.190, 0.288), (0.735, 0.823))


def add_ring(points, z, radius):
    for index in range(COUNT):
        angle = -math.pi * 0.5 + index * math.tau / COUNT
        points.append((radius * math.cos(angle), CENTER_Y + radius * math.sin(angle), z))


def radius_at(z):
    for (low, inner), (high, outer) in zip(PROFILE, PROFILE[1:]):
        if z <= high:
            return inner + (outer - inner) * (z - low) / (high - low)
    raise ValueError("Hoop lies outside the barrel profile")


def hull(obj, material):
    points, faces = [], []
    for index, (z, radius) in enumerate(PROFILE):
        if index:
            connect_rings(faces, len(points) - COUNT, COUNT)
        add_ring(points, z, radius)
    faces.extend((0, i + 1, i) for i in range(1, COUNT - 1))
    replace_mesh(obj, points, faces, material)


def hoops(obj, material):
    points, faces = [], []
    for low, high in BANDS:
        start = len(points)
        for z, thickness in ((low, 0.010), (low + 0.009, 0.024), (high - 0.009, 0.024), (high, 0.010)):
            add_ring(points, z, radius_at(z) + thickness)
        for ring in range(3):
            connect_rings(faces, start + ring * COUNT, COUNT)
    replace_mesh(obj, points, faces, material)


def lid(obj, material):
    points, faces = [], []
    for index, (z, radius) in enumerate(((0.974, 0.298), (0.985, 0.298), (0.985, 0.260), (0.919, 0.260))):
        if index:
            connect_rings(faces, len(points) - COUNT, COUNT)
        add_ring(points, z, radius)
    start = len(points) - COUNT
    faces.extend((start, start + i, start + i + 1) for i in range(1, COUNT - 1))
    replace_mesh(obj, points, faces, material)


def iron(point):
    x, y, z = point
    grain = hash_cell(math.floor(x * 67), math.floor(y * 67), math.floor(z * 74)) - 0.5
    top = min(abs(z - high) for _, high in BANDS)
    low = min(abs(z - bottom) for bottom, _ in BANDS)
    shade = grain * 0.071 + 0.081 * max(0.0, 1 - top / 0.019)
    shade -= 0.024 * max(0.0, 1 - low / 0.014)
    return (0.203 + shade, 0.180 + shade, 0.168 + shade, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name, geometry, sampler, tile in (("wood", hull, staves, 24), ("hoops", hoops, iron, 22),
                                          ("lid", lid, lid_color, 32)):
        obj = parts[name]
        material = obj.data.materials[0]
        geometry(obj, material)
        bake(obj, material, sample=sampler, tile=tile, image_name="Barrel rounded " + name)
    make_fasteners(parts["hoops"], parts["rivets"].data.materials[0],
                   bands=tuple((low + 0.009, high - 0.009) for low, high in BANDS),
                   offsets=(0.50,), obj=parts["rivets"])
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["wood"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vert.co for obj in parts.values() for vert in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Rounder cask with beveled riveted hoops")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
