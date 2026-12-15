"""Fit the stone brazier and replace crossed flame cards with angular tongues."""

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
from model_editor_round_hazard_inset_band import ring
from model_editor_sheep_wool import bake
from model_editor_signpost_iron_pegs import capped_rings
from model_editor_splash_demo import select

SOURCE = LEVEL / "hz_firepot/hz_firepot.glb"
FIRST = "hz_firepot_faceted_flame"
OPTIONS = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
BLOCK_RIM = "--block-rim" in OPTIONS
DEEP_RIM = BLOCK_RIM or "--deep-rim" in OPTIONS
SECOND = "hz_firepot_deep_rim"
NAME = "hz_firepot_block_rim" if BLOCK_RIM else SECOND if DEEP_RIM else FIRST
BED = (0.680, 0.335)
OPENING = (0.805, 0.396)
RIM = 0.844


def shell(obj, profile, floor=None):
    rings = [ring(radius, z) for z, radius in profile]
    count = len(rings[0])
    points = [point for layer in rings for point in layer]
    faces = []
    for layer in range(len(rings) - 1):
        for k in range(count):
            a = layer * count + k
            b = layer * count + (k + 1) % count
            faces.extend(((b, a, a + count), (b, a + count, b + count)))
    if floor is not None:
        center = len(points)
        points.append((0, 0, profile[0][0]))
        for k in range(count):
            edge = (k, (k + 1) % count)
            faces.append((center, *edge[::-1]) if floor == "up" else (center, *edge))
    replace_mesh(obj, points, faces, obj.data.materials[0])


def flames(obj):
    tongues = (
        ((0.676, 0.005, 0.028, 0.155), (0.865, -0.022, 0.022, 0.173),
         (1.075, 0.040, 0.041, 0.148), (1.243, 0.106, 0.048, 0.129),
         (1.387, 0.029, 0.054, 0.081), (1.527, -0.035, 0.065, 0.011)),
        ((0.676, -0.130, -0.055, 0.128), (0.856, -0.170, -0.059, 0.136),
         (1.022, -0.211, -0.057, 0.119), (1.098, -0.248, -0.042, 0.092),
         (1.281, -0.124, -0.038, 0.012)),
        ((0.676, 0.139, -0.083, 0.121), (0.858, 0.184, -0.060, 0.128),
         (1.025, 0.181, -0.058, 0.104), (1.125, 0.244, -0.050, 0.077),
         (1.303, 0.287, -0.024, 0.010)),
        ((0.676, -0.049, 0.152, 0.114), (0.941, -0.041, 0.178, 0.125),
         (1.103, -0.071, 0.184, 0.096), (1.290, -0.017, 0.166, 0.010)),
    )
    if DEEP_RIM:
        tongues = (
            ((0.676, 0.005, 0.028, 0.144), (0.865, -0.015, 0.022, 0.147),
             (1.060, 0.025, 0.048, 0.122), (1.196, 0.107, 0.067, 0.117),
             (1.374, 0.056, 0.069, 0.086), (1.526, -0.035, 0.090, 0.008)),
            ((0.676, -0.130, -0.055, 0.113), (0.866, -0.177, -0.065, 0.125),
             (1.015, -0.198, -0.071, 0.100), (1.100, -0.271, -0.065, 0.086),
             (1.312, -0.193, -0.084, 0.009)),
            ((0.676, 0.139, -0.083, 0.108), (0.858, 0.187, -0.073, 0.108),
             (1.018, 0.215, -0.090, 0.083), (1.105, 0.261, -0.087, 0.067),
             (1.239, 0.304, -0.083, 0.008)),
            ((0.676, -0.049, 0.152, 0.106), (0.923, -0.066, 0.171, 0.109),
             (1.117, -0.107, 0.192, 0.079), (1.313, -0.072, 0.249, 0.009)),
        )
    points, faces = [], []
    for index, tongue in enumerate(tongues):
        if BLOCK_RIM:
            fitted = []
            for z, x, y, radius in tongue:
                overlap = max(0, min(1, (1.17 - z) / 0.31))
                fitted.append((z, x * (1 - 0.23 * overlap), y * (1 - 0.19 * overlap),
                               radius * (1 + 0.12 * overlap)))
            tongue = fitted
        angles = [0.38 * index - math.tau * i / 5 for i in range(5)]
        rings = [[(x + radius * math.cos(a), y + 0.74 * radius * math.sin(a), z) for a in angles]
                 for z, x, y, radius in tongue]
        vertices, triangles = capped_rings(rings)
        offset = len(points)
        points.extend(vertices)
        faces.extend(tuple(i + offset for i in triangle) for triangle in triangles)
    replace_mesh(obj, points, faces, obj.data.materials[0])


