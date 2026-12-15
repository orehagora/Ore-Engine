"""Give the recessed door clearer panel borders and a cooler wood finish."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_door_panels import OPENINGS, PANEL_HEIGHTS, PROPS, panel_paint, timber
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = PROPS / "fu_door_panels/fu_door_panels.blend"
NAME = "fu_door_finish"


def old_case(point):
    x, y, z = point
    red, green, blue, alpha = timber(point)
    patch = hash_cell(math.floor(x * 29), math.floor(y * 33), math.floor(z * 16)) - 0.5
    shade = patch * 0.047
    if z > 1.986 or abs(x) > 0.425:
        gap = min(abs(abs(x) - 0.449), abs(z - 1.995))
        shade -= 0.088 * max(0.0, 1.0 - gap / 0.036)
    return (max(0.03, red - 0.035 + shade), max(0.024, green - 0.015 + shade * 0.85),
            max(0.018, blue + shade * 0.65), alpha)


def framed_panel(point):
    x, _, z = point
    red, green, blue, alpha = panel_paint(point)
    x0, x1 = OPENINGS[0 if x < 0 else 1]
    z0, z1 = PANEL_HEIGHTS[0 if z < 1.0 else 1]
    edge = min(x - x0, x1 - x, z - z0, z1 - z)
    strength = max(0.0, min(1.0, (0.066 - edge) / 0.015))
    rim = 0.022 * max(0.0, 1.0 - abs(edge - 0.072) / 0.011)
    shade = rim - 0.127 * strength
    return (max(0.028, red - 0.030 + shade), max(0.022, green - 0.014 + shade * 0.88),
            max(0.018, blue + shade * 0.70), alpha)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name, sampler, tile in (("wood", old_case, 43), ("panel", framed_panel, 40)):
        obj = parts[name]
        bake(obj, obj.data.materials[0], sample=sampler, tile=tile, image_name="Door aged " + name)
    out = PROPS / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["wood"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/props/{NAME}/{NAME}.glb", score=0, variant_of=meta["path"],
                describe="Recessed panels with dark borders and cooler weathered timber")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
