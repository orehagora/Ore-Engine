"""Shorten the cow's muzzle and give its ears a broader silhouette."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_cow_face import shape_part
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import ENEMIES, bake
from model_editor_splash_demo import select

SOURCE = ENEMIES / "cow_coat/cow_coat.blend"
NAME = "cow_muzzle"
FRONT = -1.034


def muzzle(point):
    x, y, z = point
    if y < -1.04:
        return x, FRONT, 0.831 + (z - 0.826) * 1.67
    lift = max(0.0, 0.93 - z) * 0.31
    return x, y + max(0.0, -y - 0.80) * 0.12, z + lift


def ear(point):
    x, y, z = point
    width = min(1.0, max(0.0, (abs(x) - 0.12) / 0.15))
    return x, y + (y + 0.618) * 0.80 * width, z - 0.038 * width


def paint_muzzle(point):
    x, y, z = point
    grain, height = mottling(point)
    detail = (grain - 0.5) * 0.075 + height * 0.015
    gap = abs(abs(x) - 0.064 - (z - 0.882) * 0.17)
    if y < FRONT + 0.005 and gap < 0.020 and abs(z - 0.883) < 0.031:
        return (0.29 + detail, 0.152 + detail, 0.13 + detail, 1.0)
    if y < FRONT + 0.008 and gap < 0.029 and abs(z - 0.883) < 0.039:
        detail -= 0.10
    detail -= max(0.0, 0.88 - z) * 0.36
    return (0.689 + detail, 0.382 + detail, 0.326 + detail, 1.0)


def paint_ear(point):
    _, y, z = point
    grain, height = mottling(point)
    detail = (grain - 0.5) * 0.052 + height * 0.015
    detail += max(0.0, -y - 0.64) * 0.10 + max(0.0, z - 1.17) * 0.28
    return (0.167 + detail, 0.142 + detail, 0.138 + detail, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH" and not obj.hide_get()}
    for name, transform, sample in (("muzzle", muzzle, paint_muzzle), ("ears", ear, paint_ear)):
        obj = parts[name]
        shape_part(obj, transform)
        bake(obj, obj.data.materials[0], sample=sample, image_name="Cow " + name + " paint")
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
                variant_of=meta["path"], describe="Shorter flat muzzle, distinct nostrils and broader ears")
    meta["parts"].update(muzzle="#bcbcbc", ears="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
