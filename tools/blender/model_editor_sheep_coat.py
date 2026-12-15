"""Repaint the 78-point sheep's body with irregular, shaded wool tufts."""

import json
import math
import sys
from functools import lru_cache
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_sheep_wool import ENEMIES, bake, hash_cell
from model_editor_splash_demo import select

NAME = "sheep_coat"
SOURCE = ENEMIES / "sheep_face/sheep_face.blend"


@lru_cache(maxsize=16384)
def tuft(x, y, z):
    return (x + 0.32 + 0.36 * hash_cell(x, y, z),
            y + 0.32 + 0.36 * hash_cell(z, x + 19, y),
            z + 0.32 + 0.36 * hash_cell(y, z, x + 31),
            hash_cell(x + 2, y + 27, z + 13))


def mottling(point):
    x, y, z = point
    u = x * 25 + y * 4 + z * 6
    v = y * 25 - z * 5 - x * 2
    w = z * 25 + x * 3 - y * 4
    iu, iv, iw = math.floor(u + 0.5), math.floor(v + 0.5), math.floor(w + 0.5)
    best = float("inf")
    grain = 0.0
    height = 0.0
    for a in (iu - 1, iu):
        for b in (iv - 1, iv):
            for c in (iw - 1, iw):
                tx, ty, tz, tone = tuft(a, b, c)
                distance = (u - tx) ** 2 + (v - ty) ** 2 + (w - tz) ** 2
                if distance < best:
                    best, grain, height = distance, tone, w - tz
    return grain, height


def wool(point):
    _, y, z = point
    grain, height = mottling(point)
    shade = (grain - 0.5) * 0.125 + height * 0.046
    shade -= max(0.0, 0.72 - z) * 0.21
    shade -= max(0.0, y - 0.26) * 0.048
    return (0.602 + shade, 0.519 + shade, 0.438 + shade, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects
             if obj.type == "MESH" and not obj.hide_get()}
    body = parts["body"]
    bake(body, body.data.materials[0], sample=wool, tile=48, image_name="Sheep body tufts")
    out = ENEMIES / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["head"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/enemies/{NAME}/{NAME}.glb",
                variant_of=meta["path"], describe="Irregular fine wool tufts with a darker underside")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
