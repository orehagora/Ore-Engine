"""Match the lamp's coarse shade panels and beveled cast-metal foot."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import connect_rings
from model_editor_cow_face import shape_part
from model_editor_horse_saddle import replace_mesh
from model_editor_lamp_shade import PROPS
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = PROPS / "fu_floor_lamp_linen/fu_floor_lamp_linen.blend"
NAME = "fu_floor_lamp_panels"


def shade_shape(point):
    x, y, z = point
    neck = max(0.0, min(1.0, (z - 1.185) / 0.162))
    scale = 1.0 + 0.23 * neck * neck
    return x * scale, y * scale, z


def cast_foot(obj, material):
    points, faces = [], []
    for z, w, d, cut in ((0.0, 0.209, 0.189, 0.067), (0.047, 0.209, 0.189, 0.067),
                         (0.079, 0.179, 0.162, 0.054), (0.091, 0.160, 0.143, 0.048)):
        points.extend((x, y, z) for x, y in ((-w + cut, -d), (w - cut, -d), (w, -d + cut),
                                             (w, d - cut), (w - cut, d), (-w + cut, d),
                                             (-w, d - cut), (-w, -d + cut)))
    for start in (0, 8, 16):
        connect_rings(faces, start, 8)
    faces.extend((0, i + 1, i) for i in range(1, 7))
    faces.extend((24, 24 + i, 25 + i) for i in range(1, 7))
    replace_mesh(obj, points, faces, material)


def parchment(point):
    x, y, z = point
    turn = ((math.atan2(y, x) + math.pi * 0.5) % math.tau) * 10 / math.tau
    panel = math.floor(turn)
    patch = hash_cell(math.floor(turn * 3.1), math.floor(z * 24), 31) - 0.5
    fleck = hash_cell(math.floor(x * 57), math.floor(y * 57), math.floor(z * 59)) - 0.5
    stride = (hash_cell(panel, 15, 6) - 0.5) * 0.056
    shade = patch * 0.138 + fleck * 0.028 + stride
    shade -= max(0.0, 1.0 - abs(turn - round(turn)) / 0.15) * 0.041
    shade -= max(0.0, 0.990 - z) * 0.69
    shade += max(0.0, 1.0 - abs(z - 1.170) / 0.24) * 0.035
    return (0.611 + shade, 0.489 + shade * 0.88, 0.269 + shade * 0.68, 1.0)


def cast_iron(point):
    x, y, z = point
    oxide = hash_cell(math.floor(x * 16), math.floor(y * 17), math.floor(z * 28)) - 0.5
    fleck = hash_cell(math.floor(x * 58), math.floor(y * 60), math.floor(z * 63)) - 0.5
    shade = oxide * 0.085 + fleck * 0.039
    crown = max(0.0, min(1.0, (z - 0.049) / 0.041))
    return (0.133 + shade + 0.128 * crown, 0.125 + shade + 0.110 * crown,
            0.112 + shade + 0.086 * crown, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    shade, base = parts["shade"], parts["base"]
    shape_part(shade, shade_shape)
    cast_foot(base, base.data.materials[0])
    for obj, paint in ((shade, parchment), (base, cast_iron)):
        bake(obj, obj.data.materials[0], sample=paint, tile=26, image_name="Lamp panels " + obj.name)
    out = PROPS / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), shade)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/props/{NAME}/{NAME}.glb", score=0, variant_of=meta["path"],
                triangles=sum(len(obj.data.polygons) for obj in parts.values()),
                describe="Coarse golden shade panels with a wider top and dark cast foot")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
