"""Keep the floating island's turf green all the way to its hanging edge."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import grain
from model_editor_island_rooted import RIM
from model_editor_island_rooted_turf import living_turf
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_island_rooted_turf/na_island_rooted_turf.blend"
NAME = "na_island_green_rim"


def cover_rim(lip, earth):
    matrix, inverse = lip.matrix_world, lip.matrix_world.inverted()
    count = len(RIM)
    subdivisions = len(lip.data.vertices) // (2 * count)
    assert subdivisions == 4
    ground = [earth.matrix_world @ vertex.co for vertex in earth.data.vertices]
    width = count * subdivisions
    assert len(ground) == 2 * count and len(lip.data.vertices) == width * 2
    for i in range(count):
        j = (i + 1) % count
        a, b = ground[count + i], ground[count + j]
        top = matrix @ lip.data.vertices[width + i * subdivisions].co
        outward = (b - a).cross(top - a)
        outward.z = 0
        outward.normalize()
        for k in range(subdivisions):
            vertex = lip.data.vertices[i * subdivisions + k]
            old = matrix @ vertex.co
            edge = a.lerp(b, k / subdivisions)
            # Choose a point below the soil join and just outside its surface.
            # Use the existing silhouette wherever the previous grass already hung lower.
            drop = 0.075 + hash_cell(i, k, 52) * 0.082
            target = edge.lerp(ground[j], drop)
            if old.z < target.z:
                target = old
            vertex.co = inverse @ (target + outward * 0.015)
    lip.data.update()


def green(point, edge=False):
    r, g, b, alpha = living_turf(point, edge)
    x, y, z = point
    blade = grain(x * 29 + z * 14, y * 27, z * 23)
    r *= 0.78 if edge else 0.89
    g = max(g + 0.021 + 0.055 * blade, r * 1.36)
    return r, g, b * 0.91, alpha


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    rim, top = parts["grass_side"], parts["grass_top"]
    cover_rim(rim, parts["earth"])
    bake(rim, rim.data.materials[0], tile=14, image_name="Green grass fringe",
         sample=lambda point: green(point, edge=True))
    bake(top, top.data.materials[0], tile=18, image_name="Green turf shelf", sample=green)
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
                variant_of=meta["path"], describe="Rooted floating island with a continuous green turf fringe")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
