"""Fit the flower clump with rounded petals, pollen centers and layered leaves."""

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
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import grain, world
from model_editor_horse_saddle import replace_mesh
from model_editor_sack_cloth import tube
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_flowers_fit4/na_flowers_fit4.glb"
NAME = "na_flowers_rounded"
BLOOMS = (
    ("petal_white", (-0.30, 0.09, 0.69), 0.150, 0.26, 0.27),
    ("petal_pink", (0.014, -0.11, 0.905), 0.157, -0.11, 0.18),
    ("petal_purple", (0.303, 0.01, 0.665), 0.154, -0.18, 0.24),
    ("petal_pink", (0.038, 0.22, 0.459), 0.167, 0.13, 0.36),
)
PETAL_TONES = {"petal_white": (0.68, 0.58, 0.43), "petal_pink": (0.56, 0.208, 0.302),
               "petal_purple": (0.351, 0.226, 0.55)}


def fan(points, faces, rim, hub, reverse=False):
    start = len(points)
    points.extend(rim)
    center = len(points)
    points.append(hub)
    for i in range(len(rim)):
        a, b = start + i, start + (i + 1) % len(rim)
        faces.append((center, b, a) if reverse else (center, a, b))


def petals_for(points, faces, center, radius, side, upward, index):
    forward = side.cross(upward)
    for i in range(5):
        angle = (i + index * 0.17) * math.tau / 5 + math.pi / 2
        direction = side * math.cos(angle) + upward * math.sin(angle)
        tangent = -side * math.sin(angle) + upward * math.cos(angle)
        length = radius * (0.94 + 0.13 * hash_cell(i, index, 117))
        lip = ((0.16, -0.15), (0.47, -0.32), (0.78, -0.36), (0.97, -0.19),
               (1.01, 0.055), (0.90, 0.27), (0.66, 0.36), (0.40, 0.27), (0.16, 0.12))
        rim = [center + length * (direction * t + tangent * u + forward * (t * t * 0.115))
               for t, u in lip]
        hub = center + length * (0.63 * direction - 0.102 * forward)
        fan(points, faces, rim, hub)


def pollen_for(points, faces, center, radius, side, upward):
    forward = side.cross(upward)
    hub = center + forward * 0.021
    rim = [center + (side * math.cos(i * math.tau / 9) + upward * math.sin(i * math.tau / 9))
           * radius * (0.24 + 0.034 * hash_cell(i, 4, 29)) for i in range(9)]
    fan(points, faces, rim, hub)


def foliage(points, faces):
    for i in range(23):
        angle = i * 2.399 + 0.17
        dx, dy = math.cos(angle), math.sin(angle)
        raised = i >= 11
        length = (0.44 if raised else 0.56) * (0.82 + hash_cell(i, 51, 3) * 0.35)
        width = (0.198 if raised else 0.216) * (0.8 + hash_cell(i, 74, 3) * 0.29)
        base = 0.035 + (0.075 if raised else 0)
        rise = (0.35 if raised else 0.13) * (0.77 + 0.41 * hash_cell(i, 4, 42))
        outline = ((0, 0), (0.31, -0.66), (0.51, -1), (0.74, -0.60),
                   (1, 0), (0.76, 0.67), (0.49, 0.95), (0.19, 0.49))
        rim = [Vector(world((dx * (length * t + 0.025) - dy * width * u * 0.57,
                             dy * (length * t + 0.025) * 0.79 + dx * width * u * 0.57,
                             base + rise * (0.53 * t + 0.52 * math.sin(math.pi * t)))))
               for t, u in outline]
        center = Vector(world((dx * length * 0.55, dy * length * 0.44,
                               base + rise * 0.83 + 0.039)))
        fan(points, faces, rim, center, reverse=True)


def build(parts):
    geometry = {key: ([], []) for key in parts}
    centers = {key: [] for key in PETAL_TONES}
    for i, (color, pos, radius, turn, tilt) in enumerate(BLOOMS):
        center = Vector(world(pos))
        side = Vector(world((math.cos(turn), math.sin(turn), 0)))
        upward = Vector(world((-math.sin(turn) * tilt, math.cos(turn) * tilt, 1))).normalized()
        petals_for(*geometry[color], center, radius, side, upward, i)
        pollen_for(*geometry["centre"], center, radius, side, upward)
        x, y, z = pos
        path = [world((x * 0.12, y * 0.16, 0)), world((x * 0.59 - 0.028, y * 0.55, z * 0.44)),
                world((x * 0.92, y * 0.83, z * 0.79)), tuple(center)]
        tube(*geometry["stems"], path, (0.016, 0.017, 0.013, 0.010), (0, 1, 0))
        centers[color].append((center, radius))
    foliage(*geometry["leaves"])
    for key, (points, faces) in geometry.items():
        obj = parts[key]
        replace_mesh(obj, points, faces, obj.data.materials[0])
        obj.data.materials[0].use_backface_culling = False
    return centers


def leaf_paint(point, normal):
    x, y, z = point
    macro = grain(x * 16 + y * 6, y * 17 - z * 4, z * 17)
    fleck = grain(x * 39, y * 43, z * 45)
    shade = 0.147 * macro + 0.081 * fleck + 0.042 * normal.z + min(z, 0.29) * 0.095
    return 0.113 + shade, 0.237 + shade, 0.047 + shade * 0.43, 1


def petal_paint(color, centers):
    tone = PETAL_TONES[color]

    def sample(point, normal):
        x, y, z = point
        radial = min((point - center).length / radius for center, radius in centers)
        clump = grain(x * 47, y * 49, z * 43)
        light = grain(x * 83, y * 72, z * 85)
        shade = 0.108 * clump + 0.033 * light - max(0, 0.47 - radial) * 0.20
        shine = 0.081 * max(0, radial - 0.44) + 0.022 * normal.z
        return (*(component + shade + shine for component in tone), 1)

    return sample


def pollen(point):
    s = grain(point.x * 119, point.y * 104, point.z * 109)
    return 0.66 + s * 0.23, 0.448 + s * 0.27, 0.064 + s * 0.047, 1


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    centers = build(parts)
    for name, obj in parts.items():
        material = obj.data.materials[0]
        if name in PETAL_TONES:
            bake(obj, material, tile=17, face_sample=petal_paint(name, centers[name]), image_name=name)
        elif name == "centre":
            bake(obj, material, tile=10, sample=pollen, image_name="Yellow pollen grains")
        else:
            bake(obj, material, tile=14, face_sample=leaf_paint, image_name=f"Deep green {name}")
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["leaves"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], reference="res://library/refs/terrain_ref.png",
                describe="Four rounded wildflowers with yellow pollen and layered broad leaves",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
