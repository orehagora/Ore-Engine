"""Shorten the banner suspension and soften the wooden post caps."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL
from model_editor_splash_demo import select

SOURCE = LEVEL / "sg_banner_hanging_loops/sg_banner_hanging_loops.blend"
NAME = "sg_banner_short_loops"
LIFT = 0.047


def move_heights(obj, heights):
    matrix, inverse = obj.matrix_world, obj.matrix_world.inverted()
    for vertex, delta in zip(obj.data.vertices, heights):
        point = matrix @ vertex.co
        point.z += delta
        vertex.co = inverse @ point
    obj.data.update()


def shorten_suspension(cloth, loops):
    rows_per_column = 6
    vertices_per_loop = 12
    assert len(cloth.data.vertices) == 17 * rows_per_column
    assert len(loops.data.vertices) == 3 * vertices_per_loop
    cloth_lift = [LIFT * (index % rows_per_column / (rows_per_column - 1)) ** 1.5
                  for index in range(len(cloth.data.vertices))]
    loop_lift = [LIFT if index % vertices_per_loop in (0, 1, 10, 11) else 0.0
                 for index in range(len(loops.data.vertices))]
    move_heights(cloth, cloth_lift)
    move_heights(loops, loop_lift)


def flatten_caps(posts):
    points = [posts.matrix_world @ v.co for v in posts.data.vertices]
    height = max(p.z for p in points)
    cap_bases = [p.z for p in points if p.z < height - 0.02]
    top = max(cap_bases) + 0.006
    move_heights(posts, [min(0.0, top - p.z) for p in points])


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    shorten_suspension(parts["cloth"], parts["loops"])
    flatten_caps(parts["posts"])
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["cloth"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], describe="Draped canvas banner with short hanging loops and low square caps")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
