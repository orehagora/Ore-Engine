"""Shape broad, broken slabs beneath the graded cliff turf."""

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
from model_editor_cliff_fractures import fractured_stone
from model_editor_cliff_grass_lip import COS, COLUMNS, grain, world
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_cliff_turf_fringe/na_cliff_turf_fringe.blend"
NAME = "na_cliff_broken_slabs"
FOOT = {1: (0.10, 0.09), 2: (0.05, 0.18), 3: (0.19, 0.18), 4: (0.16, 0.14),
        5: (0.09, 0.16), 6: (0.12, 0.08), 7: (0.06, 0.00), 8: (-0.07, -0.07),
        9: (-0.14, -0.18), 10: (-0.11, -0.15)}
WAIST = {1: (0.03, 0.00, -0.19), 2: (0.14, 0.13, -0.29), 3: (0.28, 0.22, -0.35),
         4: (0.26, 0.38, 0.36), 5: (-0.07, 0.27, 0.26), 6: (0.03, 0.34, -0.16),
         7: (0.01, 0.22, -0.08), 8: (-0.05, 0.12, 0.20), 9: (-0.10, -0.11, 0.14)}


def shape_slabs(rock):
    count = len(COLUMNS)
    assert len(rock.data.vertices) == count * 3 + 1
    matrix, inverse = rock.matrix_world, rock.matrix_world.inverted()
    offsets = {index: (*offset, 0) for index, offset in FOOT.items()}
    offsets.update({index + count: offset for index, offset in WAIST.items()})
    for index, offset in offsets.items():
        vertex = rock.data.vertices[index]
        vertex.co = inverse @ (matrix @ vertex.co + Vector(world(offset)))
    rock.data.update()


def stone(point, normal):
    base = fractured_stone(point, normal)
    x, y, z = point
    across = COS * x + 0.5 * y
    depth = 0.5 * x - COS * y
    slope = across - z * 0.35 + 0.13 * math.sin(z * 2.2 + depth * 3.3)
    band = math.sin(slope * 8.4 + z * 1.3) * 0.5
    patch = grain(slope * 12, depth * 9 - across * 2, z * 8)
    oxide = max(0.0, band + 0.67 * patch - 0.035)
    slate = max(0.0, -band - 0.47 * patch)
    front = max(0.0, 0.5 * normal.x - COS * normal.y)
    shoulder = COS * normal.x + 0.5 * normal.y
    shade = 0.032 * front - 0.045 * max(0.0, shoulder)
    return (base[0] * 0.86 + 0.022 + shade + oxide * 0.162 - slate * 0.035,
            base[1] * 0.86 + 0.020 + shade + oxide * 0.095 - slate * 0.019,
            base[2] * 0.86 + 0.019 + shade + oxide * 0.036 + slate * 0.018, 1)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    rock = parts["rock"]
    shape_slabs(rock)
    bake(rock, rock.data.materials[0], tile=27, image_name="Oxide and slate on broken slabs", face_sample=stone)
    rock.data.materials[0].name = "Oxide and slate on broken slabs"
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), rock)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vertex.co for obj in parts.values() for vertex in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], describe="Grassy cliff with broad broken slabs and slanted mineral deposits")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
