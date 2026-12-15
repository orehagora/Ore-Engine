"""Refine the round hazard's exterior as a stylized game prop."""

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

SOURCE = LEVEL / "hz_mine/hz_mine.glb"
OPTIONS = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
CUT_SHOULDER = "--cut-shoulder" in OPTIONS
NAME = "hz_mine_cut_shoulder" if CUT_SHOULDER else "hz_mine_inset_band"
FACETS = 8


def ring(radius, z):
    angles = (math.pi / 8 - math.tau * i / FACETS for i in range(FACETS))
    return [(radius * math.cos(a), radius * math.sin(a), z) for a in angles]


def connect(points, faces, profile, cap=False):
    rings = [ring(radius, z) for z, radius in profile]
    offset = len(points)
    if cap:
        vertices, triangles = capped_rings(rings)
    else:
        vertices = [point for layer in rings for point in layer]
        triangles = []
        for layer in range(len(rings) - 1):
            for i in range(FACETS):
                a = layer * FACETS + i
                b = layer * FACETS + (i + 1) % FACETS
                triangles.extend(((b, a, a + FACETS), (b, a + FACETS, b + FACETS)))
    points.extend(vertices)
    faces.extend(tuple(i + offset for i in triangle) for triangle in triangles)


def exterior(parts):
    band_low, band_high = (0.105, 0.536), (0.198, 0.521)
    profiles = {
        "foot": ((0, 0.531), (0.021, 0.554), (0.082, 0.554), band_low),
        "red": (band_low, (0.126, 0.539), (0.175, 0.526), band_high),
        "body": (band_high, (0.214, 0.542), (0.329, 0.510), (0.409, 0.458),
                 (0.446, 0.385), (0.472, 0.233)),
    }
    cap = ((0.468, 0.171), (0.491, 0.191), (0.551, 0.185), (0.573, 0.164))
    fin = ((0.414, 0.064, 0.108, 0.240), (0.661, 0.070, 0.069, 0.196),
           (0.718, 0.064, 0.078, 0.170))
    if CUT_SHOULDER:
        profiles["body"] = (band_high, (0.214, 0.542), (0.348, 0.488),
                            (0.372, 0.479), (0.411, 0.424), (0.441, 0.185))
        cap = ((0.439, 0.169), (0.464, 0.178), (0.520, 0.170), (0.544, 0.149))
        fin = ((0.418, 0.058, 0.106, 0.232), (0.746, 0.068, 0.083, 0.231),
               (0.786, 0.063, 0.106, 0.218))
    for name, profile in profiles.items():
        points, faces = [], []
        connect(points, faces, profile)
        if name != "red":
            top = name == "body"
            z, _ = profile[-1 if top else 0]
            center = len(points)
            points.append((0, 0, z))
            start = center - FACETS if top else 0
            for i in range(FACETS):
                a, b = start + i, start + (i + 1) % FACETS
                faces.append((center, b, a) if top else (center, a, b))
        else:
            connect(points, faces, cap, cap=True)
        obj = parts[name]
        replace_mesh(obj, points, faces, obj.data.materials[0])

    points, faces = [], []
    for i in range(4):
        a = math.radians(10 + 90 * i)
        ca, sa = math.cos(a), math.sin(a)
        rings = []
        for distance, width, low, high in fin:
            corners = ((-width, low), (-width, high), (width, high), (width, low))
            rings.append([(ca * distance - sa * across, sa * distance + ca * across, z)
                          for across, z in corners])
        vertices, triangles = capped_rings(rings)
        offset = len(points)
        points.extend(vertices)
        faces.extend(tuple(index + offset for index in face) for face in triangles)
    obj = parts["prongs"]
    replace_mesh(obj, points, faces, obj.data.materials[0])


def finish(point, normal, part):
    x, y, z = point
    radius = math.hypot(x, y)
    fleck = grain(52 * x, 49 * y, 58 * z)
    patch = grain(19 * x, 17 * y, 27 * z)
    jitter = 0.085 * fleck + 0.073 * patch
    light = 0.087 * max(0, normal.z) - 0.035 * max(0, normal.x)
    if CUT_SHOULDER:
        if part == "red":
            if 0.437 < z < 0.466:
                tone = jitter * 0.56 + light * 0.38
                return 0.158 + tone, 0.068 + tone, 0.054 + tone, 1
            on_cap = z > 0.46
            edge = 0.061 * max(0, 1 - abs(radius - 0.139) / 0.036) if on_cap else 0
            tone = jitter * 1.36 + light * 0.48 + edge
            return (0.393 if on_cap else 0.297) + tone, 0.047 + tone * 0.57, 0.027 + tone * 0.49, 1
        if part == "body":
            shoulder = 0.115 * max(0, 1 - abs(z - 0.402) / 0.037)
            seat = 0.057 * max(0, 1 - abs(radius - 0.176) / 0.080)
            shade = jitter * 1.33 + light + shoulder - seat
            return 0.186 + shade, 0.174 + shade, 0.162 + shade * 0.94, 1
        if part == "prongs":
            shade = jitter * 0.72 + light * 1.35
            return 0.187 + shade, 0.132 + shade, 0.116 + shade * 0.88, 1
    if part == "red":
        on_cap = z > 0.46
        edge = 0.048 * max(0, 1 - abs(radius - 0.137) / 0.035) if on_cap else 0
        tone = jitter + light * 0.71 + edge
        base = 0.407 if on_cap else 0.344
        return base + tone, 0.054 + tone * 0.44, 0.033 + tone * 0.27, 1
    if part == "body":
        shoulder = 0.067 * max(0, 1 - abs(z - 0.409) / 0.031)
        shade = jitter + light + shoulder
        return 0.244 + shade, 0.224 + shade, 0.203 + shade * 0.94, 1
    if part == "prongs":
        shade = jitter * 0.67 + light * 1.10
        return 0.205 + shade, 0.148 + shade, 0.130 + shade * 0.86, 1
    shade = jitter * 0.65 + light * 0.46
    return 0.129 + shade, 0.118 + shade, 0.103 + shade * 0.91, 1


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    parts = {obj.name: obj for obj in bpy.context.scene.objects if obj.type == "MESH"}
    exterior(parts)
    for name, obj in parts.items():
        bake(obj, obj.data.materials[0], tile=16, image_name=f"Round hazard {name}",
             face_sample=lambda point, normal: finish(point, normal, name))
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts.values(), parts["body"])
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ v.co for obj in parts.values() for v in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                variant_of=meta["path"], reference="res://library/refs/hazards_ref.png",
                describe="Stylized octagonal hazard prop with a red cap, inset band, and beveled fins",
                triangles=sum(len(obj.data.polygons) for obj in parts.values()))
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
