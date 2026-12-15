"""Fit the pendulum game prop's braced timber, iron joinery, and crescent."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_uvs
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import grain
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake
from model_editor_signpost_iron_pegs import capped_rings, timber
from model_editor_splash_demo import select

SOURCE = LEVEL / "hz_pendulum/hz_pendulum.glb"
FIRST = "hz_pendulum_iron_joinery"
OPTIONS = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
COMBINED = "--combined" in OPTIONS
CLEARANCE = COMBINED or "--clearance" in OPTIONS
SECOND = "hz_pendulum_crescent_clearance"
NAME = "hz_pendulum_ground_crescent" if COMBINED else SECOND if CLEARANCE else FIRST
BLADE_LIFT = 0.074 if COMBINED else 0
OUTLINE = ((-0.85, -1), (-1, -0.85), (-1, 0.85), (-0.85, 1),
           (0.85, 1), (1, 0.85), (1, -0.85), (0.85, -1))
HALF_WIDTH = 0.63
TIP_Z = 1.18


def beam(points, faces, a, b, width, depth):
    a, b = Vector(a), Vector(b)
    axis = (b - a).normalized()
    ref = Vector((0, 1, 0)) if abs(axis.y) < 0.85 else Vector((0, 0, 1))
    u = ref.cross(axis).normalized()
    v = axis.cross(u)
    start = len(points)
    rings = [[tuple(end + p * width * u + q * depth * v) for p, q in OUTLINE] for end in (a, b)]
    vertices, triangles = capped_rings(rings)
    points.extend(vertices)
    faces.extend(tuple(start + i for i in face) for face in triangles)


def frame(parts):
    lintel_end = 0.915 if COMBINED else 0.99
    timbers = [((-lintel_end, 0, 2.105), (lintel_end, 0, 2.105), 0.083, 0.098)]
    blocks, plates = [], []
    for x in (-0.808, 0.808):
        sign = math.copysign(1, x)
        timbers.extend((
            ((x, 0, 0.15), (x, 0, 2.11), 0.095, 0.096),
            ((x - 0.06 * sign, 0, 1.779), (x - 0.298 * sign, 0, 2.058), 0.053, 0.069),
        ))
        for side in (-1, 1):
            if COMBINED:
                timbers.append(((x, 0.268 * side, 0.151), (x, 0.078 * side, 0.590), 0.055, 0.059))
            else:
                timbers.append(((x, 0.283 * side, 0.143), (x, 0.079 * side, 0.639), 0.067, 0.074))
            plates.append(((x, 0.107 * side, 2.095), (x, 0.157 * side, 2.095), 0.124, 0.124))
        blocks.append(((x, 0, 0), (x, 0, 0.169), 0.161, 0.332 if COMBINED else 0.365))
        plates.append(((x, -0.079, 2.133), (x, 0.079, 2.133), 0.120, 0.091))
    for side in (-1, 1):
        plates.extend((
            ((0, 0.081 * side, 2.055), (0, 0.138 * side, 2.055), 0.088, 0.096),
            ((0, 0.031 * side, 0.990 + BLADE_LIFT), (0, 0.075 * side, 0.990 + BLADE_LIFT), 0.081, 0.118),
        ))
    for label, profiles in (("frame", timbers), ("feet", blocks), ("plates", plates)):
        points, faces = [], []
        for profile in profiles:
            beam(points, faces, *profile)
        if label == "plates":
            for x, z, depth in ((0, 2.056, 0.14), (0, 0.987 + BLADE_LIFT, 0.078),
                                (-0.808, 2.095, 0.158), (0.808, 2.095, 0.158)):
                for side in (-1, 1):
                    beam(points, faces, (x, depth * side, z), (x, (depth + 0.019) * side, z),
                         0.031, 0.032)
        obj = parts[label]
        replace_mesh(obj, points, faces, obj.data.materials[0])


def chain(obj):
    points, faces = [], []
    for link in range(8):
        a = math.radians(17 + 90 * (link % 2))
        horizontal = Vector((math.cos(a), math.sin(a), 0))
        across = Vector((-math.sin(a), math.cos(a), 0))
        up = Vector((0, 0, 1))
        spacing = 0.121 - BLADE_LIFT / 7
        center = Vector((0, 0, 1.990 - spacing * link))
        start = len(points)
        for major in range(8):
            t = math.tau * major / 8
            outward = horizontal * math.cos(t) + up * math.sin(t)
            base = center + 0.058 * math.cos(t) * horizontal + 0.086 * math.sin(t) * up
            for minor in range(4):
                u = math.tau * minor / 4
                points.append(tuple(base + 0.018 * (math.cos(u) * outward + math.sin(u) * across)))
        for major in range(8):
            for minor in range(4):
                a = start + major * 4 + minor
                b = start + (major + 1) % 8 * 4 + minor
                c = start + major * 4 + (minor + 1) % 4
                d = start + (major + 1) % 8 * 4 + (minor + 1) % 4
                faces.extend(((a, c, b), (b, c, d)))
    replace_mesh(obj, points, faces, obj.data.materials[0])


def crescent_depth(x):
    return math.sqrt(max(0, 1 - (x / HALF_WIDTH) ** 2))


def crescent(obj):
    xs = [HALF_WIDTH * math.sin(math.pi * i / 24) for i in range(-12, 13, 2)]
    top = [(x, TIP_Z - 0.197 * crescent_depth(x)) for x in xs]
    bottom = [(x, TIP_Z - 0.581 * crescent_depth(x)) for x in xs]
    points, faces = [], []
    count = len(xs)
    for side in (-1, 1):
        points.extend((x, side * 0.034, z) for rail in (bottom, top) for x, z in rail)
    for k in range(count - 1):
        a, b, c, d = k, k + 1, count + k, count + k + 1
        for face, valid in (((a, b, c), k > 0), ((b, d, c), k < count - 2)):
            if valid:
                faces.append(face)
                faces.append(tuple(i + 2 * count for i in face[::-1]))
        depth = 2 * count
        faces.extend(((a, a + depth, b), (b, a + depth, b + depth),
                      (c, d, c + depth), (d, d + depth, c + depth)))
    replace_mesh(obj, points, faces, obj.data.materials[0])


def steel(x, z):
    depth = crescent_depth(x)
    edge = z - (TIP_Z - 0.581 * depth)
    mottle = 0.12 * grain(x * 42, z * 39, 73) + 0.06 * grain(x * 71, z * 66, 87)
    bevel_width = 0.139 if COMBINED else 0.100
    if edge < bevel_width * depth + 0.013:
        scratch = 0.061 * grain((x + 0.27 * x * z) * 112, z * 21, 41)
        tone = (0.475 if COMBINED else 0.434) + mottle + scratch + 0.064 * max(0, 1 - edge / 0.09)
        return tone + 0.020, tone + 0.016, tone + 0.027, 1
    centerline = 0.179 * depth
    rust = max(0, 1 - abs(edge - centerline) / 0.092) * max(0.08, 0.70 + 4.3 * mottle)
    tone = 0.219 + mottle
    if CLEARANCE:
        rust *= 0.79 + 0.30 * grain(x * 20, z * 24, 12)
        tone += 0.023
    if COMBINED:
        rust *= 0.64 + 0.88 * max(0, grain(x * 23, z * 34, 5) + 0.30)
        tone -= 0.026 * max(0, 1 - abs(x) / 0.25)
    return tone + 0.30 * rust, tone - 0.092 * rust, tone - 0.128 * rust, 1


def bake_crescent(obj):
    width, height = 112, 64
    scale_x = 0.84 if CLEARANCE else 1
    scale_z = 0.94 if CLEARANCE else 1
    pixels = []
    for row in range(height):
        for column in range(width):
            pixels.extend(steel(-0.65 + 1.30 * (column + 0.5) / width, 0.56 + 0.655 * (row + 0.5) / height))
    atlas = bpy.data.images.new("Pendulum crescent steel", width=width, height=height, alpha=False)
    atlas.colorspace_settings.name = "sRGB"
    atlas.pixels.foreach_set(pixels)
    atlas.update()
    atlas.pack()
    material = obj.data.materials[0].copy()
    texture = next(node for node in material.node_tree.nodes if node.type == "TEX_IMAGE")
    texture.image = atlas
    texture.interpolation = "Closest"
    obj.data.materials[0] = material
    coordinates = {}
    for loop in obj.data.loops:
        x, _, z = obj.matrix_world @ obj.data.vertices[loop.vertex_index].co
        source_z = 0.983 + (z - BLADE_LIFT - 0.983) / scale_z
        coordinates[loop.index] = (x / scale_x + 0.65) / 1.30, (source_z - 0.56) / 0.655
    set_uvs(obj.data.uv_layers.active, coordinates)


def finish(point, normal, part):
    x, y, z = point
    fleck = grain(49 * x, 56 * y, 48 * z)
    patch = grain(20 * x, 24 * y, 23 * z)
    if part == "frame":
        red, green, blue, alpha = timber(point, normal, post=z < 2.01)
        if CLEARANCE:
            streak = 0.076 * grain(x * 37 + y * 29, y * 39 + z * 12, z * 11)
            bevel = 0.073 * max(0, normal.z) + 0.032 * max(0, -normal.y)
            age = 0.055 * patch - 0.026 * max(0, normal.x) if COMBINED else 0
            return (0.91 * red + 0.057 + streak + bevel + age,
                    0.91 * green + 0.039 + 0.85 * streak + 0.78 * bevel + age,
                    0.92 * blue + 0.024 + 0.61 * streak + 0.59 * bevel + 0.78 * age, alpha)
        return 0.76 * red, 0.78 * green, 0.80 * blue, alpha
    tone = 0.058 * fleck + 0.085 * patch + 0.074 * max(0, normal.z)
    if part == "feet":
        if COMBINED:
            tone += 0.088 * max(0, 1 - abs(z - 0.156) / 0.038)
            return 0.152 + tone, 0.142 + tone, 0.138 + tone, 1
        return 0.202 + tone, 0.172 + tone, 0.157 + tone, 1
    if part == "plates":
        is_stud = abs(y) > (0.081 if z < 1.2 else 0.162 if abs(x) > 0.5 else 0.141)
        if CLEARANCE:
            tone += 0.188 if is_stud else 0.053 * abs(normal.x) + 0.028 * abs(normal.y)
            if COMBINED:
                tone += 0.074 * max(0, normal.z) + 0.040 * abs(normal.x)
                return 0.206 + tone, 0.204 + tone, 0.209 + tone, 1
            return 0.211 + tone, 0.196 + tone, 0.183 + tone, 1
        tone += 0.12 if is_stud else 0
        return 0.200 + tone, 0.167 + tone, 0.150 + tone, 1
    if COMBINED:
        tone += 0.075 * abs(normal.x) + 0.041 * abs(normal.y)
        return 0.193 + tone, 0.171 + tone, 0.158 + tone, 1
    return 0.176 + tone, 0.146 + tone, 0.129 + tone, 1


def fit_clearance(parts, names):
    for name in names:
        obj = parts[name]
        world = obj.matrix_world
        local = world.inverted()
        for vertex in obj.data.vertices:
            point = world @ vertex.co
            if name == "blade":
                point.x *= 0.84
                point.z = 0.983 + (point.z - 0.983) * 0.94 + BLADE_LIFT
            elif point.z > 2.0 and abs(point.x) > 0.932:
                point.x = math.copysign(0.932, point.x)
            vertex.co = local @ point
        obj.data.update()


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    if CLEARANCE:
        bpy.ops.wm.open_mainfile(filepath=str(LEVEL / FIRST / f"{FIRST}.blend"))
    else:
        bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    if COMBINED:
        frame(parts)
        chain(parts["chain"])
        fit_clearance(parts, ("blade",))
        changed = parts
    elif CLEARANCE:
        fit_clearance(parts, ("frame", "blade"))
        changed = ("frame", "plates", "blade")
    else:
        frame(parts)
        chain(parts["chain"])
        crescent(parts["blade"])
        changed = parts
    for name in changed:
        obj = parts[name]
        if name == "blade":
            bake_crescent(obj)
        else:
            bake(obj, obj.data.materials[0], tile=8 if name == "chain" else 16,
                 image_name=f"Pendulum {name}", face_sample=lambda point, normal: finish(point, normal, name))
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
                describe="Timber pendulum frame with braced feet, iron joinery, and a rusted steel crescent",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
