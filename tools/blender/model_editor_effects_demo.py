"""Create five reference-matched effects from the original Ore GLBs.

Run from the repository root:
    blender -b --factory-startup --python tools/blender/model_editor_effects_demo.py -- puff
The reported build time covers the editor operations and asset saves. There is no preview rendering in this script.
"""

import argparse
import json
import math
import struct
import sys
import time
import zlib
from pathlib import Path

import bmesh
import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_positions, set_uvs
from model_editor_splash_demo import components, select


ROOT = Path(__file__).resolve().parents[2]
EFFECTS = ROOT / "assets/effects"
REFERENCE = "res://library/refs/effects_ref.png"
MODELS = {}


def edit_mesh(obj):
    bm = bmesh.new()
    bm.from_mesh(obj.data)
    bmesh.ops.remove_doubles(bm, verts=list(bm.verts), dist=.00001)
    bm.verts.index_update()
    bm.verts.ensure_lookup_table()
    return bm


def commit(obj, bm, uv_for_face, band, bands):
    bmesh.ops.recalc_face_normals(bm, faces=list(bm.faces))
    bm.normal_update()
    bm.to_mesh(obj.data)
    bm.free()
    mesh = obj.data
    mesh.update()
    layer = mesh.uv_layers.active or mesh.uv_layers.new(name="Effect atlas")
    coordinates = {}
    for face in mesh.polygons:
        uvs = uv_for_face(face, [mesh.vertices[mesh.loops[i].vertex_index].co for i in face.loop_indices])
        for i, (u, v) in zip(face.loop_indices, uvs):
            coordinates[i] = u, (band + .045 + .91 * min(1, max(0, v))) / bands
    set_uvs(layer, coordinates)


def box(verts):
    mid = Vector()
    half = Vector()
    for i in range(3):
        low, high = min(v.co[i] for v in verts), max(v.co[i] for v in verts)
        mid[i], half[i] = (low + high) * .5, (high - low) * .5
    return mid, half


def shape_lumps(bm, targets):
    """Round each existing component around a new centre, retaining its faceted topology."""
    groups = targets(components(bm))
    edges = {edge for group, _, _, _, detail in groups if detail for v in group for edge in v.link_edges}
    if edges:
        bmesh.ops.subdivide_edges(bm, edges=list(edges), cuts=1, use_grid_fill=True)
        bm.verts.index_update()
        groups = targets(components(bm))
    positions = {}
    for group, centre, radii, angle, _ in groups:
        mid, half = box(group)
        cs, sn = math.cos(angle), math.sin(angle)
        for vertex in group:
            co = Vector((vertex.co[i] - mid[i]) / max(.001, half[i]) for i in range(3))
            co.normalize()
            x, y, z = (co[i] * radii[i] for i in range(3))
            wobble = 1 + .045 * math.sin(9 * co.x + 5 * co.y - 3 * co.z)
            positions[vertex] = Vector(centre) + wobble * Vector((x * cs - z * sn, y, x * sn + z * cs))
    bm.verts.index_update()
    bm.verts.ensure_lookup_table()
    set_positions(bm.verts, {v.index: co for v, co in positions.items()})


def cloud_uv(face, points):
    light = Vector((-.43, -.54, .72)).normalized()
    shade = .44 + .38 * face.normal.dot(light)
    return [(x * .31 + z * .17, shade + z * .045 - y * .035) for x, y, z in points]


def write_atlas(path, palettes):
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))

    def sample(x, y):
        u = x / size
        position = (1 - y / (size - 1)) * len(palettes)
        band = min(len(palettes) - 1, int(position))
        dark, light, grain = palettes[band]
        v = position - band
        noise = math.sin(math.tau * (7 * u + 1.2 * v)) * math.cos(math.tau * (11 * v - 3 * u))
        value = min(1, max(0, v + grain * noise))
        return bytes(round(a + (b - a) * value) for a, b in zip(dark, light))

    size = 64
    rows = [b"\0" + b"".join(sample(x, y) for x in range(size)) for y in range(size)]
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 2, 0, 0, 0)) +
                     chunk(b"IDAT", zlib.compress(b"".join(rows))) + chunk(b"IEND", b""))