def finish(point, normal, part):
    x, y, z = point
    coarse = grain(33 * x, 35 * y, 42 * z)
    dust = grain(77 * x, 74 * y, 71 * z)
    if part == "glow_flame":
        if BLOCK_RIM:
            block = grain(20 * x, 20 * y, 19 * z)
            orange = min(1, max(0, (z - 0.84) / 0.69))
            heat = math.exp(-((x + 0.069) / 0.136) ** 2 - ((y + 0.096) / 0.186) ** 2
                            - max(0, z - 0.845) / 0.172)
            heat = max(0, min(1, round((heat + 0.19 * block) * 10) / 10))
            face = 0.069 * normal.x + 0.042 * normal.y
            return (0.87 + 0.13 * heat + block * 0.105 - 0.059 * orange,
                    0.415 - 0.354 * orange + 0.51 * heat ** 1.73 + 0.13 * block + face,
                    0.007 + 0.43 * heat ** 5, 1)
        if DEEP_RIM:
            block = grain(21 * x, 22 * y, 22 * z)
            core = 1.02 - (z - 0.81) / 0.88 - 1.63 * math.hypot(x + 0.054, y + 0.095)
            heat = min(1, max(0, core + 0.21 * block - 0.095 * normal.x))
            heat = round(heat * 11) / 11
            return 0.71 + 0.29 * heat, 0.071 + 0.87 * heat ** 1.91, 0.006 + 0.49 * heat ** 6, 1
        heat = max(0, min(1, 1.1 - (z - 0.70) / 0.79 - 1.06 * math.hypot(x, y)))
        heat = min(1, max(0, heat + 0.12 * coarse - 0.085 * normal.x))
        return 0.77 + 0.23 * heat, 0.058 + 0.91 * heat ** 1.34, 0.009 + 0.53 * heat ** 4, 1
    if part == "glow_embers":
        hot = max(0, coarse + 0.21 + dust * 0.29)
        return 0.194 + 0.80 * hot, 0.032 + 0.41 * hot, 0.013 + 0.12 * hot, 1
    if part == "inside":
        shade = 0.024 * coarse + 0.022 * dust + 0.065 * max(0, (z - 0.74) / 0.07)
        return 0.080 + shade, 0.061 + shade * 0.81, 0.046 + shade * 0.67, 1
    if DEEP_RIM:
        block = grain(37 * x, 38 * y, 37 * z)
        lip = 0.108 if z > 0.677 else 0
        edge = 0.081 * max(0, 1 - abs(z - 0.824) / 0.038)
        shadow = 0.114 * max(0, 1 - abs(z - 0.64) / 0.077)
        waist = 0.089 * max(0, 1 - abs(z - 0.35) / 0.17)
        light = 0.072 * max(0, normal.z) - 0.054 * max(0, normal.x)
        shade = 0.16 * block + 0.021 * dust + lip + edge + light - shadow - waist
        if BLOCK_RIM and z >= 0.679:
            # Two stone blocks per octagonal face, lined up on the top and front.
            sector = (math.atan2(y, x) - math.pi / 8) * 16 / math.tau
            joint = max(0, 1 - abs(sector - round(sector)) / 0.11)
            cut = grain(math.floor(sector), 53, 61)
            shade += 0.11 * cut - 0.116 * joint
        return 0.235 + shade, 0.205 + shade * 0.94, 0.184 + shade * 0.88, 1
    light = 0.096 * max(0, normal.z) - 0.037 * max(0, normal.x)
    rim = 0.097 * max(0, min(1, (z - 0.675) / 0.094))
    waist = 0.080 * max(0, 1 - abs(z - 0.346) / 0.134)
    soot = 0.093 * max(0, -normal.z)
    shade = 0.127 * coarse + 0.067 * dust + light + rim - waist - soot
    return 0.243 + shade, 0.218 + shade * 0.94, 0.188 + shade * 0.90, 1


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    if DEEP_RIM:
        base = SECOND if BLOCK_RIM else FIRST
        bpy.ops.wm.open_mainfile(filepath=str(LEVEL / base / f"{base}.blend"))
    else:
        bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    if BLOCK_RIM:
        changed = ("stone", "glow_flame")
    elif DEEP_RIM:
        shell(parts["stone"], ((0, 0.442), (0.045, 0.465), (0.199, 0.394),
                               (0.284, 0.347), (0.344, 0.339), (0.622, 0.462),
                               (0.679, 0.535), (0.784, 0.547), (RIM, 0.514),
                               (RIM, 0.431), OPENING), floor="down")
        changed = ("stone", "glow_flame")
    else:
        shell(parts["stone"], ((0, 0.413), (0.032, 0.448), (0.216, 0.373),
                               (0.303, 0.321), (0.373, 0.331), (0.632, 0.483),
                               (0.686, 0.530), (0.768, 0.540), (RIM, 0.509),
                               (RIM, 0.445), OPENING), floor="down")
        shell(parts["inside"], (OPENING, (0.746, 0.376), BED))
        shell(parts["glow_embers"], (BED,), floor="up")
        changed = parts
    flames(parts["glow_flame"])
    for name in changed:
        obj = parts[name]
        bake(obj, obj.data.materials[0], tile=16, image_name=f"Fire bowl {name}",
             face_sample=lambda point, normal: finish(point, normal, name))
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["stone"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], reference="res://library/refs/hazards_ref.png",
                describe="Stone brazier with a wide beveled rim, soot-dark bowl, and faceted flame tongues",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
