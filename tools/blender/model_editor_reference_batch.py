"""Edit existing reference-sheet models into independent GLB and Blender variants."""

import argparse
import hashlib
import json
import math
import struct
import subprocess
import sys
import time
from pathlib import Path

import bmesh
import bpy
from mathutils import Vector
from mathutils.bvhtree import BVHTree

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_positions
from model_editor_splash_demo import components, select


ROOT = Path(__file__).resolve().parents[2]
TEXTURE_SCRIPT = Path(__file__).with_name("model_editor_batch_texture.py")
REFERENCE_ATLAS = Path(__file__).with_name("model_editor_reference_atlas.py")
NEUTRAL = (1.0, 1.0, 1.0)
PLAN = {}
PART_TINTS = {
    "fu_floor_lamp": {"base": "#3d362e", "shade": "#907348"},
    "c_vase": {"band": "#546182"},
}


def recipes(family, folder, entries):
    for name, detail, scale, paint, parts in entries:
        PLAN[name] = (family, folder, detail, scale, paint, parts)


# Scale uses Blender X, Y, Z. Part factors are relative to the world-space
# attachment, so children can follow the same edit without exposing joints.
recipes("terrain", "level", [
    ("na_tree_round", "Fuller leafy crown with a broader root flare",
     (1.00, .95, 1.06), (.91, .91, .85, 1.07, 1.16, 5), {"leaf": (1.09, 1.06, 1.15)}),
    ("na_tree_dead", "Crooked branch ends and a heavier, weathered root flare",
     (1.04, 1.04, 1.00), (.91, .88, .82, 1.04, .86, 6), {}),
    ("na_rock_small", "Squat asymmetrical rock with cooler broad facets",
     (1.02, 1.07, .87), (.85, .86, .90, 1.04, .78, 4), {}),
    ("na_rock_large", "Irregular boulder with a shorter cap and deep lower facets",
     (1.04, 1.05, 1.03), (.84, .86, .89, 1.10, .79, 5), {}),
    ("na_rock_flat", "Broad low slab with a flatter, chipped upper edge",
     (1.10, 1.12, .88), (.89, .90, .92, 1.04, .82, 5), {}),
    ("na_bush", "Wide stepped foliage silhouette in darker yellow-greens",
     (1.20, 1.16, .98), (.89, .93, .84, 1.08, 1.04, 6), {}),
    ("na_flowers", "Fuller coloured blooms over a lower spreading base of leaves",
     (.95, .95, 1.08), (.97, .91, .90, 1.03, .98, 4), {"leaves": (1.14, 1.12, .83)}),
    ("na_cliff", "Uneven sloped grass lip over flared rock columns",
     (1.05, .98, .94), (.87, .88, .84, 1.05, .95, 5), {}),
    ("na_island", "Broader floating ground with the tree nestled near the turf",
     (1.09, 1.07, .91), (.90, .90, .86, 1.07, 1.00, 5), {"crown": (1.16, 1.13, 1.08)}),
    ("na_planet", "Rounded globe with subtler ocean colour and mottled land",
     (1.00, 1.00, 1.00), (.90, .93, .95, 1.06, .87, 4), {}),
])

recipes("beasts", "enemies", [
    ("horse", "Stockier chest, thicker neck and a larger head and saddle",
     (1.20, 1.04, .90), (.98, .94, .90, 1.08, .94, 6),
     {"neck": (1.13, 1.12, 1.02), "head": (1.10, 1.14, 1.08), "saddle": (1.15, 1.20, 1.10)}),
    ("cow", "Broader barrel and muzzle with warmer cream and distinct dark patches",
     (1.11, 1.05, .95), (.96, .94, .91, 1.06, .93, 5),
     {"head": (1.08, 1.09, 1.06), "muzzle": (1.08, 1.06, 1.10), "horns": (1.12, 1.05, 1.24)}),
    ("sheep", "Fuller low fleece and cap above shorter dark lower legs",
     (1.06, 1.03, .94), (1.02, .99, .96, 1.08, .88, 6),
     {"head": (1.05, 1.07, 1.05), "fleece_cap": (1.12, 1.13, 1.18)}),
    ("pig", "Rounder belly, broad snout and a more prominent curled tail",
     (1.12, 1.06, .96), (.98, .91, .91, 1.07, .96, 5),
     {"head": (1.10, 1.04, 1.04), "snout": (1.12, 1.10, 1.01), "tail": (1.15, 1.18, 1.20)}),
])

