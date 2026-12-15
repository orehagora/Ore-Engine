"""Break the cliff ribs and widen the rock foot under the saved turf."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import COLUMNS, COS, grain, stone, world
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_cliff_grass_lip/na_cliff_grass_lip.blend"
NAME = "na_cliff_fractures"
# Independent displacements for the foot and break halfway up each rib.
FOOT = (
    (-0.04, -0.02), (-0.15, 0.04), (-0.17, 0.07), (-0.08, 0.02), (0.02, 0.10),
    (-0.04, 0.12), (0.07, 0.04), (0.09, 0.04), (0.17, 0.06), (0.20, 0.04),
    (0.17, -0.05), (0.13, -0.07), (0.03, -0.07), (-0.07, -0.07), (-0.08, -0.04),
)
FRACTURES = (
    (0.15, -0.02, -0.15), (0.25, -0.07, 0.28), (0.04, -0.18, 0.14),
    (0.16, -0.17, 0.24), (-0.15, -0.16, -0.41), (-0.08, -0.02, -0.24),
    (0.12, -0.20, 0.22), (0.11, 0.03, 0.10), (-0.17, -0.16, -0.31),
    (-0.19, -0.03, 0.17), (-0.22, 0.03, -0.03), (-0.05, 0.05, -0.17),
    (0.0, 0.08, 0.19), (0.07, 0.08, -0.06), (0.16, 0.04, 0.23),
)


def break_ribs(rock):
    count = len(COLUMNS)
    assert len(rock.data.vertices) == 3 * count + 1
    matrix = rock.matrix_world
    inverse = matrix.inverted()
    offsets = [(*point, 0) for point in FOOT] + list(FRACTURES)
    for vertex, offset in zip(rock.data.vertices, offsets):
        vertex.co = inverse @ (matrix @ vertex.co + Vector(world(offset)))
    rock.data.update()


def fractured_stone(point, normal):
    r, g, b, alpha = stone(point, normal)
    x, y, z = point
    across = COS * x + 0.5 * y
    depth = 0.5 * x - COS * y
    drift = across - z * 0.24 + 0.06 * math.sin(z * 4 + depth * 3)
    deposit = grain(drift * 9, depth * 8 + z * 3, z * 8)
    flakes = grain(drift * 16 + depth * 3, depth * 16, 14 * z)
    warm = max(0, deposit + 0.10) * 0.135
    cold = max(0, -deposit - 0.05) * 0.118
    glint = max(0, flakes - 0.31) * 0.14
    return (r + warm - cold + glint, g + warm * 0.66 - cold * 0.64 + glint,
            b + warm * 0.16 - cold * 0.15 + 0.017 + glint, alpha)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    rock = parts["rock"]
    break_ribs(rock)
    bake(rock, rock.data.materials[0], tile=26, image_name="Fractured mineral faces", face_sample=fractured_stone)
    rock.data.materials[0].name = "Fractured mineral faces"
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), rock)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vertex.co for obj in parts.values() for vertex in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0, size=size,
                variant_of=meta["path"], describe="Grassy cliff with staggered fractures and an uneven flared foot")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
