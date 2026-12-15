"""Slim the corner hardware and subdue the lock on the 79-point chest."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bmesh
import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_chest_ironwork import LEVEL, plate_color
from model_editor_sheep_wool import bake
from model_editor_splash_demo import components, select

SOURCE = LEVEL / "c_chest_planks/c_chest_planks.blend"


def trim_corners(obj):
    welded = bmesh.new()
    welded.from_mesh(obj.data)
    bmesh.ops.remove_doubles(welded, verts=list(welded.verts), dist=1e-6)
    world, local = obj.matrix_world, obj.matrix_world.inverted()
    corners = set()
    for part in components(welded):
        bounds = [world @ vertex.co for vertex in part]
        if len(part) == 8 and all(abs(point.x) > 0.40 and point.y < -0.28 for point in bounds):
            corners.update(tuple(vertex.co) for vertex in part)
    welded.free()
    assert len(corners) == 16
    for vertex in obj.data.vertices:
        if tuple(vertex.co) in corners:
            x, y, z = world @ vertex.co
            vertex.co = local @ Vector((x, y, 0.422 + (z - 0.422) * 0.64))
    obj.data.update()


def dark_iron(point):
    red, green, blue, alpha = plate_color(point)
    return (red * 0.83, green * 0.83, blue * 0.84, alpha)


if __name__ == "__main__":
    started = perf_counter()
    lock_only = sys.argv[-2:] == ["--", "lock-only"]
    name = "c_chest_lock_tone" if lock_only else "c_chest_trim"
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    if not lock_only:
        trim_corners(parts["bands"])
    lock = parts["lock"]
    bake(lock, lock.data.materials[0], sample=dark_iron, image_name="Chest dark lock")
    out = LEVEL / name
    out.mkdir(exist_ok=True)
    select(parts.values(), lock)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{name}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{name}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    description = ("Defined wood joints and darker lock iron" if lock_only
                   else "Defined wood joints, lower corner caps and darker lock iron")
    meta.update(name=name, path=f"res://assets/level/{name}/{name}.glb", score=0, variant_of=meta["path"],
                describe=description)
    (out / f"{name}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