def make_variant(key):
    suffix, description, edit = MODELS[key]
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    start = time.perf_counter()
    source_name = f"fx_{key}"
    source = EFFECTS / source_name / f"{source_name}.glb"
    name = f"{source_name}_{suffix}"
    folder = EFFECTS / name
    folder.mkdir(exist_ok=True)
    assert bpy.ops.ore_model.import_model(filepath=str(source)) == {"FINISHED"}
    assert bpy.ops.ore_model.fork() == {"FINISHED"}
    variant = list(bpy.context.selected_objects)
    meshes = {obj.name.split(".")[0]: obj for obj in variant if obj.type == "MESH"}
    palettes = edit(meshes)
    texture = folder / f"{name}_texture.png"
    write_atlas(texture, palettes)
    leader = next(iter(meshes.values()))
    select([leader], leader)
    assert bpy.ops.ore_model.texture(filepath=str(texture)) == {"FINISHED"}
    for obj in meshes.values():
        if obj != leader:
            slot = obj.material_slots[0]
            slot.link, slot.material = "OBJECT", leader.active_material
        obj.name = f"{obj.name.split('.')[0]}_{suffix}"
        obj.data.calc_loop_triangles()
    select(variant, leader)
    assert bpy.ops.ore_model.export_variant(filepath=str(folder / f"{name}.glb")) == {"FINISHED"}
    points = [obj.matrix_world @ v.co for obj in meshes.values() for v in obj.data.vertices]
    centre = Vector([(max(p[i] for p in points) + min(p[i] for p in points)) * .5 for i in range(3)])
    size = [round(max(p[i] for p in points) - min(p[i] for p in points), 3) for i in (0, 2, 1)]
    triangles = sum(len(obj.data.loop_triangles) for obj in meshes.values())
    metadata = json.loads(source.with_suffix(".json").read_text(encoding="utf-8"))
    metadata.update(name=name, path=f"res://assets/effects/{name}/{name}.glb",
                    describe=description, score=0, size=size, triangles=triangles,
                    parts={obj.name: "#bcbcbc" for obj in meshes.values()},
                    reference=REFERENCE, variant_of=f"res://assets/effects/{source_name}/{source_name}.glb")
    (folder / f"{name}.json").write_text(json.dumps(metadata, indent=2) + "\n", encoding="utf-8")
    bpy.ops.file.pack_all()
    for screen in bpy.data.screens:
        for area in screen.areas:
            if area.type == "VIEW_3D":
                space = area.spaces.active
                space.shading.light = "FLAT"
                space.shading.color_type = "TEXTURE"
                space.region_3d.view_location = centre
                space.region_3d.view_distance = max(size) * 2
                view = (0, 1, -.55 if key == "ring" else -.14)
                space.region_3d.view_rotation = Vector(view).to_track_quat("-Z", "Y")
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(folder / f"{name}.blend"))
    print(f"MODEL_TIME {key} {time.perf_counter() - start:.3f} {triangles}", flush=True)


def puff(meshes):
    obj = meshes["puff"]
    bm = edit_mesh(obj)
    shapes = [
        ((-.66, -.02, .35), (.105, .095, .100), .14, True),
        ((-.59, -.06, -.11), (.30, .28, .28), -.21, True),
        ((-.42, -.31, -.43), (.095, .083, .085), -.12, True),
        ((-.06, .09, .18), (.46, .39, .44), .18, True),
        ((.15, -.38, -.22), (.36, .30, .31), -.30, True),
        ((.62, -.08, -.045), (.19, .16, .18), -.30, True),
    ]

    def predict(groups):
        order = sorted(groups, key=lambda vertices: box(vertices)[0].x)
        return [(g, *shape) for g, shape in zip(order, shapes)]

    shape_lumps(bm, predict)
    commit(obj, bm, cloud_uv, 0, 1)
    return [((47, 43, 41), (179, 170, 156), .16)]


