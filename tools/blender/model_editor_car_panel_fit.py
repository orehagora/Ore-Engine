"""Fit the blue hatchback's wheel arches, glazing, and exterior trim."""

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
from model_editor_cliff_grass_lip import grain
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake
from model_editor_signpost_iron_pegs import capped_rings
from model_editor_splash_demo import select

PROPS = LEVEL.parent / "props"
SOURCE = PROPS / "v_car/v_car.glb"
FIRST = "v_car_panel_fit"
OPTIONS = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
LOW_ROOF = "--low-roof" in OPTIONS
NAME = "v_car_low_roof" if LOW_ROOF else FIRST


def mesh_copy(obj, predicate=lambda point: True):
    vertices = [obj.matrix_world @ vert.co for vert in obj.data.vertices]
    obj.data.calc_loop_triangles()
    faces = [tuple(tri.vertices) for tri in obj.data.loop_triangles
             if all(predicate(vertices[i]) for i in tri.vertices)]
    indexes = {index: offset for offset, index in enumerate(sorted({index for face in faces for index in face}))}
    return [vertices[i] for i in indexes], [tuple(indexes[i] for i in face) for face in faces]


def loft(points, faces, rings):
    vertices, triangles = capped_rings(rings)
    offset = len(points)
    points.extend(vertices)
    faces.extend(tuple(offset + i for i in face) for face in triangles)


def box(points, faces, low, high):
    x, y, z = low
    u, v, w = high
    loft(points, faces, [[(x, y, h), (x, v, h), (u, v, h), (u, y, h)] for h in (z, w)])


def roof(point):
    x, y, z = point
    high = max(0, min(1, (z - 0.99) / 0.73))
    front = max(0, min(1, (y + 1.5) / 1.7))
    return x * (1 + 0.046 * high), y + 0.138 * high * front, z + 0.065 * high


def wheel_bounds(obj):
    points = [obj.matrix_world @ vert.co for vert in obj.data.vertices]
    limits = [(min(p[i] for p in points), max(p[i] for p in points)) for i in range(3)]
    return tuple((lo + hi) / 2 for lo, hi in limits), limits


def coachwork(parts, axle_positions):
    body = parts["body"]
    points, faces = mesh_copy(body, lambda p: p.z >= 0.989 and p.y < 1.2)
    points = [roof(point) for point in points]
    left_axle, right_axle = axle_positions
    stations = [(-1.78, 0.812, 0.321)]
    for axle in (left_axle, right_axle):
        stations.extend((axle + delta, 0.861 + swell, lower)
                        for delta, swell, lower in (
                            (-0.522, 0, 0.300), (-0.463, 0.017, 0.620),
                            (-0.362, 0.019, 0.817), (-0.211, 0.020, 0.921),
                            (0, 0.020, 0.969), (0.211, 0.020, 0.921),
                            (0.362, 0.019, 0.817), (0.463, 0.017, 0.620),
                            (0.522, 0, 0.300)))
    stations.extend(((1.70, 0.832, 0.304), (1.78, 0.809, 0.324)))
    stations.sort()
    start = len(points)
    for y, width, lower in stations:
        nose = max(0, (y - 1.43) / 0.35)
        back = max(0, (-1.66 - y) / 0.12)
        top = 0.993 - 0.074 * nose - 0.019 * back
        lower = min(lower, top - 0.022)
        top_width = min(0.821 - 0.028 * nose, width - 0.013)
        seam = max(lower + 0.009, top - 0.073)
        points.extend(((-0.605, y, lower + 0.021), (-(width - 0.025), y, lower),
                       (-width, y, seam), (-top_width, y, top), (top_width, y, top),
                       (width, y, seam), (width - 0.025, y, lower), (0.605, y, lower + 0.021)))
    for k in range(len(stations) - 1):
        for j in range(8):
            a = start + 8 * k + j
            b = start + 8 * k + (j + 1) % 8
            faces.extend(((a, b, a + 8), (b, b + 8, a + 8)))
    for first, y, reverse in ((start, -1.78, True), (len(points) - 8, 1.78, False)):
        center = len(points)
        points.append((0, y, 0.638))
        for j in range(8):
            face = (center, first + j, first + (j + 1) % 8)
            faces.append(face[::-1] if reverse else face)
    replace_mesh(body, points, faces, body.data.materials[0])

    glass = parts["windows"]
    points, faces = mesh_copy(glass)
    replace_mesh(glass, [roof(point) for point in points], faces, glass.data.materials[0])

    bumper = parts["bumper"]
    points, faces = mesh_copy(bumper, lambda p: abs(p.y) < 1.60)
    for side in (-1, 1):
        # A fuller front and rear bumper, with slightly tapered corners.
        low_y, high_y = sorted((side * 1.693, side * 1.928))
        rings = []
        for z, w, trim in ((0.227, 0.818, 0.024), (0.264, 0.896, 0.004),
                          (0.444, 0.896, 0), (0.477, 0.866, 0.014)):
            a, b = low_y + trim, high_y - trim
            rings.append([(-w + 0.05, a, z), (-w, a + 0.040, z), (-w, b - 0.040, z),
                          (-w + 0.05, b, z), (w - 0.05, b, z), (w, b - 0.040, z),
                          (w, a + 0.040, z), (w - 0.05, a, z)])
        loft(points, faces, rings)
        for handle_y in (-1.352, -0.357):
            xa, xb = sorted((side * 0.857, side * 0.893))
            box(points, faces, (xa, handle_y - 0.071, 0.846), (xb, handle_y + 0.064, 0.889))
    replace_mesh(bumper, points, faces, bumper.data.materials[0])

    grille = parts["grille"]
    points, faces = [], []
    box(points, faces, (-0.380, 1.777, 0.531), (0.380, 1.818, 0.756))
    for z in (0.575, 0.630, 0.688, 0.738):
        box(points, faces, (-0.371, 1.810, z - 0.008), (0.371, 1.835, z + 0.009))
    replace_mesh(grille, points, faces, grille.data.materials[0])


