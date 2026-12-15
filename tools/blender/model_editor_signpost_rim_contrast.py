"""Bring out worn top edges and iron highlights using the saved UV maps."""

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
from model_editor_signpost_plank_grain import REGIONS
from model_editor_splash_demo import select

SOURCE = LEVEL / "sg_signpost_plank_grain/sg_signpost_plank_grain.blend"
NAME = "sg_signpost_rim_contrast"


def contrast_board(rgb):
    face, end, top = (rgb[start:start + height] for start, height in REGIONS)
    end *= (0.75, 0.70, 0.67)
    top *= (1.18, 1.15, 1.08)
    top += (0.041, 0.022, 0.009)
    edge = face[-6:]
    row = np.linspace(0.0, 1.0, len(edge), dtype=np.float32)[:, None]
    exposed = np.maximum(0, edge[:, :, 0] - 0.22) * row
    edge += exposed[:, :, None] * (0.21, 0.176, 0.078)


def contrast_iron(rgb):
    light = rgb[:, :, 1].copy()
    highlight = np.clip((light - 0.129) / 0.1, 0, 1) ** 1.4
    rgb += highlight[:, :, None] * (0.060, 0.079, 0.108)


def edit_atlas(obj, transform, name):
    for index, node in texture_nodes(obj).items():
        pixels = image_array(node.image)
        rgb = pixels[:, :, :3]
        transform(rgb)
        np.clip(rgb, 0, 1, out=rgb)
        material = obj.data.materials[index].copy()
        obj.data.materials[index] = material
        material.name = name
        material.node_tree.nodes[node.name].image = image_from_pixels(name, pixels)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    edit_atlas(parts["board"], contrast_board, "Sunlit wood and dark end grain")
    edit_atlas(parts["fasteners"], contrast_iron, "Cool worn iron edges")
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["board"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0, variant_of=meta["path"],
                describe="Wooden signpost with bright worn top grain, dark end grain, and highlighted iron fasteners")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
