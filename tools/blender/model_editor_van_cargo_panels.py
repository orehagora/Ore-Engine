"""Fit the yellow delivery van's glazing, arches, and cargo trim."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_car_panel_fit import box, finish as car_finish, loft, mesh_copy, refinish_wheel
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import grain
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

PROPS = LEVEL.parent / "props"
SOURCE = PROPS / "v_van/v_van.glb"
NAME = "v_van_cargo_panels"


def bodywork(obj, axles):
    points, faces = mesh_copy(obj, lambda p: p.z >= 0.989 and p.y < 1.62)
    stations = [(-2.05, 0.858, 0.337), (-1.95, 0.884, 0.301)]
    profile = ((-0.552, 0.296), (-0.491, 0.607), (-0.394, 0.805), (-0.222, 0.927),
               (0, 0.986), (0.222, 0.927), (0.394, 0.805), (0.491, 0.607), (0.552, 0.296))
    for axle in axles:
        stations.extend((axle + d, 0.913 if z > 0.31 else 0.886, z) for d, z in profile)
    stations.extend(((1.82, 0.880, 0.300), (1.95, 0.850, 0.327)))
    rings = []
    for y, width, lower in sorted(stations):
        front = max(0, (y - 1.55) / 0.40)
        top = 1.010 - 0.086 * front
        lower = min(lower, top - 0.022)
        shoulder = max(lower + 0.009, top - 0.078)
        inset = min(0.869 - 0.022 * front, width - 0.011)
        section = [(-0.625, y, lower + 0.021), (-width + 0.024, y, lower), (-width, y, shoulder),
                   (-inset, y, top), (inset, y, top), (width, y, shoulder),
                   (width - 0.024, y, lower), (0.625, y, lower + 0.021)]
        rings.append(section[::-1])
    loft(points, faces, rings)
    replace_mesh(obj, points, faces, obj.data.materials[0])


def windows(obj):
    old, old_faces = mesh_copy(obj)
    faces = [face for face in old_faces if min(old[i].x for i in face) < 0 < max(old[i].x for i in face)]
    indices = {index: offset for offset, index in enumerate(sorted({i for face in faces for i in face}))}
    points = []
    for index in indices:
        x, y, z = old[index]
        change = (1.534 - z) * 0.30
        points.append((0.990 * x, y - 0.516 * change, z + change))
    faces = [tuple(indices[i] for i in face) for face in faces]
    for side in (-1, 1):
        start = len(points)
        for y, z in ((0.548, 1.219), (1.287, 1.219), (0.945, 1.846), (0.548, 1.846)):
            x = side * (0.869 - 0.060 * (z - 0.99) / 1.26)
            points.append((x, y, z))
        for face in ((start, start + 1, start + 2), (start, start + 2, start + 3)):
            faces.append(face if side > 0 else face[::-1])
    replace_mesh(obj, points, faces, obj.data.materials[0])


def trim(parts):
    obj = parts["bumper"]
    points, faces = mesh_copy(obj, lambda p: abs(p.y) < 1.58)
    for low_y, high_y in ((1.875, 2.109), (-2.164, -1.971)):
        rings = []
        for z, w, inset in ((0.215, 0.85, 0.022), (0.248, 0.932, 0.006),
                            (0.432, 0.932, 0), (0.476, 0.905, 0.013)):
            a, b = low_y + inset, high_y - inset
            rings.append([(-w + 0.046, a, z), (-w, a + 0.038, z), (-w, b - 0.038, z),
                          (-w + 0.046, b, z), (w - 0.046, b, z), (w, b - 0.038, z),
                          (w, a + 0.038, z), (w - 0.046, a, z)])
        loft(points, faces, rings)
    for side in (-1, 1):
        for y, z, span in ((0.594, 1.135, 0.137), (-0.083, 1.109, 0.100)):
            a, b = sorted((side * 0.850, side * 0.885))
            box(points, faces, (a, y - span / 2, z), (b, y + span / 2, z + 0.046))
    replace_mesh(obj, points, faces, obj.data.materials[0])
    obj = parts["grille"]
    points, faces = [], []
    box(points, faces, (-0.372, 1.950, 0.534), (0.372, 1.984, 0.755))
    for z in (0.558, 0.615, 0.670, 0.725):
        box(points, faces, (-0.361, 1.975, z - 0.010), (0.361, 2.002, z + 0.008))
    replace_mesh(obj, points, faces, obj.data.materials[0])


def finish(point, normal, part, wheel):
    x, y, z = point
    patch = grain(x * 17, y * 20, z * 21)
    fleck = grain(x * 49, y * 52, z * 46)
    speck = 0.095 * patch + 0.043 * fleck
    if part == "body":
        dirt = 0.109 * max(0, 1 - (z - 0.30) / 0.77)
        light = 0.059 * max(0, normal.z) - 0.025 * abs(normal.x)
        seam = 0
        if abs(normal.x) > 0.75 and 0.40 < z < 2.03:
            door = min(abs(y - 0.465), abs(y + 1.644), abs(y + 0.161))
            seam = 0.106 * max(0, 1 - door / 0.047)
            if -1.64 < y < 0.465:
                belt = min(abs(z - 0.713), abs(z - 1.991))
                seam = max(seam, 0.061 * max(0, 1 - belt / 0.048))
        tone = speck + light - dirt - seam
        return 0.670 + tone, 0.493 + tone * 0.90, 0.110 + tone * 0.54, 1
    if part == "windows":
        softened = 0.017 * grain(9 * x + 7 * z, 9 * y, 13 * z) + 0.016 * fleck
        return 0.097 + softened, 0.087 + softened, 0.116 + softened, 1
    if part in ("grille", "bumper"):
        edge = 0.078 * max(0, normal.z) + 0.045 * max(0, min(1, (y - 1.980) / 0.02))
        tone = 0.65 * speck + edge + (0.018 if part == "bumper" else 0)
        return 0.089 + tone, 0.081 + tone, 0.075 + tone, 1
    return car_finish(point, normal, part, wheel)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    wheels = {name: refinish_wheel(obj) for name, obj in parts.items() if name.startswith("wheel_")}
    axles = sorted({round(center[1], 3) for center, _ in wheels.values()})
    bodywork(parts["body"], axles)
    windows(parts["windows"])
    trim(parts)
    for name, obj in parts.items():
        bake(obj, obj.data.materials[0], tile=32 if name == "body" else 12,
             image_name=f"Van {name}", face_sample=lambda point, normal: finish(point, normal, name, wheels.get(name)))
    out = PROPS / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["body"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/props/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], reference="res://library/refs/vehicles_ref.png",
                parts={name: "#bcbcbc" for name in parts},
                describe="Yellow delivery van with fitted cargo panels, compact windshield, and beveled dark trim",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
