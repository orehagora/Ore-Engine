"""Refine the road bike's lamp, curved fender, engine, and brightwork."""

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
from model_editor_car_panel_fit import box, loft, mesh_copy, wheel_bounds
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import grain
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

PROPS = LEVEL.parent / "props"
SOURCE = PROPS / "v_motorbike/v_motorbike.glb"
FIRST = "v_motorbike_square_lamp"
OPTIONS = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
TUCKED_FENDER = "--tucked-fender" in OPTIONS
NAME = "v_motorbike_tucked_fender" if TUCKED_FENDER else FIRST


def tube(points, faces, profile, sides=8):
    axis = (Vector(profile[-1][0]) - Vector(profile[0][0])).normalized()
    reference = Vector((1, 0, 0)) if abs(axis.x) < 0.85 else Vector((0, 1, 0))
    u = reference.cross(axis).normalized()
    v = axis.cross(u)
    angles = [-math.tau * k / sides for k in range(sides)]
    loft(points, faces, [[tuple(Vector(center) + radius * (math.cos(a) * u + math.sin(a) * v))
                          for a in angles] for center, radius in profile])


def fit_body(obj, axle):
    points, faces = mesh_copy(obj, lambda p: p.y < 0.455)
    points = [(x * 1.17, y, 0.89 + 1.05 * (z - 0.89)) if y > -0.20 else (x, y, z + 0.025)
              for x, y, z in points]
    _, cy, cz = axle
    rings = []
    for theta, radius, width in ((38, 0.425, 0.087), (51, 0.449, 0.122), (72, 0.453, 0.128),
                                  (94, 0.448, 0.122), (116, 0.433, 0.102), (144, 0.408, 0.083)):
        a = math.radians(theta)
        rim = ((-width, radius - 0.038), (-width, radius - 0.010), (-width * 0.76, radius),
               (width * 0.76, radius), (width, radius - 0.010), (width, radius - 0.038))
        rings.append([(x, cy + r * math.cos(a), cz + r * math.sin(a)) for x, r in rim])
    loft(points, faces, rings)
    replace_mesh(obj, points, faces, obj.data.materials[0])


def fit_hardware(parts, front, rear):
    points, faces = [], []
    for side in (-1, 1):
        x = 0.121 * side
        tube(points, faces, (((x, front[1], front[2]), 0.031), ((x, 0.586, 0.795), 0.039),
                             ((x, 0.493, 1.079), 0.025)))
        tube(points, faces, (((x, rear[1], rear[2]), 0.032), ((x, -0.104, 0.425), 0.034)))
        tube(points, faces, (((x, -0.752, 0.405), 0.027), ((x, -0.475, 0.858), 0.034)), 6)
        tube(points, faces, (((x, -0.477, 0.855), 0.031), ((x, 0.082, 0.403), 0.032)), 6)
        tube(points, faces, (((0.211 * side, 0.473, 1.137), 0.018),
                             ((0.278 * side, 0.450, 1.252), 0.018),
                             ((0.318 * side, 0.420, 1.291), 0.015)), 6)
    tube(points, faces, (((-0.308, 0.477, 1.116), 0.024), ((-0.139, 0.460, 1.128), 0.025),
                         ((0, 0.429, 1.103), 0.027), ((0.139, 0.460, 1.128), 0.025),
                         ((0.308, 0.477, 1.116), 0.024)))
    obj = parts["frame"]
    replace_mesh(obj, points, faces, obj.data.materials[0])

    obj = parts["seat"]
    points, faces = mesh_copy(obj, lambda p: p.z < 1.20)
    points = [(x * 1.12, y, z + 0.035 * max(0, -y / 0.62)) for x, y, z in points]
    for side in (-1, 1):
        x = side * 0.317
        box(points, faces, (x - 0.065, 0.395, 1.267), (x + 0.065, 0.434, 1.354))
        x0, x1 = sorted((side * 0.232, side * 0.334))
        box(points, faces, (x0, 0.443, 1.088), (x1, 0.502, 1.145))
    replace_mesh(obj, points, faces, obj.data.materials[0])

    obj = parts["engine"]
    points, faces = [], []
    box(points, faces, (-0.162, -0.234, 0.369), (0.162, 0.166, 0.544))
    box(points, faces, (-0.126, -0.126, 0.505), (0.126, 0.148, 0.786))
    for index in range(6):
        z = 0.541 + index * 0.041
        lip = 0.163 + (0.018 if 1 < index < 5 else 0)
        box(points, faces, (-lip, -0.137, z), (lip, 0.168, z + 0.018))
    replace_mesh(obj, points, faces, obj.data.materials[0])

    fit_exhaust(parts["exhaust"])

    obj = parts["lamp_body"]
    points, faces = [], []
    box(points, faces, (-0.153, 0.472, 0.921), (0.153, 0.653, 1.135))
    box(points, faces, (-0.160, 0.632, 0.917), (0.160, 0.668, 1.137))
    replace_mesh(obj, points, faces, obj.data.materials[0])
    obj = parts["glow_head"]
    points = [(-0.126, 0.671, 0.947), (-0.126, 0.671, 1.109),
              (0.126, 0.671, 1.109), (0.126, 0.671, 0.947)]
    replace_mesh(obj, points, ((0, 1, 2), (0, 2, 3)), obj.data.materials[0])


