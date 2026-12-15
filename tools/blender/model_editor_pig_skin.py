"""Repaint the pig's skin while preserving the edited face and silhouette."""

import json
import math
import sys
from functools import partial
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import ENEMIES, bake, hash_cell
from model_editor_splash_demo import select

SOURCE = ENEMIES / "pig_face/pig_face.blend"
NAME = "pig_skin"


def skin(point, part):
    x, y, z = point
    grain, height = mottling(point)
    speckle = hash_cell(math.floor(x * 53), math.floor(y * 61), math.floor(z * 57))
    detail = (grain - 0.5) * 0.106 + height * 0.016 + (speckle - 0.5) * 0.031
    if part.startswith("leg_") and z < 0.077 + 0.026 * y:
        return (0.24 + detail, 0.13 + detail, 0.103 + detail, 1.0)
    shade = detail - max(0.0, 0.63 - z) * 0.122
    if part == "head":
        shade -= min(0.052, max(0.0, abs(x) - 0.16) * 0.22) * (z > 0.71)
    return (0.684 + shade, 0.431 + shade, 0.373 + shade, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    repainted = [name for name in parts if name in ("body", "head") or name.startswith("leg_")]
    for name in repainted:
        obj = parts[name]
        tile = 48 if name in ("body", "head") else 24
        bake(obj, obj.data.materials[0], sample=partial(skin, part=name),
             tile=tile, image_name="Pig skin " + name)
    out = ENEMIES / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["head"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/enemies/{NAME}/{NAME}.glb", score=0,
                variant_of=meta["path"], describe="Soft mottled pink skin with shaded belly and dark hooves")
    meta["parts"].update({name: "#bcbcbc" for name in repainted})
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
