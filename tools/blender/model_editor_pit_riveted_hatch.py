"""Fit a wooden floor hatch with recessed boards and a complete iron pull."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_bumper_mounting_studs import circular_profile
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import grain
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake
from model_editor_signpost_iron_pegs import capped_rings
from model_editor_splash_demo import select

SOURCE = LEVEL / "hz_pit/hz_pit.glb"
NAME = "hz_pit_riveted_hatch"
STUDS = ((-0.631, -0.619), (0.631, -0.619), (-0.631, 0.619), (0.631, 0.619),
         (-0.631, 0), (0.631, 0))


def rectangle(x, y, z, x_half, y_half, bevel):
    dx, dy = x_half, y_half
    return [(x + u, y + v, z) for u, v in
            ((-dx + bevel, -dy), (-dx, -dy + bevel), (-dx, dy - bevel),
             (-dx + bevel, dy), (dx - bevel, dy), (dx, dy - bevel),
             (dx, -dy + bevel), (dx - bevel, -dy))]


def solid(points, faces, rings):
    vertices, triangles = capped_rings(rings)
    start = len(points)
    points.extend(vertices)
    faces.extend(tuple(start + i for i in face) for face in triangles)


def frame(obj):
    points, faces = [], []
    profile = ((0, 0.687), (0.015, 0.700), (0.104, 0.700), (0.131, 0.683),
               (0.131, 0.576), (0.108, 0.562), (0.038, 0.562))
    count = 8
    for z, width in profile:
        points.extend(rectangle(0, 0, z, width, width, 0.022))
    for layer in range(len(profile) - 1):
        for k in range(count):
            a = layer * count + k
            b = layer * count + (k + 1) % count
            faces.extend(((b, a, a + count), (b, a + count, b + count)))
    for start, z, top in ((0, 0, False), ((len(profile) - 1) * count, 0.038, True)):
        center = len(points)
        points.append((0, 0, z))
        for k in range(count):
            a, b = start + k, start + (k + 1) % count
            faces.append((center, b, a) if top else (center, a, b))
    for x, y in STUDS:
        rings = circular_profile(((0.128, 0.037), (0.143, 0.037), (0.157, 0.026)), 7, (x, y))
        solid(points, faces, rings)
    replace_mesh(obj, points, faces, obj.data.materials[0])


def planks(obj):
    points, faces = [], []
    boundaries = (-0.566, -0.291, -0.022, 0.283, 0.566)
    for i, (left, right) in enumerate(zip(boundaries, boundaries[1:])):
        x = (left + right) / 2
        half_width = (right - left) / 2 - 0.003
        height = (0.108, 0.111, 0.107, 0.110)[i]
        rings = [rectangle(x, 0, 0.036, half_width, 0.563, 0.008),
                 rectangle(x, 0, height - 0.013, half_width, 0.563, 0.008),
                 rectangle(x + 0.001, 0, height, half_width - 0.007, 0.558, 0.009)]
        solid(points, faces, rings)
    replace_mesh(obj, points, faces, obj.data.materials[0])


def pull(obj):
    points, faces = [], []
    for x, y, width, depth, ground, top in (
        (-0.006, -0.170, 0.057, 0.059, 0.107, 0.144),
        (-0.006, -0.199, 0.035, 0.023, 0.141, 0.178),
    ):
        solid(points, faces, [rectangle(x, y, z, width - bevel, depth - bevel, 0.010)
                              for z, bevel in ((ground, 0), (top - 0.009, 0), (top, 0.007))])
    start = len(points)
    sides, section = 10, 5
    for i in range(sides):
        a = math.tau * i / sides
        ca, sa = math.cos(a), math.sin(a)
        for j in range(section):
            b = math.tau * j / section
            tube = 0.020 * math.cos(b)
            points.append((-0.006 + (0.108 + tube) * ca, -0.287 + (0.099 + tube) * sa,
                           0.145 + 0.024 * sa + 0.018 * math.sin(b)))
    for i in range(sides):
        for j in range(section):
            a = start + i * section + j
            b = start + (i + 1) % sides * section + j
            c = start + i * section + (j + 1) % section
            d = start + (i + 1) % sides * section + (j + 1) % section
            faces.extend(((a, b, c), (b, d, c)))
    replace_mesh(obj, points, faces, obj.data.materials[0])


def finish(point, normal, part):
    x, y, z = point
    patch = grain(24 * x, 23 * y, 28 * z)
    fleck = grain(58 * x, 54 * y, 66 * z)
    up = max(0, normal.z)
    if part == "planks":
        across = x + 0.009 * math.sin(13 * y + 11 * x)
        fiber = grain(160 * across, 17 * y, 27 * z)
        streak = grain(51 * across, 8 * y, 37 * z)
        panel = grain((0 if x < -0.291 else 1 if x < -0.022 else 2 if x < 0.283 else 3), 25, 29)
        edge = min(abs(x - boundary) for boundary in (-0.566, -0.291, -0.022, 0.283, 0.566))
        seam = min(1, edge / 0.042)
        tone = 0.125 * fiber + 0.122 * streak + 0.083 * patch + 0.071 * panel
        tone += 0.132 * up * seam - 0.020 * min(1, abs(y) / 0.563)
        return 0.226 + tone, 0.135 + 0.77 * tone, 0.066 + 0.52 * tone, 1
    tone = 0.092 * fleck + 0.103 * patch + 0.104 * up
    if part == "frame" and z > 0.133:
        return 0.351 + tone, 0.284 + tone, 0.226 + tone, 1
    if part == "handle":
        tone += 0.047 * abs(normal.x) + 0.068 * up
        return 0.166 + tone, 0.155 + tone, 0.144 + tone, 1
    rust = max(0, patch + 0.22) * 0.15
    edge = 0.04 * max(0, 1 - abs(z - 0.111) / 0.045)
    return 0.121 + tone + rust + edge, 0.107 + tone + edge, 0.103 + tone - 0.23 * rust + edge, 1


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    frame(parts["frame"])
    planks(parts["planks"])
    pull(parts["handle"])
    for name, obj in parts.items():
        bake(obj, obj.data.materials[0], tile=24 if name == "planks" else 16, image_name=f"Hatch {name}",
             face_sample=lambda point, normal: finish(point, normal, name))
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["frame"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], reference="res://library/refs/hazards_ref.png",
                parts={name: "#bcbcbc" for name in parts},
                describe="Wooden hatch with recessed planks, a beveled iron frame, six studs, and a ring pull",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
