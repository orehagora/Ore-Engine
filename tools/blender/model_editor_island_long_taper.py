"""Lengthen the island's stone point and bring out the lit leaf clusters."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy
import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_catalogue import image_array, image_from_pixels, texture_nodes
from model_editor_chest_ironwork import LEVEL
from model_editor_island_stone_shoulders import move_vertices
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_island_stone_shoulders/na_island_stone_shoulders.blend"
NAME = "na_island_long_taper"
TIP_EXTENSION = 0.36


def lengthen_taper(point):
    x, y, z = point
    weight = max(0.0, 1 - z / 1.10) ** 1.14
    return x - 0.027 * weight, y + 0.037 * weight, z - TIP_EXTENSION * weight


def bring_out_highlights(parts):
    textures = {}
    for part in parts:
        for index, original in texture_nodes(part).items():
            source = original.image
            if source not in textures:
                pixels = image_array(source)
                r, g, b = [pixels[:, :, channel].copy() for channel in range(3)]
                leaves = (g > r * 1.08) & (g > b * 1.35) & (g > 0.05)
                midpoint, upper = np.quantile(g[leaves], (0.47, 0.91))
                span = max(0.045, upper - midpoint)
                highlight = np.clip((g - midpoint) / span, 0, 1.45)
                shaded = np.clip((midpoint - g) / span, 0, 1.2)
                pixels[:, :, 0] = np.clip(r + leaves * (0.089 * highlight - 0.033 * shaded), 0, 1)
                pixels[:, :, 1] = np.clip(g + leaves * (0.093 * highlight - 0.052 * shaded), 0, 1)
                pixels[:, :, 2] = np.clip(b + leaves * (0.026 * highlight - 0.009 * shaded), 0, 1)
                textures[source] = image_from_pixels(f"{source.name} island foliage", pixels)
            material = part.data.materials[index].copy()
            part.data.materials[index] = material
            material.node_tree.nodes[original.name].image = textures[source]


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name in ("rock", "earth"):
        move_vertices(parts[name], lengthen_taper)
    bring_out_highlights([parts["crown"], parts["crown_clusters"]])
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["rock"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"],
                describe="Floating island with a long slate point and sunlit leaf clusters")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
