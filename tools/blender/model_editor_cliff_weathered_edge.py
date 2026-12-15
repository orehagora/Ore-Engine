"""Let the cliff's turf taper into soil and weathered stone."""

import json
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
from model_editor_cliff_grass_lip import COLUMNS, grain, world
from model_editor_cliff_turf_fringe import turf_color
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_cliff_turf_fringe/na_cliff_turf_fringe.blend"
NAME = "na_cliff_weathered_edge"


def soften_ribs(rock):
    matrix = rock.matrix_world
    inverse = matrix.inverted()
    # Bring selected recessed points forward. The foot and grass junction stay locked.
    for column, forward, shift in ((4, 0.16, 0.065), (6, 0.22, -0.045), (8, 0.14, 0.065)):
        vertex = rock.data.vertices[len(COLUMNS) + column]
        vertex.co = inverse @ (matrix @ vertex.co + Vector(world((shift, forward, 0))))
    rock.data.update()


def edge_painter(top):
    boundary = [top.matrix_world @ v.co for v in top.data.vertices][:len(COLUMNS)]
    segments = []
    for a, b in zip(boundary, boundary[1:] + boundary[:1]):
        dx, dy, dz = b - a
        segments.append((a.x, a.y, a.z, dx, dy, dz, 1 / (dx * dx + dy * dy)))

    def sample(point, normal):
        x, y, z = point
        closest = float("inf")
        lip = z
        for ax, ay, az, dx, dy, dz, inverse_length in segments:
            t = min(1, max(0, ((x - ax) * dx + (y - ay) * dy) * inverse_length))
            distance = (ax + dx * t - x) ** 2 + (ay + dy * t - y) ** 2
            if distance < closest:
                closest = distance
                lip = az + dz * t
        clump = grain(x * 14, y * 15, 7)
        fleck = grain(x * 30 + z * 8, y * 29, z * 24)
        thickness = 0.075 + max(0, clump + 0.10) * 0.22
        grass = max(0, min(1, (thickness - (lip - z) + fleck * 0.044) / 0.052 + 0.5))
        green = turf_color(point, edge=True)
        stone = fractured_stone(point, normal)
        soil = (stone[0] * 0.89 + 0.024, stone[1] * 0.84 + 0.012, stone[2] * 0.71)
        return (*(color * grass + earth * (1 - grass) for color, earth in zip(green[:3], soil)), 1)

    return sample


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    side, top, rock = (parts[key] for key in ("grass_side", "grass_top", "rock"))
    soften_ribs(rock)
    bake(rock, rock.data.materials[0], tile=24, image_name="Weathered fracture faces", face_sample=fractured_stone)
    bake(side, side.data.materials[0], tile=12, image_name="Thin grass over exposed soil", face_sample=edge_painter(top))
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
                variant_of=meta["path"], describe="Grassy cliff with thin turf, exposed soil and broader faces")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
