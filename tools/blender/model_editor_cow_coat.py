"""Paint continuous dark markings onto the cow body and neck meshes."""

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

SOURCE = ENEMIES / "cow_face/cow_face.blend"
NAME = "cow_coat"


def patch_distance(x, y, z):
    side = 0.055 if x < 0.0 else 0.0
    flank = abs(x) - 0.29
    shoulder = ((y + 0.36 + 0.31 * (z - 0.96)) / 0.24) ** 2 + ((z - 0.98) / 0.30) ** 2
    saddle = ((y - 0.45 + side - 0.43 * (z - 0.97)) / 0.259) ** 2 + ((z - 1.02) / 0.273) ** 2
    rump = ((y - 0.90 - 0.27 * (z - 0.91)) / 0.159) ** 2 + ((z - 0.97) / 0.21) ** 2
    belly = ((y - 0.105 - side) / 0.092) ** 2 + ((z - 0.62) / 0.118) ** 2
    return min(shoulder + (flank / 0.37) ** 2, saddle + (flank / 0.49) ** 2,
               rump + (flank / 0.27) ** 2, belly + (flank / 0.26) ** 2)


def coat(point, part):
    x, y, z = point
    grain, height = mottling(point)
    grain -= 0.5
    fine = hash_cell(math.floor(x * 59), math.floor(y * 61), math.floor(z * 63)) - 0.5
    detail = grain * 0.10 + height * 0.023 + fine * 0.028
    shadow = max(0.0, 0.83 - z) * 0.12
    if part.startswith("leg_"):
        if z < 0.105 + 0.04 * y + grain * 0.015:
            return (0.222 + detail, 0.164 + detail, 0.134 + detail, 1.0)
    elif patch_distance(x, y, z) < 1.0 + 0.19 * grain + 0.055 * math.sin(21 * y + 24 * z):
        dark = detail * 0.72 - shadow * 0.34
        return (0.187 + dark, 0.16 + dark, 0.146 + dark, 1.0)
    shade = detail - shadow
    return (0.66 + shade, 0.554 + shade, 0.455 + shade, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects
             if obj.type == "MESH" and not obj.hide_get() and obj.name != "spots"}
    overlay = bpy.data.objects["spots"]
    overlay.hide_set(True)
    overlay.hide_render = True
    painted = [name for name in parts if name in ("body", "neck") or name.startswith("leg_")]
    for name in painted:
        obj = parts[name]
        tile = 48 if name in ("body", "neck") else 32
        bake(obj, obj.data.materials[0], sample=partial(coat, part=name), tile=tile,
             image_name="Cow hide " + name)
    out = ENEMIES / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["head"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    triangles = sum(len(face.vertices) - 2 for part in parts.values() for face in part.data.polygons)
    meta.update(name=NAME, path=f"res://assets/enemies/{NAME}/{NAME}.glb", triangles=triangles, score=0,
                variant_of=meta["path"], describe="Continuous cream and dark hide patches with darker hooves")
    meta["parts"].pop("spots")
    meta["parts"].update({name: "#bcbcbc" for name in painted})
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
