"""Apply split gray-brown bark to the reviewed dead tree mesh."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_tree_dead_crooked/na_tree_dead_crooked.blend"
NAME = "na_tree_dead_split_bark"


def bark(point):
    x, y, z = point
    grain_warp = 0.17 * math.sin(z * 17 + y * 8)
    strips = hash_cell(
        math.floor(30 * x - 9 * z + grain_warp),
        math.floor(29 * y + 5 * z - grain_warp),
        math.floor(8 * z + 5 * x),
    )
    patches = hash_cell(math.floor(11 * x + 4 * z), math.floor(11 * y), math.floor(11 * z))
    flecks = hash_cell(math.floor(61 * x), math.floor(61 * y), math.floor(53 * z))
    shade = (strips - 0.5) * 0.16 + (patches - 0.5) * 0.10 + (flecks - 0.5) * 0.038
    shade -= 0.064 * max(0.0, (0.24 - strips) / 0.24)
    shade -= 0.025 * max(0.0, 1 - z / 0.32)
    return (0.226 + shade, 0.192 + shade * 0.96, 0.149 + shade * 0.86, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    trunk = bpy.data.objects["trunk"]
    bake(trunk, trunk.data.materials[0], sample=bark, tile=24, image_name="Split gray-brown bark")
    trunk.data.materials[0].name = "Split gray-brown bark"
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select([trunk], trunk)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(
        name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb",
        variant_of=meta["path"], score=0,
        describe="Crooked dead tree with broken gray-brown bark grain and tapered forks",
    )
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
