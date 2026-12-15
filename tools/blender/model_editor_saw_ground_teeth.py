"""Rework the saw hazard's game mesh with squared teeth and a recessed mount."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_uvs
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import grain
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake
from model_editor_signpost_iron_pegs import capped_rings
from model_editor_splash_demo import select

SOURCE = LEVEL / "hz_saw/hz_saw.glb"
NAME = "hz_saw_ground_teeth"
DECK = 0.058
FACE_Y = 0.044
AXLE_Z = 0.214


def above_mount(outline):
    clipped = []
    for a, b in zip(outline, outline[1:] + outline[:1]):
        if (a[1] >= DECK) != (b[1] >= DECK):
            fraction = (DECK - a[1]) / (b[1] - a[1])
            clipped.append((a[0] + fraction * (b[0] - a[0]), DECK))
        if b[1] >= DECK:
            clipped.append(b)
    cut_left = next(i for i, vertex in enumerate(clipped) if vertex[1] == DECK and vertex[0] > 0)
    return clipped[cut_left:] + clipped[:cut_left]


def blade(parts):
    outline = []
    for k in range(16):
        for offset, radius in ((0, 0.745), (0.21, 0.751), (0.48, 0.896),
                               (0.72, 0.892), (0.78, 0.751)):
            angle = (k + offset) * math.tau / 16
            outline.append((radius * math.cos(angle), 0.282 + radius * math.sin(angle)))
    edge = above_mount(outline)
    inset = [(0.969 * x, DECK + 0.974 * (z - DECK)) for x, z in edge]
    points, faces = [], []
    count = len(inset)
    for side in (-1, 1):
        start = len(points)
        points.extend((x, side * FACE_Y, z) for x, z in inset)
        center = len(points)
        points.append((0, side * FACE_Y, DECK))
        for k in range(count - 1):
            face = (center, start + k, start + k + 1)
            faces.append(face if side < 0 else face[::-1])
    replace_mesh(parts["blade"], points, faces, parts["blade"].data.materials[0])
    outline_rings = [(inset, -FACE_Y), (edge, -0.020), (edge, 0.020), (inset, FACE_Y)]
    points = [(x, y, z) for ring, y in outline_rings for x, z in ring]
    faces = []
    for layer in range(3):
        for k in range(count - 1):
            a = layer * count + k
            b = a + count
            faces.extend(((a, b, a + 1), (a + 1, b, b + 1)))
    replace_mesh(parts["blade_rim"], points, faces, parts["blade_rim"].data.materials[0])


def stepped_hub(obj):
    points, faces = [], []
    angles = [math.tau * i / 12 for i in range(12)]
    for side in (-1, 1):
        start = len(points)
        for radius, depth in ((0.226, FACE_Y), (0.210, 0.081), (0.184, 0.111),
                              (0.092, 0.116), (0.080, 0.137), (0.049, 0.148)):
            points.extend((radius * math.cos(a), side * depth,
                           max(DECK, AXLE_Z + radius * math.sin(a))) for a in angles)
        count = len(angles)
        center = len(points)
        points.append((0, side * 0.148, AXLE_Z))
        triangles = []
        for k in range(count):
            j = (k + 1) % count
            for layer in range(5):
                a, b = start + layer * count + k, start + layer * count + j
                triangles.extend(((a, b, a + count), (b, b + count, a + count)))
            triangles.append((center, start + 5 * count + k, start + 5 * count + j))
        faces.extend(face if side < 0 else face[::-1] for face in triangles)
    replace_mesh(obj, points, faces, obj.data.materials[0])


def rectangular_rings(x0, x1, y0, y1, bottom, top):
    return [[(x0 + bevel, y0 + bevel, z), (x0 + bevel, y1 - bevel, z),
             (x1 - bevel, y1 - bevel, z), (x1 - bevel, y0 + bevel, z)]
            for z, bevel in ((bottom, 0.003), (top - 0.012, 0), (top, 0.008))]


def mount(parts):
    points, faces = [], []
    for x0, x1, y0, y1 in ((-0.96, 0.96, -0.156, -0.065), (-0.96, 0.96, 0.065, 0.156),
                           (-0.96, -0.867, -0.067, 0.067), (0.867, 0.96, -0.067, 0.067)):
        vertices, triangles = capped_rings(rectangular_rings(x0, x1, y0, y1, 0, DECK))
        offset = len(points)
        points.extend(vertices)
        faces.extend(tuple(i + offset for i in face) for face in triangles)
    replace_mesh(parts["base"], points, faces, parts["base"].data.materials[0])
    points, faces = capped_rings(rectangular_rings(-0.92, 0.92, -0.093, 0.093, 0, 0.028))
    replace_mesh(parts["slot"], points, faces, parts["slot"].data.materials[0])


def steel(point, normal, part):
    x, y, z = point
    radius = math.hypot(x, z - 0.282)
    fleck = grain(x * 52, y * 64, z * 59)
    patch = grain(x * 24, y * 22, z * 26)
    mottling = 0.12 * fleck + 0.10 * patch
    if part == "blade":
        shoulder = max(0, min(1, (radius - 0.646) / 0.114))
        rusty_arc = math.exp(-((radius - (0.52 + 0.035 * math.sin(x * 18))) / 0.072) ** 2)
        oxide = rusty_arc * max(0, 0.31 + 0.7 * patch)
        hub_shadow = math.exp(-((math.hypot(x, z - AXLE_Z) - 0.232) / 0.071) ** 2)
        tone = 0.244 + 0.226 * shoulder + mottling - 0.055 * hub_shadow
        return tone + 0.44 * oxide, tone - 0.010 - 0.02 * oxide, tone + 0.010 - 0.21 * oxide, 1
    if part == "blade_rim":
        tone = 0.34 + mottling * 0.85 + 0.18 * max(0, normal.z) - 0.14 * max(0, -normal.x)
        return tone + 0.020, tone + 0.007, tone + 0.019, 1
    if part == "hub":
        r = math.hypot(x, z - AXLE_Z)
        tone = (0.188 if r < 0.080 else 0.35) + mottling * 0.73 + 0.107 * max(0, normal.z)
        return tone + 0.014, tone + 0.002, tone + 0.006, 1
    tone = 0.162 + mottling * 0.75 + 0.086 * max(0, normal.z)
    rust = max(0, patch + 0.10) * 0.15
    return tone + rust + 0.023, tone + 0.20 * rust, tone - 0.15 * rust, 1


def bake_blade_face(obj):
    width, height = 112, 80
    x_min, z_min, span_x, span_z = -0.92, 0.03, 1.84, 1.18
    pixels = []
    for row in range(height):
        z = z_min + (row + 0.5) * span_z / height
        for column in range(width):
            x = x_min + (column + 0.5) * span_x / width
            pixels.extend(steel((x, 0, z), None, "blade"))
    atlas = bpy.data.images.new("Saw blade planar steel", width=width, height=height, alpha=False)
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
        coordinates[loop.index] = (x - x_min) / span_x, (z - z_min) / span_z
    set_uvs(obj.data.uv_layers.active, coordinates)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    blade(parts)
    stepped_hub(parts["hub"])
    mount(parts)
    for name, obj in parts.items():
        if name == "blade":
            bake_blade_face(obj)
        elif name != "slot":
            bake(obj, obj.data.materials[0], tile=16, image_name=f"Saw {name}",
                 face_sample=lambda point, normal: steel(point, normal, name))
        else:
            for loop in obj.data.loops:
                x, y, _ = obj.matrix_world @ obj.data.vertices[loop.vertex_index].co
                obj.data.uv_layers.active.uv[loop.index].vector = x / 1.84 + 0.5, y / 0.186 + 0.5
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["blade"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], reference="res://library/refs/hazards_ref.png",
                parts={name: meta["parts"][name] if name == "slot" else "#bcbcbc" for name in parts},
                describe="Rusted saw hazard with squared bevel teeth, stepped hub, and recessed floor mount",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
