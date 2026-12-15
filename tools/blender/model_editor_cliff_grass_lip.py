"""Fit the grassy cliff with continuous rock ribs and an irregular turf lip."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_cliff/na_cliff.glb"
NAME = "na_cliff_grass_lip"
COS = math.sqrt(0.75)
# Screen-horizontal and depth toward the review camera. Counterclockwise in Blender.
# Each column has a separately fitted foot and turf edge.
COLUMNS = (
    ((-1.46, -0.28), (-1.34, -0.33, 2.63), 0.16),
    ((-1.45, 0.19), (-1.35, 0.22, 2.69), 0.25),
    ((-1.16, 0.64), (-1.15, 0.62, 2.72), 0.14),
    ((-0.85, 0.88), (-0.55, 0.77, 2.79), 0.26),
    ((-0.67, 0.73), (-0.18, 0.48, 2.79), 0.11),
    ((-0.16, 0.83), (0.31, 0.65, 2.84), 0.30),
    ((0.10, 0.66), (0.54, 0.41, 2.88), 0.14),
    ((0.60, 0.57), (0.94, 0.47, 2.96), 0.28),
    ((0.93, 0.46), (1.14, 0.29, 3.00), 0.16),
    ((1.48, 0.11), (1.38, 0.01, 3.03), 0.19),
    ((1.50, -0.42), (1.44, -0.37, 3.01), 0.13),
    ((1.09, -0.72), (1.05, -0.77, 2.99), 0.19),
    ((0.27, -0.86), (0.33, -0.88, 2.98), 0.15),
    ((-0.63, -0.76), (-0.57, -0.78, 2.84), 0.23),
    ((-1.16, -0.58), (-1.12, -0.59, 2.71), 0.18),
)


def world(point):
    x, depth, z = point
    return COS * x + 0.5 * depth, 0.5 * x - COS * depth, z


def strip(rows):
    count = len(rows[0])
    faces = []
    for row in range(len(rows) - 1):
        for i in range(count):
            a, b = row * count + i, row * count + (i + 1) % count
            c, d = b + count, a + count
            faces.extend(((a, b, d), (b, c, d)))
    return [world(point) for row in rows for point in row], faces


def cliff_geometry(parts):
    foot, waist, lip_bottom, lip_top = [], [], [], []
    for i, ((bx, by), (x, y, z), turf) in enumerate(COLUMNS):
        z -= 0.32 * max(0.0, y)
        foot.append((bx, by, 0))
        waist.append((0.53 * bx + 0.47 * x - 0.04, 0.52 * by + 0.48 * y - 0.025,
                      z * (0.43 + 0.075 * math.sin(2.1 * i))))
        lip_bottom.append((x * 1.008, y * 1.015, z - turf))
        lip_top.append((x * 1.014, y * 1.027, z))
    for name, rows in (("rock", (foot, waist, lip_bottom)), ("grass_side", (lip_bottom, lip_top))):
        points, faces = strip(rows)
        if name == "rock":
            points.append(world((0, 0, 0)))
            faces.extend((len(points) - 1, (i + 1) % len(foot), i) for i in range(len(foot)))
        replace_mesh(parts[name], points, faces, parts[name].data.materials[0])
    points, faces = strip((lip_top,))
    points.append(world((0.08, -0.02, 2.85)))
    faces.extend((i, (i + 1) % len(lip_top), len(lip_top)) for i in range(len(lip_top)))
    replace_mesh(parts["grass_top"], points, faces, parts["grass_top"].data.materials[0])


def grain(x, y, z):
    return hash_cell(math.floor(x), math.floor(y), math.floor(z)) - 0.5


def stone(point, normal):
    x, y, z = point
    across = COS * x + 0.5 * y
    streak = grain((across - z * 0.19 + 0.033 * math.sin(z * 8)) * 14, y * 12, z * 4.6)
    chip = grain(x * 23 + z * 8, y * 22, z * 20)
    grit = grain(x * 53, y * 52, z * 48)
    side = COS * normal.x + 0.5 * normal.y
    shade = -0.097 * side + 0.028 * normal.z + 0.104 * streak + 0.147 * chip + 0.056 * grit
    soil = max(0.0, min(1.0, (z - 2.36) * 2.1))
    warm_seam = max(0.0, chip) * 0.085
    return (0.250 + shade + 0.044 * soil + warm_seam, 0.226 + shade + 0.017 * soil + warm_seam * 0.55,
            0.204 + 0.92 * shade - 0.016 * soil, 1.0)


def turf(point, edge=False):
    x, y, z = point
    patches = grain(x * 10 - 2 * y, y * 11 + z * 3, z * 6)
    blades = grain(x * 24, y * 26, z * 29)
    shade = 0.137 * patches + 0.104 * blades - (0.081 if edge else 0)
    return (0.265 + shade, 0.359 + shade, 0.079 + shade * 0.41, 1)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    cliff_geometry(parts)
    rock, side, top = (parts[name] for name in ("rock", "grass_side", "grass_top"))
    bake(rock, rock.data.materials[0], tile=28, image_name="Weathered mineral ribs", face_sample=stone)
    bake(side, side.data.materials[0], sample=lambda point: turf(point, edge=True),
         tile=18, image_name="Shadowed turf lip")
    bake(top, top.data.materials[0], sample=turf, tile=26, image_name="Olive turf cover")
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), rock)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vertex.co for obj in parts.values() for vertex in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0, size=size,
                triangles=sum(len(obj.data.polygons) for obj in parts.values()), variant_of=meta["path"],
                reference="res://library/refs/terrain_ref.png",
                describe="Angled cliff with long mineral ribs and an uneven overhanging turf lip")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
