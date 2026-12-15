"""Fit the white pickup's arches, dark cargo bed, and exterior trim."""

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
SOURCE = PROPS / "v_truck/v_truck.glb"
NAME = "v_truck_lined_bed"


def cab(point):
    x, y, z = point
    height = max(0, min(1, (z - 1.02) / 0.83))
    front = max(0, min(1, (y + 0.50) / 0.80))
    return x * (1 + 0.045 * height), y + 0.105 * height * front, z - 0.019 * height


def shell(parts, axles):
    obj = parts["body"]
    points, faces = mesh_copy(obj, lambda p: p.z >= 1.019 and p.y >= -0.554)
    points = [cab(p) for p in points]
    stations = [(-2.15, 0.825, 0.336), (-2.077, 0.858, 0.302)]
    arch = ((-0.543, 0.304), (-0.493, 0.615), (-0.393, 0.816), (-0.240, 0.929),
            (0, 0.995), (0.240, 0.929), (0.393, 0.816), (0.493, 0.615), (0.543, 0.304))
    for axle in axles:
        stations.extend((axle + d, 0.884 if z > 0.31 else 0.863, z) for d, z in arch)
    stations.extend(((1.936, 0.853, 0.303), (2.08, 0.813, 0.334)))
    stations.sort()
    rings = []
    for y, width, bottom in stations:
        rake = max(0, (y - 1.89) / 0.19)
        top = 1.023 - 0.071 * rake
        shoulder = max(bottom + 0.010, top - 0.069)
        roofline = 0.818 - 0.028 * rake
        rings.append([(-0.593, y, bottom + 0.021), (-width + 0.029, y, bottom),
                      (-width, y, shoulder), (-roofline, y, top), (roofline, y, top),
                      (width, y, shoulder), (width - 0.029, y, bottom), (0.593, y, bottom + 0.021)])
    # The section winds toward the front in X/Z, opposite the ring-loft helper.
    loft(points, faces, [ring[::-1] for ring in rings])
    for side in (-1, 1):
        xo, xi = sorted((side * 0.861, side * 0.734))
        box(points, faces, (xo, -2.051, 1.011), (xi, -0.552, 1.456))
        xo, xi = sorted((side * 0.863, side * 0.712))
        box(points, faces, (xo, -2.055, 1.448), (xi, -0.547, 1.480))
    box(points, faces, (-0.859, -2.090, 1.013), (0.859, -1.944, 1.451))
    box(points, faces, (-0.863, -2.096, 1.447), (0.863, -1.927, 1.477))
    replace_mesh(obj, points, faces, obj.data.materials[0])

    obj = parts["windows"]
    points, faces = mesh_copy(obj)
    replace_mesh(obj, [cab(p) for p in points], faces, obj.data.materials[0])

    obj = parts["bed"]
    points, faces = [], []
    box(points, faces, (-0.739, -1.947, 1.020), (0.739, -0.547, 1.075))
    for i in range(-4, 5):
        x = 0.153 * i
        box(points, faces, (x - 0.021, -1.899, 1.072), (x + 0.021, -0.582, 1.102))
    for side in (-1, 1):
        a, b = sorted((side * 0.703, side * 0.738))
        box(points, faces, (a, -1.947, 1.069), (b, -0.548, 1.443))
    box(points, faces, (-0.729, -1.946, 1.071), (0.729, -1.911, 1.443))
    box(points, faces, (-0.727, -0.583, 1.072), (0.727, -0.550, 1.441))
    replace_mesh(obj, points, faces, obj.data.materials[0])


def trim(parts):
    obj = parts["bumper"]
    points, faces = mesh_copy(obj, lambda p: abs(p.y) < 1.6)
    for low_y, high_y in ((1.992, 2.220), (-2.237, -2.050)):
        rings = []
        for z, w, inset in ((0.214, 0.823, 0.025), (0.253, 0.892, 0.008),
                            (0.432, 0.892, 0), (0.472, 0.866, 0.016)):
            a, b = low_y + inset, high_y - inset
            rings.append([(-w + 0.047, a, z), (-w, a + 0.031, z), (-w, b - 0.031, z),
                          (-w + 0.047, b, z), (w - 0.047, b, z), (w, b - 0.031, z),
                          (w, a + 0.031, z), (w - 0.047, a, z)])
        loft(points, faces, rings)
    for side in (-1, 1):
        a, b = sorted((side * 0.795, side * 0.834))
        box(points, faces, (a, -0.520, 1.067), (b, -0.361, 1.118))
    replace_mesh(obj, points, faces, obj.data.materials[0])

    obj = parts["grille"]
    points, faces = [], []
    box(points, faces, (-0.367, 2.079, 0.558), (0.367, 2.116, 0.804))
    for z in (0.591, 0.644, 0.701, 0.758):
        box(points, faces, (-0.359, 2.107, z - 0.010), (0.359, 2.130, z + 0.011))
    replace_mesh(obj, points, faces, obj.data.materials[0])


def finish(point, normal, part, wheel):
    x, y, z = point
    coarse = grain(x * 21, y * 21, z * 25)
    fine = grain(x * 48, y * 43, z * 46)
    speck = 0.074 * coarse + 0.048 * fine
    if part == "body":
        light = 0.090 * max(0, normal.z) - 0.028 * abs(normal.x)
        dust = 0.081 * max(0, 1 - (z - 0.31) / 0.61)
        panel = 0
        if abs(normal.x) > 0.71 and y > -0.67:
            boundary = min(abs(y + 0.562), abs(y - 1.013))
            panel = 0.096 * max(0, 1 - boundary / 0.055)
        tone = speck + light - dust - panel
        return 0.519 + tone, 0.503 + tone, 0.478 + tone * 0.95, 1
    if part == "bed":
        fluting = grain(x * 92, y * 42, z * 10)
        rim = 0.034 if z > 1.34 else 0
        tone = 0.63 * speck + 0.047 * fluting + rim + 0.026 * max(0, normal.z)
        return 0.105 + tone, 0.100 + tone, 0.098 + tone, 1
    if part == "windows":
        tone = 0.022 * grain(x * 12 + z * 5, y * 9, z * 11) + 0.020 * fine
        return 0.105 + tone, 0.096 + tone, 0.115 + tone, 1
    if part in ("bumper", "grille"):
        edge = 0.080 * max(0, normal.z) + 0.056 * max(0, min(1, (y - 2.114) / 0.02))
        tone = speck + edge
        value = 0.090 if part == "grille" else 0.114
        return value + tone, value - 0.006 + tone, value - 0.011 + tone, 1
    return car_finish(point, normal, part, wheel)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    wheels = {name: refinish_wheel(obj) for name, obj in parts.items() if name.startswith("wheel_")}
    axles = sorted({round(center[1], 3) for center, _ in wheels.values()})
    shell(parts, axles)
    trim(parts)
    for name, obj in parts.items():
        bake(obj, obj.data.materials[0], tile=24 if name in ("body", "windows") else 12,
             image_name=f"Pickup {name}", face_sample=lambda point, normal: finish(point, normal, name, wheels.get(name)))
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
                describe="White pickup with fitted wheel arches, ribbed dark bed liner and a slatted grille",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
