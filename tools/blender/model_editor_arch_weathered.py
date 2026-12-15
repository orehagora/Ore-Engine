"""Separate the arch's weathered timbers, joint shadows, and dark feet."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy
import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_uvs
from model_editor_arch_braced import LANES, MEMBERS, OUTLINE
from model_editor_catalogue import image_array, image_from_pixels, texture_nodes
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import grain
from model_editor_sheep_wool import bake
from model_editor_splash_demo import select

SOURCE = LEVEL / "sg_arch_braced/sg_arch_braced.blend"
NAME = "sg_arch_weathered"


def weather_timber(wood):
    count = len(OUTLINE) * 4 + 2
    beam = wood.data.vertices[2 * count:3 * count]
    matrix, inverse = wood.matrix_world, wood.matrix_world.inverted()
    top = max((matrix @ v.co).z for v in beam)
    for vertex in beam:
        point = matrix @ vertex.co
        point.z = top + (point.z - top) * 1.22
        vertex.co = inverse @ point
    wood.data.update()

    uv = wood.data.uv_layers.active
    source_node = texture_nodes(wood)[0]
    old = image_array(source_node.image)
    size = old.shape[0]
    assert old.shape == (96, 96, 4) and len(wood.data.vertices) == count * len(MEMBERS)
    atlas = np.zeros((2 * size, 3 * size, 4), dtype=np.float32)
    for member in range(len(MEMBERS)):
        colored = old.copy()
        for region, (start, height) in enumerate(LANES):
            for row in range(height):
                for col in range(size):
                    u, v = col / (size - 1), row / (height - 1)
                    patina = grain(u * (28 if member < 2 else 18), v * 9 + u * 1.8, 23 + member)
                    if member < 2:
                        joint = min(1.0, max(0.0, (u - 0.75) / 0.25))
                        light = 0.118 * patina - 0.070 * joint + (0.016 if member == 0 else -0.013)
                    elif member == 2:
                        light = 0.113 * patina + (0.081 if region == 2 else -0.033 if region == 1 else 0.014)
                    else:
                        light = 0.096 * patina - 0.062 + 0.034 * v
                    colored[start + row, col, :3] += np.array((light, 0.84 * light, 0.61 * light))
        x, y = member % 3 * size, member // 3 * size
        atlas[y:y + size, x:x + size] = colored
    np.clip(atlas, 0, 1, out=atlas)
    coordinates = {}
    for face in wood.data.polygons:
        member = face.vertices[0] // count
        tile_x, tile_y = member % 3, member // 3
        for loop in face.loop_indices:
            u, v = uv.uv[loop].vector
            coordinates[loop] = ((tile_x + u) / 3, (tile_y + v) / 2)
    set_uvs(uv, coordinates)
    material = wood.data.materials[0].copy()
    wood.data.materials[0] = material
    material.node_tree.nodes[source_node.name].image = image_from_pixels("Gateway varied weathered timber", atlas)


def dark_feet(point, normal):
    x, y, z = point
    block = grain(x * 27, y * 25, z * 29)
    dust = grain(x * 72 + z * 8, y * 70, z * 69)
    upward = max(0.0, normal.z)
    shade = 0.091 * block + 0.052 * dust + 0.116 * upward + z * 0.050
    return 0.160 + shade, 0.134 + shade * 0.94, 0.115 + shade * 0.86, 1


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    weather_timber(parts["wood"])
    feet = parts["feet"]
    bake(feet, feet.data.materials[0], tile=14, image_name="Worn dark gateway foot blocks", face_sample=dark_feet)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["wood"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0,
                variant_of=meta["path"], describe="Wooden gateway with a deeper lintel, varied grain, and dark foot blocks")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
