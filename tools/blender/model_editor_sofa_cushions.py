"""Separate the sofa cushions and arm pads and repaint the upholstery."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import connect_rings
from model_editor_crate_top import box
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake, hash_cell
from model_editor_splash_demo import select

PROPS = Path(__file__).resolve().parents[2] / "assets/props"
SOURCE = PROPS / "fu_sofa_refined/fu_sofa_refined.glb"
NAME = "fu_sofa_cushions"


def padded(points, faces, bounds, softness, lean=0.0):
    x0, x1, y0, y1, z0, z1 = bounds
    start = len(points)
    cut = softness * 0.8
    for z, inset in ((z0, cut), (z0 + softness, 0), (z1 - softness, 0), (z1, cut)):
        left, right, front, back = x0 + inset, x1 - inset, y0 + inset, y1 - inset
        drift = lean * (z - z0) / (z1 - z0)
        corners = ((left + cut, front), (right - cut, front), (right, front + cut),
                   (right, back - cut), (right - cut, back), (left + cut, back),
                   (left, back - cut), (left, front + cut))
        points.extend((x, y + drift, z) for x, y in corners)
    for i in range(3):
        connect_rings(faces, start + i * 8, 8)
    faces.extend((start, start + i + 1, start + i) for i in range(1, 7))
    end = start + 24
    faces.extend((end, end + i, end + i + 1) for i in range(1, 7))


def cushions(obj, material, tailored=False):
    points, faces = [], []
    if not tailored:
        box(points, faces, -0.900, 0.900, -0.401, 0.440, 0.077, 0.353)
    box(points, faces, -0.863, 0.863, 0.311, 0.441, 0.331, 0.745 if tailored else 0.793)
    for left, right in ((-0.926, -0.719), (0.719, 0.926)):
        box(points, faces, left, right, -0.421, 0.430, 0.077, 0.557)
        padded(points, faces, (left - 0.018, right + 0.018, -0.452, 0.412, 0.514, 0.644), 0.019)
    for left, right in ((-0.709, -0.015), (0.015, 0.709)):
        padded(points, faces, (left, right, -0.443, 0.254, 0.325, 0.505 if tailored else 0.478),
               0.029 if tailored else 0.022)
        padded(points, faces, (left + 0.005, right - 0.005, 0.161, 0.351, 0.465, 0.888 if tailored else 0.858),
               0.024, lean=0.046 if tailored else 0.067)
    replace_mesh(obj, points, faces, material)


def fabric(point):
    x, y, z = point
    grain = hash_cell(math.floor(x * 27), math.floor(y * 25), math.floor(z * 29)) - 0.5
    fleck = hash_cell(math.floor(x * 83), math.floor(y * 79), math.floor(z * 81)) - 0.5
    fade = math.sin(17 * x + 11 * y + 23 * z) * 0.011
    shade = grain * 0.073 + fleck * 0.032 + fade
    if z < 0.336:
        shade -= 0.052 + max(0.0, 0.20 - z) * 0.22
    elif y < -0.41 and z < 0.467:
        shade -= 0.042
    if 0.610 < z < 0.647 and abs(x) > 0.695:
        shade += 0.019
    return (0.271 + shade, 0.334 + shade, 0.219 + shade * 0.82, 1.0)


def fabric_detail(point):
    x, y, z = point
    weave = hash_cell(math.floor(x * 22), math.floor(y * 22), math.floor(z * 23)) - 0.5
    fleck = hash_cell(math.floor(x * 52), math.floor(y * 54), math.floor(z * 60)) - 0.5
    shade = weave * 0.054 + fleck * 0.023
    if abs(x) < 0.711 and (y < -0.41 or (y < 0.22 and z > 0.51)):
        seam = min(abs(abs(x) - 0.01), abs(abs(x) - 0.710))
        shade -= 0.035 * max(0.0, 1.0 - seam / 0.060)
        if y < -0.41:
            shade -= 0.020 + max(0.0, 0.461 - z) * 0.32
            if abs(z - 0.426) < 0.006:
                shade += 0.036
        else:
            shade -= max(0.0, 0.60 - z) * 0.34
    if abs(x) > 0.71:
        shade += 0.018 if z > 0.597 else -0.024
    return (0.265 + shade, 0.326 + shade, 0.220 + shade * 0.82, 1.0)


def paint_base(point):
    x, y, z = point
    grain = hash_cell(math.floor(x * 23), math.floor(y * 23), math.floor(z * 27)) - 0.5
    shade = grain * 0.042 - max(0.0, 0.19 - z) * 0.23
    return (0.166 + shade, 0.217 + shade, 0.137 + shade * 0.83, 1.0)


def inset_base(parent, material):
    points, faces = [], []
    padded(points, faces, (-0.899, 0.899, -0.377, 0.439, 0.077, 0.349), 0.01)
    obj = bpy.data.objects.new("base", bpy.data.meshes.new("Sofa base setup"))
    bpy.context.scene.collection.objects.link(obj)
    obj.parent = parent
    bpy.context.view_layer.update()
    replace_mesh(obj, points, faces, material)
    bake(obj, material, sample=paint_base, tile=24, image_name="Sofa shadowed base")
    return obj


if __name__ == "__main__":
    started = perf_counter()
    tailored = sys.argv[-2:] == ["--", "tailored-fabric"]
    name = "fu_sofa_tailored" if tailored else NAME
    source = PROPS / NAME / (NAME + ".blend") if tailored else SOURCE
    if tailored:
        bpy.ops.wm.open_mainfile(filepath=str(source))
    else:
        bpy.ops.wm.read_factory_settings(use_empty=True)
        bpy.ops.import_scene.gltf(filepath=str(source))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    upholstery = parts["fabric"]
    material = upholstery.data.materials[0]
    cushions(upholstery, material, tailored=tailored)
    sampler = fabric_detail if tailored else fabric
    image_name = "Sofa tailored sage fabric" if tailored else "Sofa sage upholstery"
    bake(upholstery, material, sample=sampler, tile=24 if tailored else 20, image_name=image_name)
    if tailored:
        parts["base"] = inset_base(upholstery.parent, material)
    out = PROPS / name
    out.mkdir(exist_ok=True)
    select(parts.values(), upholstery)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{name}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{name}.blend"))
    meta = json.loads(source.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    description = ("Fuller cushions over a darker inset base with quieter sage fabric" if tailored
                   else "Separate padded cushions and armrests in sage upholstery")
    meta.update(name=name, path=f"res://assets/props/{name}/{name}.glb", size=size, score=0, triangles=triangles,
                variant_of=meta["path"], describe=description)
    meta["parts"]["fabric"] = "#bcbcbc"
    if tailored:
        meta["parts"]["base"] = "#bcbcbc"
    (out / f"{name}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
