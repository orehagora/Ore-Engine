"""Cover the cliff's rock edge with broken, mottled turf."""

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
from model_editor_cliff_grass_lip import COLUMNS, grain
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_cliff_fractures/na_cliff_fractures.blend"
NAME = "na_cliff_turf_fringe"


def turf_fringe(side, rock):
    count = len(COLUMNS)
    side_points = [side.matrix_world @ v.co for v in side.data.vertices]
    rock_points = [rock.matrix_world @ v.co for v in rock.data.vertices]
    assert len(side_points) == 2 * count and len(rock_points) == 3 * count + 1
    points, faces = [], []
    for i in range(count):
        j = (i + 1) % count
        lower_a, lower_b = side_points[i], side_points[j]
        upper_a, upper_b = side_points[count + i], side_points[count + j]
        waist_b = rock_points[count + j]
        normal = (lower_b - lower_a).cross(upper_a - lower_a)
        normal.z = 0
        normal.normalize()
        # The extension is on the upper rock triangle, offset just enough to draw cleanly.
        width = (lower_b - lower_a).length
        segments = max(3, round(width * 12))
        start = len(points)
        for k in range(segments + 1):
            t = k / segments
            edge = lower_a.lerp(lower_b, t)
            top = upper_a.lerp(upper_b, t)
            if k == 0 or k == segments:
                bottom = edge.copy()
            else:
                patch = hash_cell(i, k // 2, 19)
                teeth = hash_cell(i, k, 31)
                drop = 0.009 + 0.088 * patch + 0.021 * teeth
                bottom = edge.lerp(waist_b, drop) + normal * 0.009
            points.extend((bottom, top))
        for k in range(segments):
            a = start + k * 2
            faces.extend(((a, a + 2, a + 1), (a + 2, a + 3, a + 1)))
    replace_mesh(side, points, faces, side.data.materials[0])


def turf_color(point, edge=False):
    x, y, z = point
    patch = grain(x * 7.7 - y * 2.1, y * 6.2 + x * 1.9, 0)
    fleck = grain(x * 18, y * 20, z * 14 if edge else 0)
    chips = grain(x * 38, y * 40, z * 33)
    highlight = 0.157 * patch + 0.120 * fleck + 0.047 * chips
    gold = max(0.0, patch + fleck * 0.5) * 0.180
    soil = max(0.0, -fleck + patch * 0.32 - 0.16) * 0.24 if edge else 0
    shade = 0.046 if edge else 0
    return (0.283 + highlight - shade + gold + soil * 0.32,
            0.348 + highlight - shade + gold * 0.56 - soil,
            0.065 + highlight * 0.34 + gold * 0.23 + soil * 0.15, 1)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    side, top, rock = (parts[key] for key in ("grass_side", "grass_top", "rock"))
    turf_fringe(side, rock)
    bake(side, side.data.materials[0], sample=lambda point: turf_color(point, edge=True),
         tile=14, image_name="Broken turf fringe")
    bake(top, top.data.materials[0], sample=turf_color, tile=26, image_name="Olive and gold grass")
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), rock)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0, size=size,
                variant_of=meta["path"], triangles=sum(len(obj.data.polygons) for obj in parts.values()),
                describe="Cliff with broken mineral faces, irregular grass fringe and mottled turf")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
