"""Fit a hollow vase profile and paint its cobalt ornament into the glaze."""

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
from model_editor_jar_clay import lathe
from model_editor_sheep_coat import mottling
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "c_vase_refined/c_vase_refined.glb"
NAME = "c_vase_glaze"
CY = 0.013


def glaze_grain(point):
    x, y, z = point
    grain, height = mottling(point * 1.10)
    fine = hash_cell(math.floor(x * 72), math.floor(y * 69), math.floor(z * 71)) - 0.5
    shade = (grain - 0.5) * 0.113 + height * 0.017 + fine * 0.031
    shade -= max(0.0, 0.26 - z) * 0.21
    return shade


def paint_vase(point):
    x, y, z = point
    grain = glaze_grain(point)
    angle = (math.atan2(y - CY, x) + math.pi * 0.5) % math.tau
    wave = angle * 11 / math.tau
    fraction = wave - math.floor(wave)
    peak = 1.0 - abs(2.0 * fraction - 1.0)
    height = z + 0.0027 * math.sin(5 * angle - 0.34)
    band = abs(height - 0.493) < 0.014 or abs(height - 0.664) < 0.013
    zigzag = 0.532 < height < 0.552 + 0.072 * peak
    dot = abs(fraction - 0.06) * 0.15 + abs(height - 0.603) < 0.017
    if band or zigzag or dot:
        return (0.195 + grain * 0.44, 0.220 + grain * 0.51, 0.294 + grain * 0.62, 1.0)
    neck = max(0.0, 1.0 - abs(z - 0.849) / 0.075) * 0.052
    return (0.548 + grain - neck, 0.454 + grain - neck, 0.329 + grain * 0.90 - neck, 1.0)


def paint_mouth(point):
    x, y, z = point
    shade = glaze_grain(point)
    radius = math.hypot(x, y - CY)
    depth = min(1.0, max(0.0, (0.97 - z) / 0.17)) if radius < 0.139 else 0.0
    flash = 0.052 if z > 0.978 else 0.0
    return (0.544 + shade - depth * 0.325 + flash, 0.449 + shade - depth * 0.275 + flash,
            0.325 + shade * 0.87 - depth * 0.198 + flash, 1.0)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    old_band = parts.pop("band")
    old_band.hide_set(True)
    old_band.hide_render = True
    body, mouth = parts["vase"], parts["mouth"]
    lathe(body, body.data.materials[0],
          ((0.0, 0.117), (0.016, 0.132), (0.094, 0.147), (0.234, 0.182), (0.387, 0.223),
           (0.526, 0.26), (0.601, 0.267), (0.681, 0.237), (0.753, 0.172), (0.821, 0.119),
           (0.874, 0.110), (0.927, 0.119), (0.952, 0.139)), CY, close_first=True)
    lathe(mouth, mouth.data.materials[0],
          ((0.942, 0.132), (0.975, 0.163), (0.993, 0.166), (0.994, 0.140),
           (0.979, 0.124), (0.929, 0.092), (0.855, 0.085), (0.803, 0.083)), CY, close_last=True)
    bake(body, body.data.materials[0], sample=paint_vase, tile=24, image_name="Vase cream glaze and cobalt zigzag")
    bake(mouth, mouth.data.materials[0], sample=paint_mouth, tile=16, image_name="Vase lip and interior")
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), body)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vert.co for obj in parts.values() for vert in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=triangles, variant_of=meta["path"], describe="Cream vase, cobalt zigzag and hollow flared mouth")
    meta["parts"] = {"vase": "#bcbcbc", "mouth": "#bcbcbc"}
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