MODELS["puff"] = ("rounded", "Cluster of overlapping warm-grey dust lobes with a rounded faceted silhouette.", puff)

def smoke(meshes):
    obj = meshes["smoke"]
    bm = edit_mesh(obj)
    top = max(components(bm), key=lambda group: box(group)[0].z)
    geometry = (set(top) | {e for v in top for e in v.link_edges}
                | {f for v in top for f in v.link_faces})
    copied = bmesh.ops.duplicate(bm, geom=list(geometry))
    for element in copied["geom"]:
        if isinstance(element, bmesh.types.BMVert):
            element.co.z -= .55
    bm.verts.index_update()
    shapes = [
        ((.07, -.14, .29), (.30, .29, .27), -.22, True),
        ((.02, .01, .63), (.45, .34, .33), .25, True),
        ((.37, -.02, .94), (.36, .29, .33), .40, True),
        ((.13, .08, 1.29), (.32, .23, .24), .32, True),
        ((.37, .11, 1.69), (.112, .102, .095), -.18, True),
    ]

    def targets(groups):
        return [(group, *shape) for group, shape in zip(sorted(groups, key=lambda g: box(g)[0].z), shapes)]

    shape_lumps(bm, targets)
    commit(obj, bm, cloud_uv, 0, 1)
    return [((23, 19, 22), (96, 88, 88), .19)]


MODELS["smoke"] = ("plume", "Five charcoal lobes forming a staggered, tapering smoke plume.", smoke)

def ring(meshes):
    obj = meshes["glow_ring"]
    bm = edit_mesh(obj)
    positions = {}
    for vertex in bm.verts:
        x, y, z = vertex.co
        angle = math.atan2(y, x)
        thickness = min(1, max(0, (math.hypot(x, y) - .71) / .30))
        octagon = math.cos(math.pi / 8) / math.cos((angle % (math.pi / 4)) - math.pi / 8)
        radius = octagon * (.72 + .26 * thickness + .015 * math.sin(5 * angle))
        positions[vertex.index] = (math.cos(angle) * radius, math.sin(angle) * radius,
                                   .028 + z * .52 + .005 * math.cos(3 * angle))
    set_positions(bm.verts, positions)

    def uv(face, points):
        coords = []
        for x, y, z in points:
            angle = math.atan2(y, x)
            octagon = math.cos(math.pi / 8) / math.cos((angle % (math.pi / 4)) - math.pi / 8)
            radial = (math.hypot(x, y) / octagon - .72) / .26
            shade = .30 + .35 * max(0, 1 - abs(radial - .45) * 1.8)
            shade += .16 * math.sin(angle * 9 + radial * 6) + .10 * math.cos(angle * 13 + radial * 3)
            coords.append((angle % math.tau / math.tau, shade))
        seam = max(u for u, _ in coords) - min(u for u, _ in coords) > .5
        return [(u + int(seam and u < .5), v) for u, v in coords]

    commit(obj, bm, uv, 0, 1)
    return [((43, 48, 65), (151, 157, 179), .23)]


MODELS["ring"] = ("slate", "A broad, octagonal shockwave band with mottled slate-blue facets.", ring)

