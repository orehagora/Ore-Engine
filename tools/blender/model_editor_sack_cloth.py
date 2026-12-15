"""Reshape a canvas sack and replace its bulky tie with a tied cord."""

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
from model_editor_chest_ironwork import LEVEL, connect_rings
from model_editor_cow_face import shape_part
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "c_sack_refined/c_sack_refined.glb"
NAME = "c_sack_cloth"
CX, CY = 0.024, 0.030


def cloth_shape(point):
    x, y, z = point
    if z > 0.70:
        return CX + (x - CX) * 1.13, CY + (y - CY) * 1.10, 0.790 + (z - 0.742) * 1.26
    bulge = 1.0 - 0.12 * max(0.0, 1.0 - (z / 0.58) ** 3)
    return CX + (x - CX) * bulge, CY + (y - CY) * bulge, z


def cloth_color(point):
    x, y, z = point
    grain, height = mottling(point)
    azimuth = math.atan2(y - CY, x - CX)
    folds = math.sin(7 * azimuth + 2.1 * z) * 0.053 * min(1.0, max(0.0, (z - 0.27) / 0.22))
    thread = hash_cell(math.floor(x * 76), math.floor(y * 76), math.floor(z * 90)) - 0.5
    shade = (grain - 0.5) * 0.12 + height * 0.015 + folds + thread * 0.050
    shade -= max(0.0, 0.29 - z) * 0.24
    return (0.548 + shade, 0.449 + shade, 0.322 + shade * 0.92, 1.0)


def lining_color(point):
    red, green, blue, alpha = cloth_color(point)
    fade = min(1.0, max(0.0, (point.z - 0.66) / 0.22))
    return (red * (0.43 + 0.49 * fade), green * (0.43 + 0.49 * fade),
            blue * (0.43 + 0.49 * fade), alpha)


def make_lining(sack, material):
    points = [sack.matrix_world @ v.co for v in sack.data.vertices]
    outer = {tuple(point) for point in points if point.z > 0.75}
    rim = sorted(outer, key=lambda point: math.atan2(point[1] - CY, point[0] - CX))
    assert len(rim) == 7
    points, faces = [], []
    for factor, drop, lower in ((1.0, 0.0, 1.0), (0.88, 0.020, 1.0), (0.48, 0.09, 0.65)):
        points.extend((CX + (x - CX) * factor, CY + (y - CY) * factor, 0.810 + (z - 0.810) * lower - drop)
                      for x, y, z in rim)
    connect_rings(faces, 0, 7)
    connect_rings(faces, 7, 7)
    faces.extend((14, index, index + 1) for index in range(15, 20))
    obj = bpy.data.objects.new("lining", bpy.data.meshes.new("Lining setup"))
    bpy.context.scene.collection.objects.link(obj)
    obj.parent = sack.parent
    bpy.context.view_layer.update()
    replace_mesh(obj, points, faces, material)
    bake(obj, material, sample=lining_color, tile=24, image_name="Sack folded lining")
    return obj


def tube(points, faces, path, radii, pole, closes=False):
    start = len(points)
    steps = len(path)
    path = list(map(Vector, path))
    pole = Vector(pole)
    for index, (center, radius) in enumerate(zip(path, radii)):
        previous = path[index - 1] if index or closes else center
        following = path[(index + 1) % steps] if index + 1 < steps or closes else center
        tangent = (following - previous).normalized()
        u = tangent.cross(pole).normalized()
        v = tangent.cross(u).normalized()
        for j in range(6):
            a = j * math.tau / 6
            points.append(center + radius * (math.cos(a) * u + math.sin(a) * v))
    last = steps if closes else steps - 1
    for ring in range(last):
        for index in range(6):
            a, b = start + ring * 6 + index, start + ring * 6 + (index + 1) % 6
            c = start + ((ring + 1) % steps) * 6 + index
            d = start + ((ring + 1) % steps) * 6 + (index + 1) % 6
            faces.extend(((a, b, c), (c, b, d)))
    if not closes:
        faces.extend((start, start + i + 1, start + i) for i in range(1, 5))
        end = start + 6 * (steps - 1)
        faces.extend((end, end + i, end + i + 1) for i in range(1, 5))


def tie_rope(obj, material):
    points, faces = [], []
    a = [i * math.tau / 14 for i in range(14)]
    wrap = [(CX + 0.125 * math.cos(t), CY + 0.119 * math.sin(t), 0.582 + 0.007 * math.sin(3 * t)) for t in a]
    tube(points, faces, wrap, [0.026] * len(a), (0, 0, 1), closes=True)
    tube(points, faces, ((-0.008, -0.102, 0.584), (0.043, -0.132, 0.610), (0.088, -0.128, 0.566)),
         (0.025, 0.039, 0.026), (0, 0, 1))
    tube(points, faces, ((0.041, -0.126, 0.592), (0.022, -0.292, 0.488), (-0.010, -0.351, 0.411),
                         (-0.038, -0.386, 0.314)), (0.025, 0.027, 0.022, 0.018), (1, 0, 0))
    tube(points, faces, ((0.075, -0.126, 0.588), (0.107, -0.274, 0.514), (0.139, -0.324, 0.464),
                         (0.145, -0.357, 0.400)), (0.026, 0.024, 0.022, 0.017), (1, 0, 0))
    replace_mesh(obj, points, faces, material)


def cord_color(point):
    x, y, z = point
    grain = hash_cell(*(math.floor(value * 82) for value in point)) - 0.5
    twist = 0.056 * math.sin(123 * z + 89 * x - 34 * y)
    shade = twist + 0.09 * grain
    return (0.448 + shade, 0.276 + shade * 0.80, 0.120 + shade * 0.61, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    sack, rope = parts["sack"], parts["rope"]
    cloth_material, rope_material = sack.data.materials[0], rope.data.materials[0]
    shape_part(sack, cloth_shape)
    parts["lining"] = make_lining(sack, cloth_material)
    tie_rope(rope, rope_material)
    bake(sack, cloth_material, sample=cloth_color, tile=48, image_name="Sack canvas")
    bake(rope, rope_material, sample=cord_color, tile=16, image_name="Sack twisted cord")
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), sack)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    vertices = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in vertices) - min(v[i] for v in vertices), 4) for i in (0, 2, 1)]
    triangles = sum(len(f.vertices) - 2 for obj in parts.values() for f in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Woven cloth, folded mouth and two cord ends")
    meta["parts"].update({name: "#bcbcbc" for name in parts})
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