recipes("containers", "level", [
    ("c_chest", "Stouter chest with wider ironwork and an enlarged lock plate",
     (1.08, 1.03, .95), (.88, .89, .91, 1.09, .90, 5), {"lock": (1.30, 1.14, 1.24)}),
    ("c_crate", "Heavier corner frame and raised timber cross braces",
     (1.00, 1.00, 1.03), (.88, .86, .82, 1.06, .96, 5), {"frame": (1.02, 1.02, 1.00)}),
    ("c_barrel", "Bulging wooden staves, broad shoulders and prominent iron hoops",
     (1.08, 1.08, .98), (.94, .90, .83, 1.01, 1.03, 6), {}),
    ("c_sack", "Boxier canvas base with a softer, folded mouth",
     (1.01, 1.06, 1.04), (.87, .87, .85, 1.06, .86, 6), {}),
    ("c_jar", "Full orange-clay belly with a compact, thickened throat",
     (1.04, 1.04, 1.07), (.91, .88, .84, 1.01, .94, 6), {}),
    ("c_vase", "Wider foot and shoulder around a darkened blue band",
     (1.08, 1.08, .98), (.93, .93, .89, 1.05, .90, 5), {}),
    ("c_locker", "Broader sheet-metal cabinet with a heavier handle",
     (1.20, 1.02, .98), (.87, .90, .94, 1.07, .75, 5), {"handle": (1.20, 1.23, 1.14)}),
])

recipes("furniture", "props", [
    ("fu_bed", "Chunkier posts and a fuller red cover",
     (1.07, 1.00, .96), (.91, .90, .90, 1.03, .90, 5), {"blanket": (1.02, 1.01, 1.08)}),
    ("fu_table", "Stouter legs under a slightly thicker tabletop",
     (1.02, 1.02, 1.00), (.90, .88, .83, 1.05, .93, 6), {}),
    ("fu_chair", "Broad slat and thicker feet with an open lower back",
     (1.04, 1.04, 1.00), (.89, .88, .85, 1.06, .91, 5), {}),
    ("fu_sofa", "Wider green upholstery with deeper arms and seats",
     (1.08, 1.06, .96), (.86, .91, .84, 1.02, .91, 6), {}),
    ("fu_bookshelf", "Wider timber frame with staggered painted book heights",
     (1.07, 1.07, .99), (.90, .88, .85, 1.05, .82, 5), {}),
    ("fu_desk", "Wider top and stronger drawer pull on the warm timber frame",
     (1.07, .99, .97), (.92, .89, .85, 1.06, .91, 5), {"knob": (1.21, 1.18, 1.16)}),
    ("fu_floor_lamp", "Squatter widening shade and a heavier dark octagonal foot",
     (1.00, 1.00, .97), (.94, .91, .84, 1.03, .88, 4),
     {"shade": (1.14, 1.14, .79), "base": (1.15, 1.15, 1.05)}),
    ("fu_door", "A heavier centre rail between reduced raised panels",
     (1.01, 1.08, 1.00), (.92, .88, .83, 1.06, .91, 5), {"knob": (1.13, 1.17, 1.13)}),
    ("fu_window", "A squarer frame around muted blue panes",
     (1.08, 1.10, .91), (.90, .91, .90, 1.04, .83, 5), {}),
    ("fu_clock", "Thicker octagonal frame and hands angled toward ten and two",
     (1.03, 1.15, 1.03), (.94, .92, .88, 1.04, .88, 5), {}),
])


