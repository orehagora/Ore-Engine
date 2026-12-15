"""Fit the floor-trap game prop to the nine-spike reference."""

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
from model_editor_cliff_grass_lip import grain
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake
from model_editor_signpost_iron_pegs import capped_rings
from model_editor_splash_demo import select

SOURCE = LEVEL / "hz_spikes/hz_spikes.glb"
NAME = "hz_spikes_riveted_plate"
PLATE_HEIGHT = 0.107
SPIKE_X = (-0.390, 0, 0.390)
SPIKE_Y = (-0.375, 0, 0.375)
STUDS = tuple((i * 0.625, j * 0.579) for i in (-1, 0, 1)
              for j in (-1, 0, 1) if i or j)


def append_rings(points, faces, rings):
    vertices, triangles = capped_rings(rings)
    offset = len(points)
    points.extend(vertices)
    faces.extend(tuple(i + offset for i in triangle) for triangle in triangles)


def plate_mesh(obj):
    outline = ((-0.96, -1), (-1, -0.96), (-1, 0.96), (-0.96, 1),
               (0.96, 1), (1, 0.96), (1, -0.96), (0.96, -1))
    points, faces = [], []
    append_rings(points, faces, [[(x * width, y * length, z) for x, y in outline]
                                 for z, width, length in ((0, 0.696, 0.647),
                                                         (0.017, 0.700, 0.651),
                                                         (0.081, 0.700, 0.651),
                                                         (PLATE_HEIGHT, 0.682, 0.633))])
    angles = tuple(-math.tau * i / 8 for i in range(8))
    for x, y in STUDS:
        append_rings(points, faces, [[(x + r * math.cos(a), y + r * math.sin(a), z) for a in angles]
                                     for z, r in ((PLATE_HEIGHT - 0.004, 0.033),
                                                  (0.124, 0.033), (0.138, 0.024))])
    replace_mesh(obj, points, faces, obj.data.materials[0])


def spike_mesh(obj):
    points, faces = [], []
    corners = ((-1, -1), (1, -1), (1, 1), (-1, 1))
    tops = ((0.665, 0.653, 0.680), (0.692, 0.678, 0.688), (0.670, 0.696, 0.683))
    for col, x in enumerate(SPIKE_X):
        for row, y in enumerate(SPIKE_Y):
            lo = len(points)
            w = 0.103 + 0.004 * ((row + 2 * col) % 3)
            points.extend((x + w * dx, y + w * dy, PLATE_HEIGHT - 0.002) for dx, dy in corners)
            points.append((x + 0.009 * (row - 1), y - 0.005 * (col - 1), tops[col][row]))
            faces.extend((lo + i, lo + (i + 1) % 4, lo + 4) for i in range(4))
    replace_mesh(obj, points, faces, obj.data.materials[0])


def iron_finish(point, normal):
    x, y, z = point
    speck = grain(x * 61, y * 59, z * 75)
    patch = grain(x * 19, y * 21, z * 25)
    if z > PLATE_HEIGHT + 0.001:
        polish = 0.27 * max(0, normal.z) + 0.07 * speck
        return 0.235 + polish, 0.184 + polish * 0.90, 0.139 + polish * 0.74, 1
    seat = max(abs(x) / 0.7, abs(y) / 0.651)
    rim = 0.068 if seat > 0.85 else 0
    rust = max(0, patch + 0.4 * speck + 0.17)
    shade = 0.090 * speck + 0.058 * patch + rim + 0.035 * max(0, normal.z)
    return 0.17 + shade + 0.16 * rust, 0.152 + shade + 0.069 * rust, 0.150 + shade - 0.036 * rust, 1


def spike_finish(point, normal):
    x, y, z = point
    t = max(0, min(1, (z - PLATE_HEIGHT) / 0.57))
    pattern = grain(x * 31, y * 36, z * 30)
    scratches = grain(x * 80, y * 76, z * 104)
    face = 0.089 * (normal.y - normal.x)
    shade = 0.096 * pattern + 0.074 * scratches + face + 0.39 * t ** 1.6
    oxidation = (1 - t) ** 1.8 * max(0, 0.32 + pattern)
    return (0.194 + shade + 0.175 * oxidation, 0.192 + shade + 0.062 * oxidation,
            0.207 + shade - 0.032 * oxidation, 1)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    plate_mesh(parts["plate"])
    spike_mesh(parts["spikes"])
    for name, sample in (("plate", iron_finish), ("spikes", spike_finish)):
        obj = parts[name]
        bake(obj, obj.data.materials[0], tile=16, face_sample=sample, image_name=f"Floor trap {name}")
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["plate"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size,
                solid=[size[0], 0.72, size[2]], score=0, variant_of=meta["path"],
                reference="res://library/refs/hazards_ref.png", parts={name: "#bcbcbc" for name in parts},
                describe="Nine square-based steel spikes on a rusted, beveled plate with eight rivets",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
