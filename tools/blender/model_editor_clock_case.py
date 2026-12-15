"""Deepen the clock case and define its inner walnut bevel."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_clock_dial import MID, PROPS, walnut
from model_editor_cow_face import shape_part
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = PROPS / "fu_clock_aged/fu_clock_aged.blend"
NAME = "fu_clock_case"


def deeper_case(point):
    x, y, z = point
    return x, y + 0.015 if y > 0.0 else y, z


def stained_walnut(point):
    x, y, z = point
    red, green, blue, alpha = walnut(point)
    dx, dz = abs(x), abs(z - MID)
    bevel = max(dx, dz, (dx + dz) / math.sqrt(2))
    inner = max(0.0, 1.0 - (bevel - 0.190) / 0.019)
    polish = max(0.0, 1.0 - abs(bevel - 0.218) / 0.015)
    shade = 0.036 * polish - 0.066 * inner - 0.036 * max(0.0, (y + 0.022) / 0.067)
    return (red - 0.019 + shade, green - 0.009 + shade * 0.86, blue + shade * 0.71, alpha)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    case = parts["case"]
    shape_part(case, deeper_case)
    bake(case, case.data.materials[0], sample=stained_walnut, tile=36, image_name="Clock shaded walnut bevel")
    out = PROPS / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), case)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta["size"][2] = round(meta["size"][2] + 0.015, 4)
    meta.update(name=NAME, path=f"res://assets/props/{NAME}/{NAME}.glb", score=0, variant_of=meta["path"],
                describe="Deeper walnut case and shaded inner bevel around a muted ivory dial")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