def terrain(name, part, p, t, rx, ry, height):
    x, y, z = p
    if name == "na_tree_round" and part == "trunk":
        root = 1 + .18 * max(0, 1 - t * 9)
        return Vector((x * root, y * root, z))
    if name == "na_tree_dead":
        tips = max(0, t - .41)
        return Vector((x * (1 + .11 * t) + .41 * rx * tips * math.sin(12 * t + x * 1.7),
                       y + .37 * ry * tips * math.cos(10 * t + 4 * x), z + .064 * height * tips * math.sin(4 * x)))
    if name.startswith("na_rock_"):
        tilt = {"na_rock_small": .22, "na_rock_large": -.16, "na_rock_flat": -.11}[name]
        f = 1 + tilt * (t - .34)
        return Vector((x * f + tilt * rx * t, y * f - tilt * .30 * ry * t,
                       z + height * .12 * t * math.sin(x / rx * 2.3 + y / ry * .8)))
    if name == "na_bush":
        angle = math.atan2(y / ry, x / rx)
        f = 1 + .078 * math.cos(7 * angle + 9 * t) + .037 * math.sin(18 * t)
        return Vector((x * f, y * f, z))
    if name == "na_flowers" and part.startswith("petal"):
        # Keep each stem attachment while thickening the flatter flower heads.
        f = 1 + .09 * math.sin(7 * x + 3 * y) ** 2
        return Vector((x * f, y * f, z + .026 * math.cos(x * 16 + y * 13)))
    if name in ("na_cliff", "na_island"):
        if name == "na_island":
            if part in ("crown", "trunk"):
                return Vector((x, y, z - .20 * max(0, (t - .48) / .52)))
            f = 1 + .10 * (1 - t)
        else:
            f = 1 + .12 * (1 - t) * math.cos(5.5 * x / rx + 4 * y / ry)
        rake = .094 if name == "na_cliff" else .042
        return Vector((x * f, y * f, z + rake * height * t * (x / rx + .22 * math.sin(4 * y / ry))))
    if name == "na_planet":
        centre = Vector((0, 0, height * .5))
        d = p - centre
        return centre + d.lerp(d.normalized() * (height * .5), .52)
    return p


def hard_surface(name, part, p, t, rx, ry, height):
    x, y, z = p
    if name == "c_barrel":
        f = 1 + .14 * (math.sin(math.pi * t) ** 2) + (.022 if part == "hoops" else 0)
        return Vector((x * f, y * f, z))
    if name == "c_sack":
        # Broad, compressed shoulders below the knot and a less symmetric mouth.
        wave = math.sin(5 * math.atan2(y, x) + t * 4)
        f = 1 + .16 * max(0, 1 - 2.9 * t) - .15 * max(0, (t - .78) / .22)
        return Vector((x * f, y * f, z + .06 * height * max(0, (t - .78) / .22) * wave))
    if name in ("c_jar", "c_vase"):
        f = 1 + .12 * math.sin(math.pi * t) - (.12 if name == "c_jar" else .048) * t ** 5
        return Vector((x * f, y * f, z))
    if name == "fu_table" and t < .90:
        # Each leg expands around its corner instead of spreading the foot centres.
        cx, cy = math.copysign(.80 * rx, x), math.copysign(.80 * ry, y)
        return Vector((cx + 1.20 * (x - cx), cy + 1.20 * (y - cy), z))
    if name == "fu_chair":
        if abs(x) < .72 * rx and abs(y - .195) < .016 and .46 < t < .87:
            return Vector((x, y, height * (.77 + .07 * (t - .48) / .36)))
        if t < .41:
            cx, cy = math.copysign(.185, x), math.copysign(.185, y)
            return Vector((cx + 1.24 * (x - cx), cy + 1.24 * (y - cy), z))
    if name == "fu_bookshelf" and part.startswith("books_"):
        return Vector((x, y, z + .026 * height * math.sin(x * 71 + t * 8) * (t * 4 % 1)))
    if name == "fu_door" and part == "panel":
        cx = math.copysign(.40 * rx, x)
        return Vector((cx + .85 * (x - cx), y, z))
    if name == "fu_clock" and part == "hands" and t > .49 and abs(x) < .26 * rx:
        a = .62
        dz = z - height * .5
        return Vector((x * math.cos(a) + dz * math.sin(a), y, height * .5 + dz * math.cos(a) - x * math.sin(a)))
    return p


