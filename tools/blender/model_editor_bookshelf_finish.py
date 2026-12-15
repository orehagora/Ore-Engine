"""Mellow the colors in the existing bookshelf atlases without a rebake."""

import json
import sys
from array import array
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_splash_demo import select

PROPS = Path(__file__).resolve().parents[2] / "assets/props"
SOURCE = PROPS / "fu_bookshelf_volumes/fu_bookshelf_volumes.blend"
NAME = "fu_bookshelf_finish"


def mellow_covers(obj):
    texture = next(node for node in obj.data.materials[0].node_tree.nodes if node.type == "TEX_IMAGE")
    source = texture.image
    width, height = source.size
    pixels = array("f", [0.0]) * (width * height * 4)
    source.pixels.foreach_get(pixels)
    for i in range(0, len(pixels), 4):
        red, green, blue = pixels[i], pixels[i + 1], pixels[i + 2]
        paper = red > 0.36 and green > 0.31 and 0.038 < red - green < 0.096 and 0.096 < green - blue < 0.156
        luma = 0.24 * red + 0.62 * green + 0.14 * blue
        chroma = 1.0 if paper else 0.81
        brightness = 0.90 if paper else 0.944
        for channel in range(3):
            pixels[i + channel] = (luma + (pixels[i + channel] - luma) * chroma) * brightness
    image = bpy.data.images.new("Books mellow " + obj.name, width=width, height=height, alpha=False)
    image.colorspace_settings.name = source.colorspace_settings.name
    image.pixels.foreach_set(pixels)
    image.update()
    image.pack()
    texture.image = image


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    for name, obj in parts.items():
        if name.startswith("books_"):
            mellow_covers(obj)
    out = PROPS / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["wood"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/props/{NAME}/{NAME}.glb", score=0,
                variant_of=meta["path"], describe="Mellow covers and toned paper on a shaded timber shelf")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
