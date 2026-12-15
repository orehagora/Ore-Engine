"""Refine the bumper post silhouette and add a worn, studded mounting plate."""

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
from model_editor_cliff_grass_lip import grain
from model_editor_horse_saddle import replace_mesh
from model_editor_sheep_wool import bake
from model_editor_signpost_iron_pegs import capped_rings
from model_editor_splash_demo import select

SOURCE = LEVEL / "hz_bumper/hz_bumper.glb"
NAME = "hz_bumper_mounting_studs"


def circular_profile(profile, sides, center=(0, 0), phase=0):
    x, y = center
    angles = [phase - math.tau * i / sides for i in range(sides)]
    return [[(x + radius * math.cos(a), y + radius * math.sin(a), z) for a in angles]
            for z, radius in profile]


def append_mesh(points, faces, rings, cap=None):
    offset, sides = len(points), len(rings[0])
    if cap == "both":
        new_points, new_faces = capped_rings(rings)
        points.extend(new_points)
        faces.extend(tuple(i + offset for i in face) for face in new_faces)
        return
    points.extend(point for layer in rings for point in layer)
    for layer in range(len(rings) - 1):
        for k in range(sides):
            a = offset + layer * sides + k
            b = offset + layer * sides + (k + 1) % sides
            faces.extend(((b, a, a + sides), (b, a + sides, b + sides)))
    if cap:
        top = cap == "top"
        index = len(points)
        points.append((0, 0, rings[-1 if top else 0][0][2]))
        start = index - sides if top else offset
        for k in range(sides):
            a, b = start + k, start + (k + 1) % sides
            faces.append((index, b, a) if top else (index, a, b))


def geometry(parts):
    points, faces = [], []
    append_mesh(points, faces, circular_profile(((0, 0.410), (0.019, 0.434), (0.080, 0.434),
                                                 (0.111, 0.405), (0.111, 0.378)), 16), "bottom")
    append_mesh(points, faces, circular_profile(((0.817, 0.266), (0.819, 0.312), (0.850, 0.350),
                                                 (0.962, 0.350), (0.991, 0.332), (0.991, 0.300)), 16))
    rim = parts["rim"]
    replace_mesh(rim, points, faces, rim.data.materials[0])
    points, faces = [], []
    append_mesh(points, faces, circular_profile(((0.111, 0.378), (0.113, 0.277), (0.142, 0.256),
                                                 (0.227, 0.252), (0.751, 0.251), (0.817, 0.266)), 16))
    append_mesh(points, faces, circular_profile(((0.991, 0.300), (0.978, 0.294), (0.978, 0.270)), 16), "top")
    for i in range(8):
        a = math.tau * (i + 0.5) / 8
        center = (0.335 * math.cos(a), 0.335 * math.sin(a))
        append_mesh(points, faces, circular_profile(((0.112, 0.032), (0.131, 0.032), (0.143, 0.025)),
                                                     6, center, a), "both")
    body = parts["body"]
    replace_mesh(body, points, faces, body.data.materials[0])


def finish(point, normal, red):
    x, y, z = point
    r = math.hypot(x, y)
    speck = grain(64 * x, 59 * y, 65 * z)
    patch = grain(24 * x, 25 * y, 31 * z)
    face = 0.046 * (normal.y - normal.x) + 0.100 * max(0, normal.z)
    if red:
        edge = 0.064 * max(0, min(1, (z - 0.940) / 0.045))
        edge += 0.041 * max(0, min(1, (z - 0.074) / 0.030)) if z < 0.14 else 0
        tone = 0.053 * speck + 0.14 * patch + face + edge
        return 0.392 + tone, 0.030 + tone * 0.62, 0.023 + tone * 0.47, 1
    if r > 0.291 and 0.114 < z < 0.146:
        tone = 0.061 * speck + 0.066 * patch + face * 1.40
        return 0.365 + tone, 0.306 + tone, 0.240 + tone, 1
    shade = 0.086 * speck + 0.109 * patch + face
    if z > 0.95:
        shoulder = 0.06 * max(0, 1 - abs(r - 0.263) / 0.047)
        shade += 0.10 + shoulder
    elif z < 0.171:
        shade -= 0.065
    else:
        brushing = grain(47 * x + 23 * y, 44 * y - 13 * x, 8 * z)
        lift = max(0, 1 - abs(z - 0.46) / 0.32)
        shade += 0.090 * brushing + 0.058 * lift
    return 0.242 + shade, 0.221 + shade * 0.96, 0.194 + shade * 0.90, 1


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    geometry(parts)
    for name, obj in parts.items():
        bake(obj, obj.data.materials[0], tile=16, image_name=f"Bumper {name}",
             face_sample=lambda point, normal: finish(point, normal, name == "rim"))
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["body"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size,
                solid=[size[0], 1.0, size[2]], score=0, variant_of=meta["path"],
                reference="res://library/refs/hazards_ref.png", parts={name: "#bcbcbc" for name in parts},
                describe="Brushed bumper post with beveled red collars and eight mounting studs",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
