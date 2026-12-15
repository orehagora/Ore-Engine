"""Bake contour-following fleece onto the approved sheep silhouette."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_uvs
from model_editor_splash_demo import select

ENEMIES = Path(__file__).resolve().parents[2] / "assets/enemies"
SOURCE = ENEMIES / "sheep_fit/sheep_fit.blend"
NAME = "sheep_wool"
TILE = 32
TONE = (0.62, 0.53, 0.44)


def hash_cell(x, y, z):
    value = ((x * 73856093) ^ (y * 19349663) ^ (z * 83492791)) & 0xffffffff
    value ^= value >> 16
    value = (value * 0x45d9f3b) & 0xffffffff
    return ((value ^ (value >> 16)) & 255) / 255


def fleece(point):
    # Sample in world space so patches cross triangles without following their UV seams.
    x, y, z = point
    cell = tuple(math.floor(v) for v in (x * 18 + z * 2, y * 17 - x * 2, z * 13 + y * 2))
    grain = tuple(math.floor(v * 47) for v in point)
    frequency = hash_cell(*cell) * 0.15 + hash_cell(*grain) * 0.04 - 0.095
    underside = max(0.0, 0.64 - z) * 0.16
    return tuple(channel + frequency - underside for channel in TONE) + (1.0,)


def bake(obj, original_material, sample=fleece, tile=TILE, image_name=None, face_sample=None):
    faces = obj.data.polygons
    width = 1 << math.ceil(math.log2(math.ceil(math.sqrt(len(faces))) * tile))
    pixels = [0.0] * (width * width * 4)
    coordinates = {}
    normal_transform = obj.matrix_world.to_3x3().inverted().transposed() if face_sample else None
    for face in faces:
        assert len(face.vertices) == 3
        tx = face.index % (width // tile) * tile
        ty = face.index // (width // tile) * tile
        a, b, c = [obj.matrix_world @ obj.data.vertices[i].co for i in face.vertices]
        if normal_transform is not None:
            normal = (normal_transform @ face.normal).normalized()
        low, high = 1.5, tile - 1.5
        corners = [(low, low), (high, low), (low, high)]
        for loop, (u, v) in zip(face.loop_indices, corners):
            coordinates[loop] = ((tx + u) / width, (ty + v) / width)
        for row in range(tile):
            for column in range(tile):
                u = max(0.0, (column - 1) / (high - low))
                v = max(0.0, (row - 1) / (high - low))
                scale = max(1.0, u + v)
                index = ((ty + row) * width + tx + column) * 4
                point = a + (b - a) * (u / scale) + (c - a) * (v / scale)
                pixels[index:index + 4] = face_sample(point, normal) if face_sample else sample(point)
    set_uvs(obj.data.uv_layers.active, coordinates)
    atlas = bpy.data.images.new(image_name or obj.name + "_wool", width=width, height=width, alpha=False)
    atlas.colorspace_settings.name = "sRGB"
    atlas.pixels.foreach_set(pixels)
    atlas.update()
    atlas.pack()
    material = original_material.copy()
    material.name = obj.name + " wool"
    texture = next(node for node in material.node_tree.nodes if node.type == "TEX_IMAGE")
    texture.image = atlas
    texture.interpolation = "Closest"
    obj.data.materials[0] = material


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = [obj for obj in bpy.context.scene.objects if obj.type == "MESH" and not obj.hide_get()]
    for obj in parts:
        if obj.name in ("body", "fleece_cap"):
            bake(obj, obj.data.materials[0])
    out = ENEMIES / NAME
    out.mkdir(exist_ok=True)
    select(parts, bpy.data.objects["head"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/enemies/{NAME}/{NAME}.glb",
                variant_of=meta["path"], describe="Warm mottled wool on the selected sheep shape")
    meta["parts"].update(body="#bcbcbc", fleece_cap="#bcbcbc")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated bake and export: {perf_counter() - started:.2f} seconds")