def creature(name, part, p, t, rx, ry, height):
    x, y, z = p
    barrel = max(0, 1 - abs(y / ry) * .7)
    bulge = math.exp(-((t - .52) / .20) ** 2)
    if name == "cow" and part in ("body", "spots"):
        return Vector((x * (1 + .14 * barrel * bulge), y, z - height * .046 * barrel * bulge))
    if name == "sheep" and part == "body":
        return Vector((x * (1 + .095 * bulge), y, z - height * .075 * bulge))
    if name == "pig" and part == "body":
        return Vector((x * (1 + .09 * barrel * bulge), y, z - height * .027 * barrel * bulge))
    return p


def transform(objects, world, name, family, scale, parts, extents):
    rx, ry, height = extents
    deform = {"terrain": terrain, "beasts": creature, "containers": hard_surface,
              "furniture": hard_surface}[family]

    ancestors = {}
    pivots = {obj: matrix.translation for obj, matrix in world.items()}
    for obj in objects:
        node = obj
        ancestry = []
        while node in world:
            ancestry.append(node)
            node = node.parent
        ancestors[obj] = ancestry
        if family != "beasts" and obj.type == "MESH" and obj.name in parts:
            corners = [world[obj] @ Vector(corner) for corner in obj.bound_box]
            pivots[obj] = sum(corners, Vector()) / 8

    def apply(obj, point):
        part = obj.name
        p = point.copy()
        # Work outward through the hierarchy so siblings share the same attachment frame.
        for node in ancestors[obj]:
            factor = parts.get(node.name, NEUTRAL)
            if factor != NEUTRAL:
                pivot = pivots[node]
                p = pivot + Vector((p[i] - pivot[i]) * factor[i] for i in range(3))
        p = deform(name, part, p, max(0, min(1, p.z / height)), rx, ry, height)
        return Vector(p[i] * scale[i] for i in range(3))

    target = {}
    for obj in objects:
        matrix = world[obj].copy()
        matrix.translation = apply(obj, world[obj].translation)
        target[obj] = matrix
    # Parent first, so changing a parent cannot move a child which is already placed.
    ordered = sorted(objects, key=lambda obj: len(ancestors[obj]))
    for obj in ordered:
        obj.matrix_world = target[obj]
        if obj.type == "MESH":
            inverse = target[obj].inverted()
            set_positions(obj.data.vertices, {v.index: inverse @ apply(obj, world[obj] @ v.co) for v in obj.data.vertices})
            obj.data.update()
        bpy.context.view_layer.update()


def add_crate_braces(obj, extents):
    """Add bevel-free timber strips inside the four existing corner frames."""
    rx, ry, height = extents
    mesh = obj.data
    bm = bmesh.new()
    bm.from_mesh(mesh)
    uv = bm.loops.layers.uv.verify()
    originals = [loop[uv].uv.copy() for face in bm.faces for loop in face.loops]
    timber = sum(originals[:3], Vector((0, 0))) / 3
    inverse = obj.matrix_world.inverted()
    for axis, size, side_span in ((0, rx, ry), (1, ry, rx)):
        for side in (-1, 1):
            normal = Vector((0, 0, 0))
            normal[axis] = side
            for diagonal in (-1, 1):
                a = Vector((0, 0, height * .18))
                b = Vector((0, 0, height * .84))
                a[axis] = b[axis] = side * size * .978
                a[1 - axis], b[1 - axis] = -diagonal * side_span * .69, diagonal * side_span * .69
                half = (b - a).cross(normal).normalized() * .026
                offset = normal * (.026 if diagonal > 0 else .022)
                corners = [a - half, b - half, b + half, a + half]
                points = [bm.verts.new(inverse @ (p + d)) for d in (Vector(), offset) for p in corners]
                indices = ((0, 3, 2, 1), (4, 5, 6, 7), (0, 1, 5, 4),
                           (1, 2, 6, 5), (2, 3, 7, 6), (3, 0, 4, 7))
                for face in indices:
                    face = bm.faces.new([points[i] for i in face])
                    for i, loop in enumerate(face.loops):
                        loop[uv].uv = timber + Vector(((i in (1, 2)) * .007, (i >= 2) * .009))
    bmesh.ops.recalc_face_normals(bm, faces=list(bm.faces))
    bm.to_mesh(mesh)
    bm.free()
    mesh.update()


