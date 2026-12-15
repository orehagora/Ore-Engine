"""Flatten the pig's snout and paint the two nostrils onto its front."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_pig_skin import skin
from model_editor_sheep_wool import ENEMIES, bake
from model_editor_splash_demo import select

SOURCE = ENEMIES / "pig_skin/pig_skin.blend"
NAME = "pig_snout"
FRONT = -0.765
CENTER = 0.508


def shape_snout(obj):
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    for vertex in obj.data.vertices:
        x, y, z = world @ vertex.co
        if y < -0.72:
            x *= 1.28 if abs(x) < 0.10 else 1.02
            y = FRONT
            z = CENTER + (z - CENTER) * 0.81
        vertex.co = local @ Vector((x, y, z))
    obj.data.update()


def paint_snout(point):
    x, y, z = point
    red, green, blue, _ = skin(point, "snout")
    gap = abs(abs(x) - 0.055)
    offset = z - CENTER
    if y <= FRONT + 0.003 and gap < 0.018 and -0.021 < offset < 0.027:
        return (0.265, 0.138, 0.119, 1.0)
    if y <= FRONT + 0.003 and gap < 0.026 and -0.029 < offset < 0.036:
        return (red - 0.11, green - 0.08, blue - 0.068, 1.0)
    return (red + 0.013, green - 0.004, blue - 0.004, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    snout = parts["snout"]
    shape_snout(snout)
    bake(snout, snout.data.materials[0], sample=paint_snout, image_name="Pig snout nostrils")
    out = ENEMIES / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["head"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/enemies/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], describe="Flatter snout and two distinct nostrils")
    meta["parts"]["snout"] = "#bcbcbc"
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
