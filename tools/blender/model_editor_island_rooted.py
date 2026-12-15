"""Set the approved round tree into a chipped floating turf island."""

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
from model_editor_cliff_grass_lip import COS, grain, strip, world
from model_editor_cliff_turf_fringe import turf_color
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_island/na_island.glb"
TREE = LEVEL / "na_tree_round_forks/na_tree_round_forks.glb"
NAME = "na_island_rooted"
CENTER = (0.025, -0.030, 1.850)
# Screen-facing shape, turf height, grass depth, and the soil/stone junction.
RIM = (
    (-1.14, -0.15, 1.81, 0.105, 1.40),
    (-1.09, 0.24, 1.79, 0.084, 1.19),
    (-0.88, 0.56, 1.80, 0.137, 1.26),
    (-0.62, 0.75, 1.78, 0.102, 1.05),
    (-0.32, 0.86, 1.80, 0.158, 1.30),
    (0.07, 0.87, 1.79, 0.097, 1.00),
    (0.38, 0.73, 1.81, 0.149, 1.16),
    (0.64, 0.69, 1.77, 0.081, 1.09),
    (0.98, 0.39, 1.79, 0.131, 1.38),
    (1.13, 0.05, 1.83, 0.086, 1.18),
    (0.87, -0.50, 1.87, 0.112, 1.39),
    (0.28, -0.81, 1.88, 0.088, 1.22),
    (-0.35, -0.78, 1.90, 0.107, 1.36),
    (-0.90, -0.55, 1.87, 0.086, 1.26),
)


def build_ground(parts):
    turf, lip, clay, shoulder, lower = [], [], [], [], []
    for i, (x, y, z, grass_depth, soil_depth) in enumerate(RIM):
        wobble = 0.057 * math.sin(i * 2.4)
        turf.append((x, y, z))
        lip.append((x * (1.005 + wobble * 0.23), y * 1.006, z - grass_depth))
        clay.append((x * (0.68 + wobble) + 0.045, y * (0.68 - wobble), soil_depth))
        shoulder.append((x * (0.51 + wobble) + 0.06, y * (0.49 - wobble), 0.76 + 0.14 * math.cos(i * 1.7)))
        lower.append((x * (0.23 - wobble) + 0.015, y * (0.25 + wobble), 0.34 + 0.13 * math.sin(i * 1.4)))
    for name, rings in (("grass_side", (lip, turf)), ("earth", (clay, lip)),
                        ("rock", (lower, shoulder, clay))):
        points, faces = strip(rings)
        if name == "rock":
            points.append(world((0.03, -0.075, 0.0)))
            faces.extend((len(points) - 1, (i + 1) % len(turf), i) for i in range(len(turf)))
        replace_mesh(parts[name], points, faces, parts[name].data.materials[0])
    points, faces = strip((turf,))
    points.append(world(CENTER))
    faces.extend((i, (i + 1) % len(turf), len(turf)) for i in range(len(turf)))
    top = parts["grass_top"]
    replace_mesh(top, points, faces, top.data.materials[0])


def mineral(point, normal, earth=False):
    x, y, z = point
    across = COS * x + 0.5 * y
    seam = grain((across + z * 0.19) * 15, y * 11, z * 8)
    chips = grain(x * 24 - 7 * z, y * 22, z * 22)
    speckle = grain(48 * x, 45 * y, 42 * z)
    direction = COS * normal.x + 0.5 * normal.y
    shade = (0.113 * seam + 0.108 * chips + 0.056 * speckle - 0.052 * direction
             + 0.015 * normal.z)
    warm = max(0.0, seam + 0.04) * 0.087 + max(0.0, z - 0.80) * 0.051
    if earth:
        return (0.251 + shade + warm, 0.177 + shade + warm * 0.74,
                0.109 + shade * 0.78 + warm * 0.43, 1)
    return (0.179 + shade + warm * 0.32, 0.182 + shade + warm * 0.24,
            0.197 + shade * 0.89 + warm * 0.09, 1)


def plant_tree(parts):
    for name in ("trunk", "crown"):
        bpy.data.objects.remove(parts.pop(name), do_unlink=True)
    existing = set(bpy.data.objects)
    bpy.ops.import_scene.gltf(filepath=str(TREE))
    bpy.context.view_layer.update()
    root = Vector(world(CENTER))
    root.z -= 0.021
    for obj in set(bpy.data.objects) - existing:
        if obj.type != "MESH":
            continue
        obj.name = {"leaf": "crown", "leaf_clusters": "crown_clusters"}.get(obj.name, obj.name)
        matrix, inverse = obj.matrix_world, obj.matrix_world.inverted()
        for vertex in obj.data.vertices:
            p = matrix @ vertex.co
            vertex.co = inverse @ (root + Vector((p.x * 0.355, p.y * 0.355, p.z * 0.379)))
        obj.data.update()
        parts[obj.name] = obj
    assert set(parts) == {"grass_top", "grass_side", "earth", "rock", "trunk", "crown", "crown_clusters"}


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    build_ground(parts)
    for name in ("rock", "earth"):
        obj = parts[name]
        bake(obj, obj.data.materials[0], tile=24, image_name=f"Island {name}",
             face_sample=lambda point, normal: mineral(point, normal, earth=name == "earth"))
    for name in ("grass_top", "grass_side"):
        obj = parts[name]
        bake(obj, obj.data.materials[0], tile=20, image_name=f"Island {name}",
             sample=lambda point: turf_color(point, edge=name == "grass_side"))
    plant_tree(parts)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["rock"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], tree_source=f"res://assets/level/{TREE.parent.name}/{TREE.name}",
                reference="res://library/refs/terrain_ref.png",
                describe="Chipped floating island with an irregular soil shelf and a rooted round tree",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    meta["parts"]["crown_clusters"] = "#bcbcbc"
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