def add_bush_sprigs(obj, extents):
    rx, ry, height = extents
    matrix = obj.matrix_world
    inverse = matrix.inverted()
    bm = bmesh.new()
    bm.from_mesh(obj.data)
    uv = bm.loops.layers.uv.verify()
    samples = [(matrix @ face.calc_center_median(),
                sum((loop[uv].uv for loop in face.loops), Vector((0, 0))) / len(face.loops))
               for face in bm.faces]
    for band, count in ((.39, 11), (.63, 10), (.83, 8)):
        for i in range(count):
            angle = math.tau * (i + band) / count
            outward = Vector((math.cos(angle), math.sin(angle), 0))
            tangent = Vector((-outward.y, outward.x, 0))
            root, texel = max(samples, key=lambda pair: outward.dot(pair[0]) -
                              1.7 * abs(pair[0].z - band * height) - .8 * abs(tangent.dot(pair[0])))
            reach = min(rx, ry) * (.156 + .033 * math.sin(13 * angle))
            tail = root + outward * reach - Vector((0, 0, reach * .66))
            mid = root.lerp(tail, .51) + Vector((0, 0, reach * .22))
            points = (root, mid + tangent * reach * .36, tail, mid - tangent * reach * .36)
            verts = [bm.verts.new(inverse @ p) for p in points]
            for indices in ((0, 1, 2), (0, 2, 3)):
                face = bm.faces.new([verts[k] for k in indices])
                for k, loop in enumerate(face.loops):
                    loop[uv].uv = texel + Vector((.012 * (k == 1), .014 * (k == 2)))
    bm.to_mesh(obj.data)
    bm.free()
    obj.data.update()


def fit_cow_spots(spots, body):
    """Conform the black overlay to the newly rounded barrel."""
    surface = BVHTree.FromPolygons([body.matrix_world @ v.co for v in body.data.vertices],
                                  [tuple(face.vertices) for face in body.data.polygons])
    inverse = spots.matrix_world.inverted()
    height = body.matrix_world.translation.z
    bm = bmesh.new()
    bm.from_mesh(spots.data)
    bmesh.ops.remove_doubles(bm, verts=list(bm.verts), dist=.00001)
    bmesh.ops.subdivide_edges(bm, edges=list(bm.edges), cuts=2, use_grid_fill=True)
    for vertex in bm.verts:
        point = spots.matrix_world @ vertex.co
        origin = Vector((0, point.y, height))
        direction = (point - origin).normalized()
        hit, _, _, _ = surface.ray_cast(origin, direction)
        if hit is not None:
            vertex.co = inverse @ (hit + direction * .008)
    bm.to_mesh(spots.data)
    bm.free()
    spots.data.update()


def face_flowers(obj):
    """Round the points into petals and turn the blooms up from the horizontal."""
    matrix = obj.matrix_world
    inverse = matrix.inverted()
    bm = bmesh.new()
    bm.from_mesh(obj.data)
    bmesh.ops.remove_doubles(bm, verts=list(bm.verts), dist=.00001)
    bm.verts.index_update()
    uv = bm.loops.layers.uv.verify()
    groups = []
    for group in components(bm):
        centre = sum((matrix @ v.co for v in group), Vector()) / len(group)
        faces = {face for vertex in group for face in vertex.link_faces}
        samples = [loop[uv].uv.copy() for face in faces for loop in face.loops]
        groups.append((group, centre, sum(samples, Vector((0, 0))) / len(samples)))
    if obj.name == "centre":
        for group, centre, _ in groups:
            for vertex in group:
                x, y, _ = (matrix @ vertex.co) - centre
                vertex.co = inverse @ (centre + Vector((x, y * .57 - .008, y * .82)))
    else:
        for face in list(bm.faces):
            bm.faces.remove(face)
        for edge in list(bm.edges):
            bm.edges.remove(edge)
        for group, centre, paint in groups:
            count = 5 * 5
            ring = []
            for i in range(count):
                angle = math.tau * i / count
                r = .162 + .043 * math.cos(angle * 5)
                v = group[i] if i < len(group) else bm.verts.new((0, 0, 0))
                v.co = inverse @ (centre + Vector((r * math.cos(angle), r * .57 * math.sin(angle),
                                                   r * .82 * math.sin(angle))))
                ring.append(v)
            centre_vert = bm.verts.new(inverse @ centre)
            for i in range(count):
                face = bm.faces.new((centre_vert, ring[i], ring[(i + 1) % count]))
                for j, loop in enumerate(face.loops):
                    loop[uv].uv = paint + Vector((.011 * (j == 1), .010 * (j == 2)))
    bm.to_mesh(obj.data)
    bm.free()
    obj.data.update()


