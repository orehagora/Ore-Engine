"""Shape tapered legs and paint dark stockings on the saddle revision."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import ENEMIES, bake
from model_editor_splash_demo import select

SOURCE = ENEMIES / "horse_saddle/horse_saddle.blend"
NAME = "horse_stance"


def leg_geometry(obj, material):
    points, faces = [], []
    x, y, _ = obj.matrix_world.translation
    side = 1 if x > 0 else -1
    near = side > 0
    if obj.name.startswith("leg_F"):
        foot = -0.024 if near else 0.044
        rings = ((0.94, 0.0, 0.102, 0.126), (0.68, -0.036, 0.082, 0.093),
                 (0.46, -0.009, 0.066, 0.078), (0.28, foot + 0.025, 0.053, 0.056),
                 (0.14, foot + 0.014, 0.055, 0.055), (0.0, foot - 0.027, 0.076, 0.079))
    else:
        foot = 0.105 if near else -0.026
        rings = ((0.968, 0.0, 0.122, 0.149), (0.72, -0.095, 0.097, 0.116),
                 (0.50, 0.051, 0.065, 0.080), (0.30, foot + 0.014, 0.054, 0.057),
                 (0.14, foot - 0.003, 0.054, 0.061), (0.0, foot - 0.031, 0.076, 0.081))
    for z, forward, width, depth in rings:
        spread = side * max(0.0, 0.72 - z) * 0.038
        points.extend((x + spread + math.cos(a) * width, y + forward + math.sin(a) * depth, z)
                      for a in (math.tau * i / 6 for i in range(6)))
    for row in range(len(rings) - 1):
        for i in range(6):
            a = row * 6 + i
            b = row * 6 + (i + 1) % 6
            faces.extend(((a, a + 6, b), (b, a + 6, b + 6)))
    last = (len(rings) - 1) * 6
    faces.extend((0, i, i + 1) for i in range(1, 5))
    faces.extend((last, last + i + 1, last + i) for i in range(1, 5))
    replace_mesh(obj, points, faces, material)


def lower_leg(point):
    _, y, z = point
    grain, height = mottling(point)
    detail = (grain - 0.5) * 0.095 + height * 0.018
    if z < 0.106 + 0.012 * grain:
        tone = (0.216, 0.163, 0.132)
    else:
        stocking = max(0.0, min(1.0, (0.465 - z + 0.043 * grain) / 0.225))
        shade = 0.020 if y > 0.20 else 0.0
        tone = (0.462 - 0.231 * stocking - shade, 0.239 - 0.104 * stocking - shade,
                0.127 - 0.041 * stocking - shade)
    return tuple(channel + detail for channel in tone) + (1.0,)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH" and not obj.hide_get()}
    legs = [name for name in parts if name.startswith("leg_")]
    for name in legs:
        obj = parts[name]
        material = obj.data.materials[0]
        leg_geometry(obj, material)
        bake(obj, material, sample=lower_leg, tile=24, image_name="Horse stockings " + name)
    out = ENEMIES / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["head"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(f.vertices) - 2 for obj in parts.values() for f in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/enemies/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Tapered legs, angled hocks and dark stockings")
    meta["parts"].update({name: "#bcbcbc" for name in legs})
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
