"""Reproduce the water-splash variant using the Model Editor operations."""

import json
import math
import struct
import sys
import zlib
from pathlib import Path

import bmesh
import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_positions, set_uvs


ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "assets/effects/fx_splash/fx_splash.glb"
OUT = ROOT / "assets/effects/fx_splash_crown"
NAME = OUT.name


def select(objects, active):
    for obj in bpy.context.selected_objects:
        obj.select_set(False)
    for obj in objects:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = active


def components(bm):
    remaining = set(bm.verts)
    result = []
    while remaining:
        group = [min(remaining, key=lambda v: v.index)]
        remaining.remove(group[0])
        for vertex in group:
            for edge in vertex.link_edges:
                other = edge.other_vert(vertex)
                if other in remaining:
                    remaining.remove(other)
                    group.append(other)
        result.append(group)
    return result


def commit_mesh(obj, bm, uv_at):
    bmesh.ops.recalc_face_normals(bm, faces=list(bm.faces))
    bm.to_mesh(obj.data)
    bm.free()
    mesh = obj.data
    layer = mesh.uv_layers.active or mesh.uv_layers.new(name="Water atlas")
    coordinates = {}
    for face in mesh.polygons:
        corners = [uv_at(mesh.vertices[mesh.loops[i].vertex_index].co) for i in face.loop_indices]
        crosses_seam = max(u for u, _ in corners) - min(u for u, _ in corners) > 0.5
        for index, (u, v) in zip(face.loop_indices, corners):
            coordinates[index] = (u + (1 if crosses_seam and u < 0.5 else 0), v)
    set_uvs(layer, coordinates)
    mesh.update()


def polar(point):
    return math.atan2(point.y, point.x) % math.tau / math.tau


def connect(bm, inner, outer):
    for i in range(len(inner)):
        j = (i + 1) % len(inner)
        bm.faces.new((inner[i], inner[j], outer[j], outer[i]))


def reshape_crown(obj):
    bm = bmesh.new()
    bm.from_mesh(obj.data)
    bmesh.ops.remove_doubles(bm, verts=list(bm.verts), dist=0.00001)
    bm.verts.index_update()
    groups = components(bm)
    drops = sorted((group for group in groups if min(v.co.z for v in group) > 0.78),
                   key=lambda group: sum(v.co.x for v in group))
    drop_verts = {v for group in drops for v in group}
    base = sorted((v for v in bm.verts if v not in drop_verts), key=lambda v: v.index)
    for face in list(bm.faces):
        if face.verts[0] not in drop_verts:
            bm.faces.remove(face)
    for edge in list(bm.edges):
        if not edge.link_faces:
            bm.edges.remove(edge)

    # Reuse the welded spike vertices as the foot and shoulders of a continuous crown.
    # Each quadrant has a different silhouette and the rim curls outward near the tips.
    rim = [.32, .50, .25, .61, .43, .27, .46, .86, .49, .28,
           .76, .35, .23, .50, .35, .18, .42, .23, .28, .57]
    profiles = [(0.32, 0.018, 0), (0.34, 0.014, 0.51), (0.39, 0, 1),
                (0.357, 0, 0.98), (0.283, 0.032, 0)]
    rings, positions = [], []
    for radius, foot, height in profiles:
        ring = []
        for i, peak in enumerate(rim):
            angle = math.tau * i / len(rim)
            r = radius + height ** 2 * (0.04 + 0.17 * peak) + 0.018 * math.cos(7 * angle)
            co = (-1.12 * r * math.cos(angle) + 0.018 * height, r * math.sin(angle) * 0.86,
                  foot + 0.89 * height * peak)
            v = base.pop(0) if base else bm.verts.new(co)
            ring.append(v)
            positions.append((v, co))
        rings.append(ring)
    for a, b in zip(rings, rings[1:] + rings[:1]):
        connect(bm, a, b)

    placements = [(-0.65, 0.05, .755, .043), (0.08, .19, .99, .062), (.67, .14, .74, .043),
                  (-.75, .16, .91, .043), (-.39, .20, .68, .048), (.22, .23, .81, .044),
                  (.46, .11, .68, .040), (.78, .21, .87, .043)]
    template = drops[1]
    template_faces = [tuple(template.index(v) for v in face.verts) for face in bm.faces if face.verts[0] in template]
    droplet_vertices = []
    for i, (x, y, z, radius) in enumerate(placements):
        group = drops[i] if i < len(drops) else [bm.verts.new(v.co) for v in template]
        if i >= len(drops):
            for face in template_faces:
                bm.faces.new(tuple(group[j] for j in face))
        centre = sum((v.co for v in group), Vector()) / len(group)
        size = max((v.co - centre).length for v in group)
        for v in group:
            relative = (v.co - centre) * (radius / size)
            positions.append((v, (x + relative.x * .78, y + relative.y * .8, z + relative.z)))
            droplet_vertices.append(v)
    bm.verts.index_update()
    bm.verts.ensure_lookup_table()
    set_positions(bm.verts, {v.index: co for v, co in positions})
    drop_positions = {tuple(v.co) for v in droplet_vertices}

    def crown_uv(co):
        # The droplets and the rim get distinct bands of the same texture atlas.
        if tuple(co) in drop_positions:
            return polar(co), .69 + .12 * min(1, max(0, (co.z - .58) / .44))
        angle = math.atan2(co.y / .86, -(co.x - .012) / 1.12) % math.tau
        index = round(angle / math.tau * len(rim)) % len(rim)
        vertical = min(1, max(0, (co.z - .02) / max(.12, .89 * rim[index] - .02)))
        return polar(co), .10 + .50 * vertical

    commit_mesh(obj, bm, crown_uv)