def refinish_wheel(obj):
    center, limits = wheel_bounds(obj)
    cx, cy, cz = center
    side = math.copysign(1, cx)
    outer = limits[0][side > 0]
    points, faces = mesh_copy(obj)
    angles = [math.tau * (i + 0.5) / 10 for i in range(10)]
    rings = [[(outer + side * nose, cy + r * math.cos(a), cz - side * r * math.sin(a))
              for a in angles] for nose, r in ((-0.009, 0.254), (0.008, 0.244),
                                               (0.023, 0.204), (0.026, 0.143))]
    loft(points, faces, rings)
    replace_mesh(obj, points, faces, obj.data.materials[0])
    return center, outer


def finish(point, normal, part, wheel=None):
    x, y, z = point
    fleck = grain(x * 43, y * 39, z * 44)
    patch = grain(x * 22, y * 21, z * 25)
    pitted = 0.077 * fleck + 0.087 * patch
    if part == "body":
        horizontal = max(0, normal.z)
        tone = 0.79 * pitted + 0.038 * horizontal - 0.019 * abs(normal.x)
        if abs(normal.x) > 0.68 and z < 1.00:
            panel_edge = min(abs(y - end) for end in (-1.56, -0.201, 0.933))
            seam = max(0, 1 - panel_edge / (0.036 if LOW_ROOF else 0.023))
            recess = max(0, 1 - abs(z - 0.437) / 0.028)
            tone -= (0.112 if LOW_ROOF else 0.088) * max(seam, 0.84 * recess)
        if LOW_ROOF:
            return 0.144 + tone * 0.65, 0.157 + tone * 0.74, 0.360 + tone * 0.89, 1
        return 0.155 + tone * 0.68, 0.173 + tone * 0.77, 0.393 + tone, 1
    if part == "windows":
        reflection = max(0, 1 - abs(z - (1.40 + 0.093 * (y + x))) / 0.077) * 0.028
        tint = 0.015 * fleck + 0.026 * patch + reflection + 0.022 * max(0, z - 1)
        if LOW_ROOF:
            reflection = 0.027 * grain(x * 10 + 2 * z, y * 9, z * 10)
            tint = 0.010 * fleck + 0.017 * patch + reflection
            return 0.093 + tint, 0.087 + tint, 0.107 + tint, 1
        return 0.107 + tint, 0.103 + tint, 0.132 + tint, 1
    if part.startswith("wheel_"):
        (cx, cy, cz), outer = wheel
        radius = math.hypot(y - cy, z - cz)
        if radius < 0.256 and (x - outer) * math.copysign(1, cx) > 0.001:
            angle = math.atan2(z - cz, y - cy)
            slot = 0.097 if radius > 0.082 and radius < 0.175 and math.cos(5 * angle) > 0.44 else 0
            tone = pitted + 0.079 * normal.z - slot
            return 0.431 + tone, 0.395 + tone, 0.361 + tone, 1
        tone = pitted * 0.63 + 0.052 * max(0, normal.z)
        return 0.123 + tone, 0.114 + tone, 0.108 + tone, 1
    if part == "glow_head":
        ribs = 0.095 * max(0, math.cos(118 * x)) + 0.072 * fleck
        return 0.59 + ribs, 0.51 + ribs, 0.390 + ribs * 0.80, 1
    if part == "lamp_ind":
        return 0.69 + pitted, 0.274 + pitted * 0.83, 0.066 + pitted * 0.43, 1
    lift = 0.11 * max(0, normal.z) + 0.078 * max(0, min(1, (y - 1.818) / 0.017))
    tone = pitted * 0.78 + lift
    base = 0.089 if part == "grille" else 0.145
    if LOW_ROOF and part == "bumper":
        edge = 0.067 * max(0, 1 - abs(z - 0.458) / 0.055)
        tone = 0.69 * tone + edge
        return 0.112 + tone, 0.105 + tone, 0.101 + tone, 1
    return base + tone, base - 0.012 + tone, base - 0.018 + tone, 1


def lower_roof(obj):
    world = obj.matrix_world
    local = world.inverted()
    for vertex in obj.data.vertices:
        point = world @ vertex.co
        high = max(0, point.z - 0.995)
        point.z -= 0.133 * high
        point.x *= 1 + 0.043 * high
        vertex.co = local @ point
    obj.data.update()


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    if LOW_ROOF:
        bpy.ops.wm.open_mainfile(filepath=str(PROPS / FIRST / f"{FIRST}.blend"))
    else:
        bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    if LOW_ROOF:
        wheels = {}
        for name in ("body", "windows"):
            lower_roof(parts[name])
        changed = ("body", "windows", "bumper")
    else:
        wheels = {name: refinish_wheel(obj) for name, obj in parts.items() if name.startswith("wheel_")}
        axle_positions = sorted({round(center[1], 3) for center, _ in wheels.values()})
        coachwork(parts, axle_positions)
        changed = parts
    for name in changed:
        obj = parts[name]
        tile = 24 if name in ("body", "windows") else 12
        bake(obj, obj.data.materials[0], tile=tile, image_name=f"Hatchback {name}",
             face_sample=lambda point, normal: finish(point, normal, name, wheels.get(name)))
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
                describe="Blue family hatchback with fitted wheel arches, door trim and a slatted grille",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
