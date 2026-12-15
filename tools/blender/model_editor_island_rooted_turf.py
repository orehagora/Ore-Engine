"""Add irregular turf and visible roots to the floating island."""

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
from model_editor_cliff_grass_lip import grain, world
from model_editor_horse_saddle import replace_mesh
from model_editor_island_rooted import CENTER, RIM
from model_editor_island_slate_point import shelf_grass
from model_editor_island_stone_shoulders import move_vertices
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_island_long_taper/na_island_long_taper.blend"
NAME = "na_island_rooted_turf"
ROOT_CENTER = Vector(world(CENTER))


def build_turf(top, lip, earth):
    count = len(RIM)
    shelf = [top.matrix_world @ v.co for v in top.data.vertices]
    side = [lip.matrix_world @ v.co for v in lip.data.vertices]
    underside = [earth.matrix_world @ v.co for v in earth.data.vertices][:count]
    assert len(shelf) == count + 1 and len(side) == 2 * count
    outer, inner, toes = [], [], []
    for i in range(count):
        j = (i + 1) % count
        outward = (side[j] - side[i]).cross(shelf[i] - side[i])
        outward.z = 0
        outward.normalize()
        for k in range(4):
            t = k / 4
            rim = shelf[i].lerp(shelf[j], t)
            cut = side[i].lerp(side[j], t)
            if k:
                rim += outward * ((hash_cell(i, k, 86) - 0.41) * 0.089)
                rim.z += (hash_cell(i, k, 68) - 0.35) * 0.069
                patch = hash_cell(i, k, 419)
                if patch > 0.44:
                    cut = cut.lerp(underside[j], 0.023 + 0.19 * patch) + outward * 0.013
            bench = ROOT_CENTER.lerp(rim, 0.54)
            bench.z += (hash_cell(i, k, 155) - 0.54) * 0.101
            outer.append(rim)
            inner.append(bench)
            toes.append(cut)
    count = len(outer)
    side_faces, top_faces = [], []
    for i in range(count):
        j = (i + 1) % count
        side_faces.extend(((i, j, i + count), (j, j + count, i + count)))
        top_faces.extend(((i, j, i + count), (j, j + count, i + count), (i + count, j + count, 2 * count)))
    replace_mesh(lip, toes + outer, side_faces, lip.data.materials[0])
    replace_mesh(top, outer + inner + [ROOT_CENTER], top_faces, top.data.materials[0])


def spread_roots(point):
    offset = point - ROOT_CENTER
    flare = max(0.0, 1.0 - max(0.0, offset.z) / 0.23)
    angle = math.atan2(offset.y, offset.x)
    spread = 1 + flare * (0.33 + 0.13 * math.sin(angle * 3 + 0.4))
    return (ROOT_CENTER.x + offset.x * spread, ROOT_CENTER.y + offset.y * spread, point.z)


def root_bark(point):
    offset = point - ROOT_CENTER
    height = max(0, offset.z)
    angle = math.atan2(offset.y, offset.x)
    stripe = grain(angle * 13 + height * 17, height * 14, 0)
    facets = grain(angle * 9, height * 19, offset.length * 37)
    speckle = grain(point.x * 78, point.y * 73, height * 81)
    shine = 0.122 * stripe + 0.107 * facets + 0.058 * speckle
    shine += 0.051 * max(0, math.cos(angle + 1.9))
    return (0.270 + shine, 0.185 + 0.91 * shine, 0.113 + 0.67 * shine, 1)


def living_turf(point, edge=False):
    r, g, b, alpha = shelf_grass(point, edge=edge)
    offset = point - ROOT_CENTER
    radius = math.hypot(offset.x, offset.y)
    grain_cell = grain(point.x * 13, point.y * 14, point.z * 8 if edge else 0)
    shade = max(0.0, 1 - radius / 0.45) * 0.097
    shade += max(0, -grain_cell - 0.12) * 0.097
    sunny = max(0, grain_cell - 0.06) * 0.10
    return (r - shade + sunny, g - shade + sunny * 0.83, b - shade * 0.28, alpha)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    top, lip, earth, trunk = (parts[name] for name in ("grass_top", "grass_side", "earth", "trunk"))
    build_turf(top, lip, earth)
    move_vertices(trunk, spread_roots)
    bake(trunk, trunk.data.materials[0], tile=16, image_name="Island weathered bark", sample=root_bark)
    bake(top, top.data.materials[0], tile=18, image_name="Island turf on uneven ground", sample=living_turf)
    bake(lip, lip.data.materials[0], tile=14, image_name="Island grass fringe",
         sample=lambda point: living_turf(point, edge=True))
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
                variant_of=meta["path"], triangles=sum(len(obj.data.polygons) for obj in parts.values()),
                describe="Floating island with broken grass fringe, weathered roots, and a long slate taper")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