def spark(meshes):
    ray = meshes["glow_spark"]
    bm = edit_mesh(ray)
    groups = sorted(components(bm), key=len, reverse=True)
    main, flecks = groups[0], groups[1:]
    old_angles = [math.radians(9 + 36 * i) for i in range(10)]
    new_angles = list(map(math.radians, (14, 61, 89, 129, 152, 183, 216, 245, 310, 346)))
    old_lengths = (.85, .40, .62, .35, .78, .45, .90, .38, .60, .42)
    lengths = (.76, 1.08, .36, .98, .79, .77, .42, 1.01, .90, .55)
    positions = {}
    for v in main:
        x, y, z = v.co
        a = math.atan2(z, x)
        slot = min(range(10), key=lambda i: abs(math.remainder(a - old_angles[i], math.tau)))
        old, new = old_angles[slot], new_angles[slot]
        forward = (x * math.cos(old) + z * math.sin(old)) * lengths[slot] / old_lengths[slot]
        side = (-x * math.sin(old) + z * math.cos(old)) * .61
        positions[v.index] = (math.cos(new) * forward - math.sin(new) * side, y * .23,
                              math.sin(new) * forward + math.cos(new) * side)
    for group, (angle, radius) in zip(sorted(flecks, key=lambda group: box(group)[0].x),
                                      ((153, .83), (113, .67), (286, .62), (49, .73))):
        centre, _ = box(group)
        delta = math.radians(angle) - math.atan2(centre.z, centre.x)
        new = math.radians(angle)
        for v in group:
            x, y, z = (v.co - centre) * .77
            positions[v.index] = (radius * math.cos(new) + math.cos(delta) * x - math.sin(delta) * z,
                                  y * .28, radius * math.sin(new) + math.sin(delta) * x + math.cos(delta) * z)
    set_positions(bm.verts, positions)
    commit(ray, bm, lambda face, ps: [(x, .96 - .84 * math.hypot(x, z)) for x, _, z in ps], 0, 2)
    core = meshes["glow_core"]
    bm = edit_mesh(core)
    set_positions(bm.verts, {v.index: (v.co.x * .65, v.co.y * .31, v.co.z * .72) for v in bm.verts})
    commit(core, bm, lambda face, ps: [(x, .98 - 1.8 * math.hypot(x, z)) for x, _, z in ps], 1, 2)
    return [((174, 104, 25), (255, 237, 89), .04), ((255, 198, 60), (255, 253, 219), .025)]


MODELS["spark"] = ("streaks", "A white-hot spark with thin irregular gold streaks and detached flecks.", spark)

def flash(meshes):
    tip_lengths = (1.12, .64, .84, .52, .77, .69, 1.16, .64, .38, .76, .48, .75)
    # The heat gradient runs from ember edges through yellow shoulders to a white centre.
    layers = [("glow_flash", 12, 1.0, .36, .13), ("glow_mid", 8, .76, .32, .07),
              ("glow_core", 6, .52, .38, .04)]
    for band, (name, rays, scale, inset, turn) in enumerate(layers):
        obj = meshes[name]
        bm = edit_mesh(obj)
        positions = {}
        gradients = {}
        for v in bm.verts:
            x, y, z = v.co
            if math.hypot(x, z) < .005:
                positions[v.index] = (.035 * band, y, .018 * band)
                gradients[v.index] = .99
                continue
            a = math.atan2(z, x) % math.tau
            slot = round(a * rays / math.pi)
            if slot % 2:
                radius = inset * (1 + .10 * math.sin(5 * a))
                gradients[v.index] = .52 if band == 0 else .72
            else:
                sector = a * 12 / math.tau
                j = int(sector)
                radius = ((1 - sector + j) * tip_lengths[j % 12] +
                          (sector - j) * tip_lengths[(j + 1) % 12])
                gradients[v.index] = .11 if band == 0 else .22 if band == 1 else .49
            a += turn
            positions[v.index] = (.035 * band + scale * radius * math.cos(a), y,
                                  .018 * band + .90 * scale * radius * math.sin(a))
        set_positions(bm.verts, positions)
        stops = {tuple(v.co): gradients[v.index] for v in bm.verts}
        commit(obj, bm, lambda face, ps: [(co.x * .43, stops[tuple(co)]) for co in ps], band, 3)
    return [((189, 29, 12), (255, 173, 71), .035),
            ((255, 91, 31), (255, 245, 182), .028),
            ((255, 191, 65), (255, 255, 250), .012)]


MODELS["flash"] = ("ember", "A hot white centre under irregular yellow and red-orange burst rays.", flash)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("model", choices=sorted(MODELS))
    make_variant(parser.parse_args(sys.argv[sys.argv.index("--") + 1:]).model)