def read_glb(path):
    raw = path.read_bytes()
    size = struct.unpack_from("<I", raw, 12)[0]
    return json.loads(raw[20:20 + size]), raw[28 + size:]


def embedded_texture(path):
    gltf, buffer = read_glb(path)
    assert len(gltf["images"]) == 1, f"{path} needs an explicit texture slot"
    view = gltf["bufferViews"][gltf["images"][0]["bufferView"]]
    offset = view.get("byteOffset", 0)
    return buffer[offset:offset + view["byteLength"]]


def make_variant(name, python, work, structural=False):
    family, category, detail, scale, paint, parts = PLAN[name]
    source = ROOT / "assets" / category / name / f"{name}.glb"
    metadata = json.loads(source.with_suffix(".json").read_text(encoding="utf-8"))
    source_hash = hashlib.sha256(source.read_bytes()).hexdigest()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    if not hasattr(bpy.types.Scene, "ore_texture_node"):
        register()
    started = time.perf_counter()
    stem = name + ("_reference" if structural else "_refined")
    folder = source.parent.with_name(stem)
    folder.mkdir(exist_ok=True)
    assert bpy.ops.ore_model.import_model(filepath=str(source)) == {"FINISHED"}
    originals = list(bpy.context.selected_objects)
    assert bpy.ops.ore_model.fork() == {"FINISHED"}
    copied = list(bpy.context.selected_objects)
    for obj in originals:
        obj.name = "Source - " + obj.name
    for obj in copied:
        obj.name = obj.name.rsplit(".", 1)[0]
    meshes = [obj for obj in copied if obj.type == "MESH"]
    assert {obj.name for obj in meshes} == set(metadata["parts"]), name
    world = {obj: obj.matrix_world.copy() for obj in copied}
    extents = Vector((metadata["size"][0] * .5, metadata["size"][2] * .5, metadata["size"][1]))
    if structural:
        from model_editor_structural import FEATURES, rebuild
        detail = FEATURES[name]
        if family == "beasts":
            transform(copied, world, name, family, scale, parts, extents)
        metadata["parts"].update(rebuild(name, family, meshes, metadata["size"], meshes[0].active_material))
    else:
        transform(copied, world, name, family, scale, parts, extents)
        if name == "c_crate":
            add_crate_braces(next(obj for obj in meshes if obj.name == "frame"), extents)
        if name == "na_bush":
            add_bush_sprigs(meshes[0], extents)
        if name == "cow":
            nodes = {obj.name: obj for obj in meshes}
            fit_cow_spots(nodes["spots"], nodes["body"])
        if name == "na_flowers":
            for obj in meshes:
                if obj.name.startswith("petal") or obj.name == "centre":
                    face_flowers(obj)

    image = folder / f"{stem}_texture.png"
    source_image = work / f"{name}_embedded.png"
    source_image.write_bytes(embedded_texture(source))
    if structural:
        template = work / ("reference_globe.png" if name == "na_planet" else "reference_palette.png")
        subprocess.run([python, str(REFERENCE_ATLAS), str(source_image), str(image),
                        "--template", str(template)], check=True)
    else:
        subprocess.run([python, str(TEXTURE_SCRIPT), str(source_image), str(image), *map(str, paint)], check=True)
    leader = meshes[0]
    select([leader], leader)
    assert bpy.ops.ore_model.texture(filepath=str(image)) == {"FINISHED"}
    for obj in meshes[1:]:
        slot = obj.material_slots[0]
        slot.link, slot.material = "OBJECT", leader.active_material

    select(copied, leader)
    target = folder / f"{stem}.glb"
    assert bpy.ops.ore_model.export_variant(filepath=str(target)) == {"FINISHED"}
    positions = [obj.matrix_world @ v.co for obj in meshes for v in obj.data.vertices]
    bounds = [(min(p[i] for p in positions), max(p[i] for p in positions)) for i in range(3)]
    display_size = [round(bounds[i][1] - bounds[i][0], 4) for i in (0, 2, 1)]
    for obj in meshes:
        obj.data.calc_loop_triangles()
    triangles = sum(len(obj.data.loop_triangles) for obj in meshes)
    metadata.update(name=stem, path=f"res://assets/{category}/{stem}/{stem}.glb", score=0, size=display_size,
                    describe=detail, triangles=triangles, variant_of=metadata["path"],
                    reference=f"res://library/refs/{family}_ref.png")
    if not structural:
        metadata["parts"].update(PART_TINTS.get(name, {}))
    (folder / f"{stem}.json").write_text(json.dumps(metadata, indent=2) + "\n", encoding="utf-8")
    centre = [(low + high) * .5 for low, high in bounds]
    for screen in bpy.data.screens:
        for area in screen.areas:
            if area.type == "VIEW_3D":
                space = area.spaces.active
                space.shading.color_type = "TEXTURE"
                space.region_3d.view_location = centre
                space.region_3d.view_distance = max(display_size) * 2
                space.region_3d.view_rotation = Vector((1, .56, -.32)).to_track_quat("-Z", "Y")
    bpy.ops.file.pack_all()
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(folder / f"{stem}.blend"))
    elapsed = time.perf_counter() - started
    gltf, _ = read_glb(target)
    assert embedded_texture(target) and set(metadata["parts"]) <= {n["name"] for n in gltf["nodes"]}
    assert triangles == sum(gltf["accessors"][p["indices"]]["count"] // 3
                            for m in gltf["meshes"] for p in m["primitives"])
    assert hashlib.sha256(source.read_bytes()).hexdigest() == source_hash
    record = {"model": name, "variant": stem, "family": family, "folder": category,
              "elapsed": round(elapsed, 3), "triangles": triangles, "detail": detail}
    if structural:
        record["prior"] = name + "_refined"
    return record


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--python", required=True, help="Workspace Python with Pillow")
    cli.add_argument("--work", required=True, type=Path)
    cli.add_argument("--family", choices=("terrain", "beasts", "containers", "furniture"))
    cli.add_argument("--structural", action="store_true", help="Rebuild the visible reference geometry")
    cli.add_argument("models", nargs="*", metavar="MODEL")
    args = cli.parse_args(sys.argv[sys.argv.index("--") + 1:])
    if unknown := set(args.models) - PLAN.keys():
        cli.error("Unknown source names: " + ", ".join(sorted(unknown)))
    selected = args.models or [name for name in PLAN if args.family is None or PLAN[name][0] == args.family]
    args.work.mkdir(parents=True, exist_ok=True)
    if args.structural:
        started = time.perf_counter()
        subprocess.run([args.python, str(REFERENCE_ATLAS), str(args.work / "reference_palette.png")], check=True)
        if "na_planet" in selected:
            subprocess.run([args.python, str(REFERENCE_ATLAS), str(args.work / "reference_globe.png"), "--globe"],
                           check=True)
        (args.work / "palette_setup_seconds.txt").write_text(f"{time.perf_counter() - started:.3f}\n",
                                                             encoding="utf-8")
    for name in selected:
        result = make_variant(name, args.python, args.work, args.structural)
        (args.work / f"{name}.json").write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
        print("MODEL_TIME", json.dumps(result), flush=True)