def reshape_ripple(obj):
    bm = bmesh.new()
    bm.from_mesh(obj.data)
    old_rim = sorted(bm.verts, key=lambda v: polar(v.co))
    for face in list(bm.faces):
        bm.faces.remove(face)
    for edge in list(bm.edges):
        bm.edges.remove(edge)
    angles = [math.tau * i / (2 * len(old_rim)) for i in range(2 * len(old_rim))]
    rings, positions = [], []
    for i, (radius, z) in enumerate([(.22, .047), (.82, .039)]):
        ring = []
        for j, angle in enumerate(angles):
            r = radius * (1 + .018 * math.cos(3 * angle) + .013 * math.sin(7 * angle))
            co = (r * math.cos(angle), r * math.sin(angle) * .86, z)
            v = old_rim[j // 2] if i == 1 and j % 2 == 0 else bm.verts.new(co)
            ring.append(v)
            positions.append((v, co))
        rings.append(ring)
    for a, b in zip(rings, rings[1:]):
        connect(bm, a, b)
    bm.faces.new(rings[0])
    bm.verts.index_update()
    bm.verts.ensure_lookup_table()
    set_positions(bm.verts, {v.index: co for v, co in positions})
    commit_mesh(obj, bm, lambda co: (polar(co), .84 + .14 * max(0, min(1, (math.hypot(co.x, co.y / .86) - .22) / .62))))


def write_texture(path):
    def blend(a, b, amount):
        return tuple(round(x + (y - x) * max(0, min(1, amount))) for x, y in zip(a, b))

    def color(u, v):
        wave = math.sin(math.tau * (9 * u + .12 * math.sin(v * 21)))
        if v >= .83:
            radius = (v - .84) / .14
            foam = max(weight * math.exp(-((radius - peak - .02 * wave) / width) ** 2)
                       for peak, width, weight in ((.30, .098, 1), (.61, .085, .90), (.88, .077, .72)))
            return blend((33, 68, 111), (149, 193, 224), .68 * foam + .05 * (1 + wave))
        if v >= .65:
            return blend((64, 110, 167), (170, 210, 236), (v - .65) * 4.7 + .1 * wave)
        t = max(0, min(1, (v - .1) / .5))
        streak = max(0, wave) ** 6 * (.14 + .15 * t)
        crest = .42 * math.exp(-((t - .97) / .095) ** 2)
        return blend((24, 55, 105), (154, 194, 226), .17 + .40 * t + crest + streak)

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))

    size = 128
    scanlines = [b"\0" + bytes(c for x in range(size) for c in color(x / size, 1 - y / (size - 1)))
                 for y in range(size)]
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 2, 0, 0, 0)) +
                     chunk(b"IDAT", zlib.compress(b"".join(scanlines))) + chunk(b"IEND", b""))


def main():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    OUT.mkdir(parents=True, exist_ok=True)
    assert bpy.ops.ore_model.import_model(filepath=str(SOURCE)) == {"FINISHED"}
    assert bpy.ops.ore_model.fork() == {"FINISHED"}
    variant = list(bpy.context.selected_objects)
    highlight = next(obj for obj in variant if obj.name.startswith("crown."))
    dark = next(obj for obj in variant if obj.name.startswith("crown_dark"))
    ripple = next(obj for obj in variant if obj.name.startswith("ripple"))
    select([highlight, dark], highlight)
    bpy.ops.object.join()
    reshape_crown(highlight)
    reshape_ripple(ripple)
    highlight.name = "Water crown and droplets"
    ripple.name = "Water ripple"
    texture = OUT / f"{NAME}_texture.png"
    write_texture(texture)
    select([highlight], highlight)
    assert bpy.ops.ore_model.texture(filepath=str(texture)) == {"FINISHED"}
    ripple.material_slots[0].link = "OBJECT"
    ripple.material_slots[0].material = highlight.active_material
    select([highlight, ripple, highlight.parent], highlight)
    assert bpy.ops.ore_model.export_variant(filepath=str(OUT / f"{NAME}.glb")) == {"FINISHED"}
    for obj in (highlight, ripple):
        obj.data.calc_loop_triangles()
    sidecar = json.loads(SOURCE.with_suffix(".json").read_text(encoding="utf-8"))
    points = [obj.matrix_world @ v.co for obj in (highlight, ripple) for v in obj.data.vertices]
    size = [round(max(p[i] for p in points) - min(p[i] for p in points), 3) for i in (0, 2, 1)]
    sidecar.update(name=NAME, path=f"res://assets/effects/{NAME}/{NAME}.glb",
                   describe="Water impact with one curled continuous blue crown, eight drops and three ripple bands.",
                   parts={obj.name: "#bcbcbc" for obj in (highlight, ripple)}, score=0, size=size,
                   variant_of="res://assets/effects/fx_splash/fx_splash.glb",
                   reference="res://library/refs/effects_ref.png",
                   triangles=sum(len(obj.data.loop_triangles) for obj in (highlight, ripple)))
    (OUT / f"{NAME}.json").write_text(json.dumps(sidecar, indent=2) + "\n", encoding="utf-8")
    bpy.ops.file.pack_all()
    for screen in bpy.data.screens:
        for area in screen.areas:
            if area.type == "VIEW_3D":
                space = area.spaces.active
                space.shading.light = "FLAT"
                space.shading.color_type = "TEXTURE"
                space.region_3d.view_location = (0, 0, .50)
                space.region_3d.view_distance = 3.0
                space.region_3d.view_rotation = Vector((0, 1, -.24)).to_track_quat("-Z", "Y")
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(OUT / f"{NAME}.blend"))


if __name__ == "__main__":
    main()
