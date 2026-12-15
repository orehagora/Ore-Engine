"""Create two editable sheep variants from the first Model Editor pass."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bmesh
import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_positions
from model_editor_splash_demo import components, select

ENEMIES = Path(__file__).resolve().parents[2] / "assets/enemies"
SOURCE = ENEMIES / "sheep_refined/sheep_refined.glb"


def edit_part(obj, name, fuller):
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    if name == "body":
        bmesh.ops.subdivide_edges(mesh, edges=list(mesh.edges), cuts=1, use_grid_fill=True)
    ears = set()
    if name == "head":
        mesh.verts.index_update()
        # glTF duplicates vertices at UV seams. Classify ear pieces by their
        # welded connectivity while keeping all of the original UV loops.
        welded = mesh.copy()
        bmesh.ops.remove_doubles(welded, verts=list(welded.verts), dist=0.00001)
        ears = {tuple(v.co) for group in components(welded) if len(group) < 10 for v in group}
        welded.free()
    world = obj.matrix_world.copy()
    local = world.inverted()
    mesh.verts.index_update()
    positions = {}
    for vertex in mesh.verts:
        x, y, z = world @ vertex.co
        if name == "head" and tuple(vertex.co) in ears:
            x *= 1.10 if fuller else 1.07
            z += 0.020
        elif name == "head":
            muzzle = min(1.0, max(0.0, (-y - 0.46) / 0.26))
            y += muzzle * (0.085 if fuller else 0.095)
            z += muzzle * 0.044
            x *= 1.0 + muzzle * 0.13
        elif name == "fleece_cap":
            top = max(0.0, z - 0.85)
            x *= 1.12 - top * 3.2 if fuller else 1.07
            z += top * (0.25 if fuller else 0.08)
        elif name == "body":
            shoulder = max(0.0, 1.0 - abs(y + 0.24) * 1.9)
            underside = max(0.0, (0.64 - z) / 0.34)
            x *= 0.94 + 0.07 * shoulder
            z -= underside * 0.042 * shoulder
        if fuller:
            z += 0.10 if not name.startswith("leg_") else min(0.10, z * 0.28)
        positions[vertex.index] = local @ Vector((x, y, z))
    mesh.verts.ensure_lookup_table()
    set_positions(mesh.verts, positions)
    mesh.to_mesh(obj.data)
    mesh.free()
    obj.data.update()


def build(name, fuller):
    start = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    originals = list(bpy.context.scene.objects)
    copies = {}
    for original in originals:
        part = original.name
        original.name = "Source - " + part
        edited = original.copy()
        edited.name = part
        if original.type == "MESH":
            edited.data = original.data.copy()
        bpy.context.scene.collection.objects.link(edited)
        copies[original] = edited
    for original, edited in copies.items():
        edited.parent = copies.get(original.parent)
        original.hide_set(True)
        original.hide_render = True
    bpy.context.view_layer.update()
    parts = {obj.name: obj for obj in copies.values() if obj.type == "MESH"}
    names = ["head", "fleece_cap"]
    if fuller:
        names = list(parts)
    for part in names:
        edit_part(parts[part], part, fuller)

    out = ENEMIES / name
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["head"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{name}.glb")) == {"FINISHED"}
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{name}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ Vector(corner) for obj in parts.values() for corner in obj.bound_box]
    triangles = sum(len(face.vertices) - 2 for obj in parts.values() for face in obj.data.polygons)
    meta.update(name=name, path=f"res://assets/enemies/{name}/{name}.glb", triangles=triangles,
                size=[round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)],
                variant_of=meta["path"],
                describe="Taller stance and a fuller chest" if fuller else "Shorter muzzle and broader crest")
    meta["parts"].update(body="#a58d76" if fuller else "#ad967e",
                         fleece_cap="#a58d76" if fuller else "#ad967e")
    (out / f"{name}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    return perf_counter() - start


if __name__ == "__main__":
    register()
    times = {"sheep_fit": build("sheep_fit", False), "sheep_fleece": build("sheep_fleece", True)}
    print("Automated variant build seconds", json.dumps(times))
