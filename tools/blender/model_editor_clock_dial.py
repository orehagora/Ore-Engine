"""Refine the octagonal clock case, dial marks and tapered hands."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_uvs
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

PROPS = Path(__file__).resolve().parents[2] / "assets/props"
SOURCE = PROPS / "fu_clock_refined/fu_clock_refined.glb"
NAME = "fu_clock_dial"
MID = 0.2379


def walnut(point):
    x, y, z = point
    theta = math.atan2(z - MID, x)
    segment = round(theta * 8 / math.tau)
    direction = segment * math.tau / 8
    r = x * math.cos(direction) + (z - MID) * math.sin(direction)
    along = -x * math.sin(direction) + (z - MID) * math.cos(direction)
    grain = hash_cell(math.floor(along * 39), math.floor(r * 170), segment) - 0.5
    fleck = hash_cell(math.floor(x * 105), math.floor(y * 109), math.floor(z * 106)) - 0.5
    shade = grain * 0.081 + fleck * 0.036
    shade += 0.052 * max(0.0, 1.0 - abs(r - 0.213) / 0.016)
    shade -= 0.084 * max(0.0, 1.0 - abs(r - 0.180) / 0.028)
    return (0.330 + shade, 0.216 + shade * 0.86, 0.116 + shade * 0.72, 1.0)


def face_color(x, z):
    dx, dz = x, z - MID
    angle = math.atan2(dx, dz)
    index = round(angle * 12 / math.tau)
    hour = index * math.tau / 12
    cardinal = index % 3 == 0
    radius = dx * math.sin(hour) + dz * math.cos(hour)
    tangent = dx * math.cos(hour) - dz * math.sin(hour)
    grain = (hash_cell(math.floor(x * 75), math.floor(z * 73), 18) - 0.5) * 0.049
    if abs(radius - (0.157 if cardinal else 0.153)) < (0.014 if cardinal else 0.010) and abs(tangent) < 0.009:
        return (0.126 + grain, 0.121 + grain, 0.104 + grain, 1.0)
    age = (hash_cell(math.floor(x * 29), math.floor(z * 29), 20) - 0.5) * 0.050
    shade = grain + age - max(0.0, math.hypot(dx, dz) - 0.139) * 0.48
    return (0.690 + shade, 0.633 + shade, 0.538 + shade * 0.91, 1.0)


def aged_face_color(x, z):
    red, green, blue, alpha = face_color(x, z)
    if red < 0.30:
        return red, green, blue, alpha
    return red * 0.83, green * 0.85, blue * 0.89, alpha


def paint_dial(obj, sample=face_color, name="Clock painted ivory dial"):
    image = bpy.data.images.new(name, width=128, height=128, alpha=False)
    pixels = []
    for row in range(128):
        for col in range(128):
            pixels.extend(sample((col + 0.5) / 128 * 0.400 - 0.200,
                                 MID + (row + 0.5) / 128 * 0.400 - 0.200))
    image.pixels.foreach_set(pixels)
    image.update()
    image.pack()
    material = obj.data.materials[0].copy()
    texture = next(node for node in material.node_tree.nodes if node.type == "TEX_IMAGE")
    texture.image = image
    texture.interpolation = "Closest"
    obj.data.materials[0] = material
    coordinates = {}
    for loop in obj.data.loops:
        x, _, z = obj.matrix_world @ obj.data.vertices[loop.vertex_index].co
        coordinates[loop.index] = ((x + 0.200) / 0.400, (z - MID + 0.200) / 0.400)
    set_uvs(obj.data.uv_layers.active, coordinates)
    obj.data.update()


def shape_hands(obj, material, width=1.0):
    points, faces = [], []
    for degree, length, thickness, y in ((-55, 0.109, 0.017, -0.019), (60, 0.139, 0.014, -0.021)):
        thickness *= width
        angle = math.radians(degree)
        start = len(points)
        outline = ((-0.022, -thickness * 0.45), (length * 0.85, -thickness * 0.50),
                   (length, -thickness * 0.24), (length, thickness * 0.24),
                   (length * 0.85, thickness * 0.50), (-0.022, thickness * 0.45))
        points.extend((u * math.sin(angle) + v * math.cos(angle), y,
                       MID + u * math.cos(angle) - v * math.sin(angle)) for u, v in outline)
        faces.extend((start, start + i, start + i + 1) for i in range(1, 5))
    pin = len(points)
    radius = 0.016 * (1.0 + (width - 1.0) * 0.34)
    for index in range(8):
        angle = index * math.tau / 8
        points.append((radius * math.cos(angle), -0.024, MID + radius * math.sin(angle)))
    faces.extend((pin, pin + i, pin + i + 1) for i in range(1, 7))
    replace_mesh(obj, points, faces, material)


def dark_metal(point):
    wear = 0.019 * hash_cell(math.floor(point.x * 108), 5, math.floor(point.z * 97))
    return (0.103 + wear, 0.099 + wear, 0.091 + wear, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    aged = sys.argv[-2:] == ["--", "aged-dial"]
    name = "fu_clock_aged" if aged else NAME
    source = PROPS / NAME / (NAME + ".blend") if aged else SOURCE
    if aged:
        bpy.ops.wm.open_mainfile(filepath=str(source))
    else:
        bpy.ops.wm.read_factory_settings(use_empty=True)
        bpy.ops.import_scene.gltf(filepath=str(source))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    case, dial, hands = (parts[name] for name in ("case", "dial", "hands"))
    if aged:
        paint_dial(dial, sample=aged_face_color, name="Clock aged ivory dial")
    else:
        paint_dial(dial)
    shape_hands(hands, hands.data.materials[0], width=1.35 if aged else 1.0)
    bake(hands, hands.data.materials[0], sample=dark_metal, tile=16, image_name="Clock blackened hands")
    if not aged:
        bake(case, case.data.materials[0], sample=walnut, tile=36, image_name="Clock worn walnut")
    out = PROPS / name
    out.mkdir(exist_ok=True)
    select(parts.values(), dial)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{name}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{name}.blend"))
    meta = json.loads(source.with_suffix(".json").read_text())
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    description = ("Walnut octagon with muted ivory and wider ten-past-ten hands" if aged
                   else "Walnut octagon, ivory dial and tapered ten-past-ten hands")
    meta.update(name=name, path=f"res://assets/props/{name}/{name}.glb", triangles=triangles, score=0,
                variant_of=meta["path"], describe=description)
    meta["parts"].update({part: "#bcbcbc" for part in parts})
    (out / f"{name}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
