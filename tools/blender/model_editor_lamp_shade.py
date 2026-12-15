"""Lengthen the lamp's linen shade and fit it to a charcoal stem and foot."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_cow_face import shape_part
from model_editor_jar_clay import lathe
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

PROPS = Path(__file__).resolve().parents[2] / "assets/props"
SOURCE = PROPS / "fu_floor_lamp_refined/fu_floor_lamp_refined.glb"
NAME = "fu_floor_lamp_linen"


def linen(point):
    x, y, z = point
    angle = (math.atan2(y, x) + math.pi * 0.5) % math.tau
    panel = angle * 10 / math.tau
    section = math.floor(panel)
    seam = abs(panel - round(panel))
    light = (hash_cell(section, 13, 6) - 0.5) * 0.058
    light += (hash_cell(math.floor(panel * 9), math.floor(z * 54), 6) - 0.5) * 0.061
    light += (hash_cell(math.floor(x * 82), math.floor(y * 83), math.floor(z * 83)) - 0.5) * 0.027
    light -= 0.038 * max(0.0, 1.0 - seam / 0.080)
    light -= max(0.0, 0.986 - z) * 0.65
    outer_radius = 0.310 + (min(1.333, max(0.958, z)) - 0.958) * (0.101 - 0.310) / 0.375
    if math.hypot(x, y) < outer_radius - 0.046:
        light -= 0.091
    if z > 1.334:
        light += 0.047
    return (0.619 + light, 0.499 + light * 0.91, 0.286 + light * 0.74, 1.0)


def iron(point, foot=False):
    x, y, z = point
    grain = hash_cell(math.floor(x * 47), math.floor(y * 48), math.floor(z * 52)) - 0.5
    if foot:
        wear = max(0.0, min(1.0, (z - 0.042) / 0.051))
        grain = grain * 0.052 + (hash_cell(math.floor(x * 18), math.floor(y * 19), 5) - 0.5) * 0.070 * wear
        return (0.149 + grain + wear * 0.105, 0.137 + grain + wear * 0.090,
                0.122 + grain + wear * 0.064, 1.0)
    shade = grain * 0.047 + 0.013 * math.sin(21 * z)
    return (0.148 + shade, 0.143 + shade, 0.131 + shade, 1.0)


def thicker_stem(point):
    x, y, z = point
    return x * 1.28, y * 1.28, 0.07 + (z - 0.07) * 0.88


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    shade, base, pole = parts["shade"], parts["base"], parts["pole"]
    lathe(shade, shade.data.materials[0],
          ((0.933, 0.294), (0.936, 0.312), (0.958, 0.310), (1.144, 0.225), (1.333, 0.101),
           (1.347, 0.093), (1.347, 0.074), (1.326, 0.073), (1.153, 0.196), (0.954, 0.283),
           (0.934, 0.292)), 0.0, slices=10)
    lathe(base, base.data.materials[0],
          ((0.0, 0.203), (0.012, 0.210), (0.048, 0.210), (0.073, 0.189), (0.091, 0.154)),
          0.0, slices=8, close_first=True, close_last=True)
    shape_part(pole, thicker_stem)
    for part, sample, tile in ((shade, linen, 22), (base, lambda p: iron(p, foot=True), 22), (pole, iron, 52)):
        bake(part, part.data.materials[0], sample=sample, tile=tile, image_name="Lamp finish " + part.name)
    out = PROPS / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), shade)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vert.co for obj in parts.values() for vert in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/props/{NAME}/{NAME}.glb", size=size, score=0, triangles=triangles,
                variant_of=meta["path"], describe="Tall paneled linen shade with worn charcoal stem and base")
    meta["parts"].update({name: "#bcbcbc" for name in parts})
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
