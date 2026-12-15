"""Fit a compact, chipped granite variant of the small rock."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bmesh
import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_rock_small_refined/na_rock_small_refined.glb"
NAME = "na_rock_small_chipped"
FACET_CORNERS = (
    (-0.23, -0.12, 0.00), (0.10, -0.20, 0.01), (0.25, -0.12, 0.02),
    (0.22, 0.16, 0.01), (-0.16, 0.20, 0.02), (-0.29, 0.03, 0.04),
    (-0.37, -0.05, 0.14), (-0.21, -0.25, 0.13), (0.06, -0.27, 0.14),
    (0.28, -0.17, 0.16), (0.37, 0.03, 0.18), (0.22, 0.23, 0.18),
    (-0.08, 0.27, 0.16), (-0.30, 0.16, 0.17),
    (-0.26, -0.11, 0.24), (-0.06, -0.20, 0.31), (0.13, -0.16, 0.31),
    (0.26, -0.03, 0.28), (0.13, 0.11, 0.39), (-0.01, 0.14, 0.37),
    (-0.16, 0.20, 0.27), (0.16, 0.20, 0.29),
)


def granite(point):
    x, y, z = point
    pieces = hash_cell(math.floor(57 * x + 19 * z), math.floor(49 * y - 6 * z), math.floor(47 * z))
    speckle = hash_cell(math.floor(116 * x), math.floor(113 * y), math.floor(108 * z))
    patches = hash_cell(math.floor(17 * x - 6 * z), math.floor(19 * y + 8 * x), math.floor(21 * z))
    quartz = max(0.0, pieces - 0.69) * 0.27
    shade = (pieces - 0.5) * 0.19 + (speckle - 0.5) * 0.082 + (patches - 0.5) * 0.078 + quartz
    shade += (z / 0.39 - 0.5) * 0.107
    warmth = (patches - 0.5) * 0.044
    return (0.275 + shade + warmth, 0.264 + shade, 0.246 + shade - warmth * 0.54, 1.0)


def chip_facets(obj, material, points=FACET_CORNERS):
    mesh = bmesh.new()
    corners = [mesh.verts.new(point) for point in points]
    bmesh.ops.convex_hull(mesh, input=corners, use_existing_faces=False)
    bmesh.ops.recalc_face_normals(mesh, faces=list(mesh.faces))
    bmesh.ops.triangulate(mesh, faces=list(mesh.faces))
    mesh.verts.index_update()
    points = [tuple(vertex.co) for vertex in mesh.verts]
    faces = [tuple(vertex.index for vertex in face.verts) for face in mesh.faces]
    mesh.free()
    replace_mesh(obj, points, faces, material)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    stone = bpy.data.objects["stone"]
    material = stone.data.materials[0]
    chip_facets(stone, material)
    bake(stone, material, sample=granite, tile=22, image_name="Fine gray granite and quartz")
    stone.data.materials[0].name = "Fine gray granite and quartz"
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select([stone], stone)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [stone.matrix_world @ vertex.co for vertex in stone.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0, size=size,
                triangles=len(stone.data.polygons), variant_of=meta["path"],
                describe="Compact gray granite rock with chipped shoulders and quartz flecks")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