def fit_exhaust(obj):
    points, faces = [], []
    for side in (-1, 1):
        if TUCKED_FENDER:
            tube(points, faces, (((side * 0.143, 0.177, 0.512), 0.031),
                                 ((side * 0.193, 0.177, 0.364), 0.039),
                                 ((side * 0.245, -0.098, 0.331), 0.036),
                                 ((side * 0.254, -0.331, 0.364), 0.039)))
            tube(points, faces, (((side * 0.253, -0.267, 0.355), 0.044),
                                 ((side * 0.255, -0.319, 0.371), 0.064),
                                 ((side * 0.252, -0.810, 0.476), 0.064),
                                 ((side * 0.250, -0.851, 0.485), 0.047)))
        else:
            tube(points, faces, (((side * 0.138, 0.199, 0.542), 0.034),
                                 ((side * 0.193, 0.216, 0.379), 0.039),
                                 ((side * 0.238, -0.067, 0.329), 0.041),
                                 ((side * 0.248, -0.282, 0.357), 0.056),
                                 ((side * 0.251, -0.836, 0.466), 0.068),
                                 ((side * 0.251, -0.900, 0.482), 0.057)))
    replace_mesh(obj, points, faces, obj.data.materials[0])


def tuck_fender(obj, center):
    _, cy, cz = center
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    for vertex in obj.data.vertices:
        x, y, z = world @ vertex.co
        if y > 0.403 and 0.53 < z < 0.850:
            angle = math.atan2(z - cz, y - cy)
            angle += 0.161 * max(0, 1 - (angle - 0.66) / 0.95)
            radius = math.hypot(y - cy, z - cz) - 0.008
            vertex.co = local @ Vector((1.055 * x, cy + radius * math.cos(angle),
                                        cz + radius * math.sin(angle)))
    obj.data.update()


def wheel_mesh(obj, center, bounds):
    _, cy, cz = center
    points, faces = mesh_copy(obj)
    for side, x in zip((-1, 1), bounds[0]):
        tube(points, faces, (((x - side * 0.009, cy, cz), 0.225),
                             ((x + side * 0.008, cy, cz), 0.213),
                             ((x + side * 0.017, cy, cz), 0.195),
                             ((x + side * 0.021, cy, cz), 0.140)), 10)
    replace_mesh(obj, points, faces, obj.data.materials[0])


def finish(point, normal, part, wheels):
    x, y, z = point
    fine = grain(51 * x, 47 * y, 59 * z)
    patch = grain(31 * x, 26 * y, 32 * z)
    mottling = 0.094 * fine + 0.083 * patch
    light = 0.070 * max(0, normal.z) + 0.057 * abs(normal.x)
    if part.startswith("wheel_"):
        (_, cy, cz), limits = wheels[part]
        radius = math.hypot(y - cy, z - cz)
        if radius < 0.225 and (x < limits[0][0] - 0.001 or x > limits[0][1] + 0.001):
            angle = math.atan2(z - cz, y - cy)
            recess = 0.217 if 0.060 < radius < 0.162 and math.cos(5 * angle) > 0.27 else 0
            tone = mottling + light - recess
            return 0.387 + tone, 0.363 + tone, 0.339 + tone, 1
        tone = 0.65 * mottling + 0.48 * light
        return 0.090 + tone, 0.084 + tone, 0.080 + tone, 1
    if part in ("body", "lamp_tail"):
        tone = mottling + light
        if TUCKED_FENDER:
            return 0.372 + tone, 0.058 + tone * 0.51, 0.035 + tone * 0.38, 1
        return 0.375 + tone, 0.036 + tone * 0.51, 0.026 + tone * 0.38, 1
    if part == "glow_head":
        fluting = (0.097 if math.cos(72 * x) > 0 else 0) + 0.070 * patch
        return 0.53 + fluting, 0.455 + fluting, 0.324 + fluting * 0.75, 1
    if part in ("seat", "lamp_body"):
        reflection = 0.055 if z > 1.27 and y < 0.416 else 0
        tone = 0.57 * mottling + 0.35 * light + reflection
        return 0.090 + tone, 0.081 + tone, 0.082 + tone, 1
    if part == "engine":
        tone = mottling * 0.74 + light + 0.086 * max(0, normal.z)
        if TUCKED_FENDER:
            cooling = 0.053 * max(0, normal.z) if z > 0.525 else 0
            tone = mottling * 0.79 + 0.041 * abs(normal.x) + cooling
            value = 0.169 if z > 0.535 else 0.223
            return value + tone, value - 0.015 + tone, value - 0.016 + tone, 1
        return 0.243 + tone, 0.226 + tone, 0.221 + tone, 1
    shade = mottling + light * 1.52 - 0.097 * max(0, -normal.z)
    if TUCKED_FENDER and part == "exhaust":
        shade = 0.71 * mottling + 1.32 * light - 0.115 * max(0, -normal.z)
        return 0.320 + shade, 0.301 + shade, 0.295 + shade, 1
    return 0.347 + shade, 0.320 + shade, 0.313 + shade, 1


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    if TUCKED_FENDER:
        bpy.ops.wm.open_mainfile(filepath=str(PROPS / FIRST / f"{FIRST}.blend"))
    else:
        bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    wheels = {name: wheel_bounds(parts[name]) for name in ("wheel_F", "wheel_R")}
    if TUCKED_FENDER:
        tuck_fender(parts["body"], wheels["wheel_F"][0])
        fit_exhaust(parts["exhaust"])
        changed = ("body", "engine", "exhaust")
    else:
        fit_body(parts["body"], wheels["wheel_F"][0])
        fit_hardware(parts, wheels["wheel_F"][0], wheels["wheel_R"][0])
        for name, (center, bounds) in wheels.items():
            wheel_mesh(parts[name], center, bounds)
        changed = parts
    for name in changed:
        obj = parts[name]
        bake(obj, obj.data.materials[0], tile=16, image_name=f"Road bike {name}",
             face_sample=lambda point, normal: finish(point, normal, name, wheels))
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
                describe="Red road bike with a squared lamp, broad fender, finned engine, and chrome frame",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
