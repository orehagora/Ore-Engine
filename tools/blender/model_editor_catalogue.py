"""Make four editable candidates per asset for an Ore contact-sheet review."""

import argparse
import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy
import bmesh
import numpy as np
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_uvs
from model_editor_splash_demo import select

ROOT = Path(__file__).resolve().parents[2]
NEUTRAL = "#bcbcbc"
MATERIALS = {
    "brick": "brick", "stone": "stone", "slabs": "stone", "columns": "stone", "cap": "stone",
    "rock": "stone", "inside": "stone", "plate": "metal", "blade": "metal", "blade_rim": "metal",
    "handle": "metal", "prongs": "metal", "chain": "metal", "hub": "metal", "grille": "metal",
    "engine": "metal", "exhaust": "metal", "bumper": "metal", "trim": "metal", "panels": "metal",
    "pole": "wood", "posts": "wood", "post": "wood", "board": "wood", "wood": "wood",
    "trunk": "wood", "planks": "wood", "cork": "wood", "cloth": "cloth", "rope": "cloth",
    "windows": "glass", "glass": "glass", "door": "wood", "doors": "metal", "lit": "glass",
    "leaf": "leaf", "leaves": "leaf", "crown": "leaf", "grass_top": "leaf", "grass_side": "leaf",
    "rim": "metal", "skin": "skin", "body": "enamel", "hull": "enamel", "roof": "roof",
}


def color(tint):
    return np.array([int(tint[i:i + 2], 16) / 255 for i in (1, 3, 5)])


def texture_nodes(obj):
    return {i: next((node for node in material.node_tree.nodes if node.type == "TEX_IMAGE" and node.image), None)
            for i, material in enumerate(obj.data.materials) if material and material.use_nodes}


def image_array(image):
    width, height = image.size
    data = np.empty(width * height * 4, dtype=np.float32)
    image.pixels.foreach_get(data)
    return data.reshape(height, width, 4)


def image_from_pixels(name, pixels):
    height, width = pixels.shape[:2]
    image = bpy.data.images.new(name, width, height, alpha=True)
    image.colorspace_settings.name = "sRGB"
    image.pixels.foreach_set(np.ascontiguousarray(pixels, dtype=np.float32).ravel())
    image.update()
    image.pack()
    return image


def material_kind(row, part):
    family, name = row["family"], row["name"]
    if part.startswith("wheel"):
        return "rubber"
    if part.startswith("glow_"):
        return "glow"
    if family == "Level kit":
        surface = name.rsplit("_", 1)[-1]
        if surface == "snow":
            return "snow" if part == "snow" else "stone"
        return surface if not part.startswith("kerb") else "enamel"
    if family == "Buildings":
        if part == "walls":
            return "stone" if name in ("b_hangar", "b_dome_tower") else "plaster"
        if part == "roof":
            return "metal" if "hangar" in name or "dome" in name else "roof"
    if family == "Hazards":
        if part in ("frame", "feet"):
            return "wood"
        if part in ("body", "blade", "blade_rim", "plate", "spikes", "slot", "prongs"):
            return "metal"
    if family == "Vehicles":
        if part in ("frame", "bed"):
            return "metal"
        if part == "seat":
            return "rubber"
    if family == "Effects":
        return "smoke" if part in ("smoke", "puff") else "glow"
    if family == "Pickups":
        return "glass" if part in ("gem", "liquid", "liquid_shine", "glass") else MATERIALS.get(part, "metal")
    if family == "Creatures":
        if "wool" in part or (name == "woolly" and part in ("body", "tail")):
            return "wool"
        return "skin" if not part.startswith("glow_") else "glow"
    return MATERIALS.get(part, "stone" if part in ("base", "foot", "ground") else "enamel")


def noise(x, y, z, scale):
    a = np.floor(x * scale).astype(np.int64)
    b = np.floor(y * scale).astype(np.int64)
    c = np.floor(z * scale).astype(np.int64)
    hashed = ((a * 73856093) ^ (b * 19349663) ^ (c * 83492791)) & 0xffffffff
    hashed ^= hashed >> 16
    hashed = (hashed * 0x45d9f3b) & 0xffffffff
    return ((hashed ^ (hashed >> 16)) & 255) / 255 - 0.5


def pattern(kind, xyz, normal, motif):
    x, y, z = xyz.T
    vertical = abs(normal[2]) < 0.55
    across = x if abs(normal[1]) >= abs(normal[0]) else y
    a, b = (across, z) if vertical else (x, y)
    pixel = noise(x, y, z, 46)
    patch = noise(x + 0.14 * z, y - 0.09 * x, z, 12)
    if kind in ("brick", "stone", "roof") and motif:
        frequency = {"brick": 7, "stone": 4, "roof": 7}[kind]
        row = np.floor(b * frequency)
        u = (a * frequency * 0.56 + (row % 2) * 0.5) % 1
        v = (b * frequency) % 1
        edge = np.minimum(np.minimum(u, 1 - u), np.minimum(v, 1 - v))
        course = noise(np.floor(a * frequency * 0.56 + (row % 2) * 0.5), row, row * 0, 1)
        mortar = np.where(edge < 0.050, -0.20, np.where(v < 0.12, 0.09, 0.0))
        return 0.10 * pixel + 0.16 * patch + 0.24 * course + mortar
    if kind == "wood":
        cross, along = (across, z) if vertical else (y, x)
        line = (cross * 7.5) % 1
        long_grain = noise(cross * 7, along * 0.27, cross * 0.08, 19)
        seam = np.where(line < 0.05, -0.15, 0) if motif else 0
        return 0.11 * pixel + 0.12 * patch + 0.23 * long_grain + seam
    if kind == "metal":
        u, v = a % 1, b % 1
        edge = np.minimum(np.minimum(u, 1 - u), np.minimum(v, 1 - v))
        rivet = (np.abs(u - 0.5) > 0.385) & (np.abs(v - 0.5) > 0.385) & (edge > 0.055)
        panels = np.where(edge < 0.026, -0.12, np.where(rivet, 0.15, 0)) if motif else 0
        return 0.12 * pixel + 0.13 * patch + panels
    if kind == "rubber":
        tread = ((a * 35 + np.floor(b * 11) * 0.45) % 1) > 0.77
        return 0.11 * pixel + 0.09 * patch - 0.15 * tread
    if kind in ("leaf", "wool", "skin"):
        clump = noise(x * 0.78, y * 0.88, z * 1.17, 22 if kind == "leaf" else 17)
        return 0.20 * pixel + 0.49 * clump + 0.31 * patch
    if kind == "glass":
        streak = (a * 1.4 + b * 0.6) % 1
        return 0.06 * pixel + 0.19 * np.maximum(0, 1 - abs(streak - 0.52) * 7)
    if kind == "cloth":
        weave = noise(x * 2, y * 0.5, z * 1.6, 36)
        return 0.10 * pixel + 0.16 * weave + 0.19 * patch
    if kind == "glow":
        return 0.04 * pixel + 0.11 * patch
    return 0.16 * pixel + 0.25 * patch


def remake_texture(obj, row, stage, cache):
    mesh = obj.data
    mesh.calc_loop_triangles()
    triangles = mesh.loop_triangles
    uv = mesh.uv_layers.active or mesh.uv_layers.new()
    input_uv = [tuple(uv.uv[i].vector) for i in range(len(mesh.loops))]
    sources = {i: cache[node.image.name] for i, node in texture_nodes(obj).items()}
    part = obj.name
    tint = color(row["metadata"]["parts"].get(part, NEUTRAL))
    kind = material_kind(row, part)
    motif = stage >= 2 and part in ("board", "planks")
    tile = 16 if len(triangles) > 260 else 26
    columns = math.ceil(math.sqrt(len(triangles)))
    size = 1 << math.ceil(math.log2(columns * tile))
    columns = size // tile
    atlas = np.zeros((size, size, 4), dtype=np.float32)
    atlas[:, :, 3] = 1.0
    axis = np.maximum(0.0, (np.arange(tile) - 1) / (tile - 3))
    u, v = np.meshgrid(axis, axis)
    denom = np.maximum(1.0, u + v)
    barycentric = np.stack((1 - (u + v) / denom, u / denom, v / denom), axis=-1).reshape(-1, 3)
    strength = (0.42, 0.66, 0.95, 0.76)[stage - 1]
    coordinates = {}
    for idx, face in enumerate(triangles):
        ox, oy = idx % columns * tile, idx // columns * tile
        world = [obj.matrix_world @ mesh.vertices[i].co for i in face.vertices]
        xyz = barycentric @ np.array(world)
        n = (world[1] - world[0]).cross(world[2] - world[0]).normalized()
        rgba = np.ones((tile * tile, 4), dtype=np.float32)
        source = sources.get(face.material_index)
        if source is not None:
            height, width = source.shape[:2]
            p = barycentric @ np.array([input_uv[i] for i in face.loops])
            rgba[:] = source[(p[:, 1] * height).astype(int) % height, (p[:, 0] * width).astype(int) % width]
        rgb = np.clip(rgba[:, :3] * tint / 0.737, 0, 1)
        if row["family"] == "Level kit":
            xyz[:, :2] %= 2.0
        gain = pattern(kind, xyz, n, motif)
        directional = 0.14 * n.z - 0.085 * n.x - 0.055 * n.y
        if kind not in ("glass", "glow") and row["family"] != "Level kit":
            gain += directional * (0.52 if row["family"] == "Effects" else 1)
        if row["family"] == "Pickups":
            gain += n.z * 0.36 - n.x * 0.24 + n.y * 0.15
        if kind == "wool":
            gain *= 0.40
        if kind in ("glow", "glass") or part.startswith(("band_", "ring_")):
            gain *= 0.7
        base = rgb * (1 + gain[:, None] * strength) + gain[:, None] * 0.11 * strength
        if stage == 4 and row["family"] == "Pickups":
            if part in ("liquid", "gem", "glow_orb"):
                base *= 0.79 + 0.13 * max(0, n.z)
            elif part in ("liquid_shine", "glow_orb_shine", "rim"):
                base *= 0.73
        if stage == 4 and part in ("smoke", "puff"):
            base *= 0.86
        if row["family"] == "Level kit" and kind == "stone":
            base *= (1.025, 0.998, 0.965)
        rgba[:, :3] = np.clip(base, 0, 1)
        atlas[oy:oy + tile, ox:ox + tile] = rgba.reshape(tile, tile, 4)
        for loop, (a, b) in zip(face.loops, ((1.5, 1.5), (tile - 1.5, 1.5), (1.5, tile - 1.5))):
            coordinates[loop] = ((ox + a) / size, (oy + b) / size)
    set_uvs(uv, coordinates)
    texture = image_from_pixels(f"{part} · {kind}", atlas)
    for i, node in texture_nodes(obj).items():
        material = obj.data.materials[i].copy()
        obj.data.materials[i] = material
        node = material.node_tree.nodes[node.name]
        node.image = texture
        node.interpolation = "Closest"
    return kind


def finish_mapped(obj, row, stage, cache, converted):
    # A texel-wise transform keeps seams, painted motifs and original UV density.
    kind = material_kind(row, obj.name)
    open_air = row["name"].startswith("oa_")
    if open_air:
        if obj.name == "water":
            tint, contrast, offset = (0.79, 1.05, 1.15), 0.14, -0.006
        elif "path" in obj.name:
            tint, contrast, offset = (1.10, 1.17, 1.11), 0.16, 0.006
        else:
            tint, contrast, offset = (1.067, 0.92, 0.81), 0.30, -0.023
    else:
        tint, contrast, offset = {
            "stone": ((0.96, 0.97, 0.95), 0.16, -0.012),
            "brick": ((1.11, 0.94, 0.82), 0.21, -0.015),
            "metal": ((0.93, 1.02, 1.09), 0.18, -0.035),
            "glass": ((0.52, 0.64, 0.77), 0.25, -0.011),
            "wood": ((1.09, 0.97, 0.82), 0.17, -0.018),
            "snow": ((0.91, 1.03, 1.13), 0.12, 0.006),
            "leaf": ((1.06, 1.11, 0.88), 0.10, -0.024),
            "enamel": ((1.04, 0.93, 0.91), 0.13, -0.014),
            "roof": ((1.08, 0.91, 0.80), 0.20, -0.016),
            "rubber": ((0.87, 0.90, 0.95), 0.20, -0.025),
            "glow": ((1.06, 1.01, 0.88), 0.10, 0.0),
        }.get(kind, ((1.01, 0.97, 0.91), 0.11, -0.014))
    if stage == 4:
        if open_air:
            if obj.name == "water":
                tint, contrast, offset = (0.75, 1.17, 0.88), 0.08, -0.004
            else:
                tint, contrast, offset = (0.85, 0.79, 0.73), 0.22, -0.013
        elif row["family"] == "Level kit":
            tint, contrast, offset = {
                "snow": ((0.66, 0.77, 0.83), 0.27, -0.032),
                "stone": ((0.79, 0.82, 0.84), 0.16, -0.011),
                "wood": ((0.70, 0.72, 0.75), 0.31, -0.011),
                "metal": ((0.65, 0.70, 0.77), 0.17, -0.004),
                "asphalt": ((0.89, 0.86, 0.87), 0.13, 0.013),
                "enamel": ((0.85, 0.82, 0.78), 0.11, -0.012),
            }[kind]
        elif row["family"] == "Buildings":
            if obj.name in ("windows", "glow_windows"):
                tint, contrast, offset = (0.36, 0.49, 0.58), 0.35, -0.065
            elif obj.name in ("stone", "walls"):
                tint, contrast, offset = (0.82, 0.80, 0.78), 0.31, -0.022
            elif obj.name == "trim" and row["name"] in ("b_hut_stepped", "b_pad_octagon", "b_hangar_walkin"):
                tint, contrast, offset = (0.62, 0.64, 0.68), 0.18, -0.015
        elif row["family"] == "Vehicles" and obj.name.startswith("glow_"):
            tint, contrast, offset = (0.62, 0.67, 0.71), 0.08, -0.012
        elif row["family"] == "Terrain props":
            tint, contrast, offset = {
                "leaf": ((0.84, 0.94, 0.82), 0.13, -0.015),
                "stone": ((0.90, 0.91, 0.96), 0.08, -0.010),
            }.get(kind, ((0.92, 0.94, 0.97), 0.08, -0.008))
    for index, node in texture_nodes(obj).items():
        name = node.image.name
        key = (name, tint, contrast, offset)
        if key not in converted:
            pixels = cache[name].copy()
            rgb = pixels[:, :, :3]
            value = np.mean(rgb, axis=2, keepdims=True)
            amount = (0.32, 0.62, 1.0, 1.0)[stage - 1]
            rgb *= 1 + (np.array(tint) - 1) * amount
            rgb += ((value - 0.42) * contrast + offset) * amount
            if stage == 4 and not open_air:
                # Emphasize existing paint relief on details like rivets and rough mortar.
                relief = 0.24 * (value - np.roll(value, 1, axis=0))
                relief += 0.11 * (value - np.roll(value, -1, axis=1))
                relief[[0, -1], :, :] = 0
                relief[:, [0, -1], :] = 0
                rgb += relief
            np.clip(rgb, 0, 1, out=rgb)
            converted[key] = image_from_pixels(f"{name} {kind} finish", pixels)
        material = obj.data.materials[index].copy()
        obj.data.materials[index] = material
        material.node_tree.nodes[node.name].image = converted[key]
    return kind


def fit_profile(obj, row, stage):
    family, name, part = row["family"], row["name"], obj.name
    if family in ("Level kit", "Cliffs", "Ground", "Water") or name == "sg_pad":
        return False
    matrix = obj.matrix_world
    inverse = matrix.inverted()
    coords = [matrix @ vertex.co for vertex in obj.data.vertices]
    lo = [min(point[i] for point in coords) for i in range(3)]
    hi = [max(point[i] for point in coords) for i in range(3)]
    center = Vector([(a + b) / 2 for a, b in zip(lo, hi)])
    span = max(0.0001, hi[2] - lo[2])
    strength = (0.0, 0.65, 1.0, 1.02)[stage - 1]
    if not strength:
        return False
    changed = False
    for vertex, before in zip(obj.data.vertices, coords):
        p = before.copy()
        f = (p.z - lo[2]) / span
        delta = p - center
        if family == "Buildings":
            if part in ("roof", "cap", "trim", "columns"):
                p.x += delta.x * 0.095 * strength
                p.y += delta.y * 0.085 * strength
                if part == "roof" and name.startswith("b_hut"):
                    p.z += f * span * 0.14 * strength
            elif part in ("windows", "door", "doors", "slits"):
                p.z += delta.z * 0.045 * strength
            if stage == 4 and name == "b_dome_tower" and part == "roof":
                p.z += math.sin(f * math.pi) * span * 0.13
        elif family == "Signs":
            if part == "cloth":
                if stage < 4:
                    p.z += delta.z * 0.14 * strength
                    p.y += math.sin(delta.x * 8) * 0.058 * strength
            elif part in ("post", "posts", "pole", "stand", "feet"):
                p.x += delta.x * 0.06 * strength
                p.y += delta.y * 0.10 * strength
            else:
                p.z += delta.z * 0.075 * strength
        elif family == "Hazards":
            if part in ("rim", "blade_rim", "prongs", "foot", "feet"):
                p.x += delta.x * 0.07 * strength
                p.y += delta.y * 0.07 * strength
            elif part in ("spikes", "glow_flame"):
                p.z += f * span * (0.12 + 0.045 * math.sin(p.x * 37)) * strength
            if stage == 4 and name == "hz_firepot" and part == "glow_flame":
                p.x += delta.x * 0.32
                p.y += delta.y * 0.32
                p.z -= f * span * 0.14
            if stage == 4 and name == "hz_pendulum" and part == "blade":
                p.x += delta.x * 0.14
                p.z += delta.z * 0.12
        elif family == "Vehicles":
            if part.startswith("wheel"):
                p.x += delta.x * 0.15 * strength
                p.z += f * span * 0.035 * strength
            elif part in ("bumper", "grille", "stripe", "fender"):
                p.x += delta.x * 0.11 * strength
        elif family == "Effects":
            p.x += delta.x * (0.065 + math.sin(p.z * 14) * 0.09) * strength
            p.y += delta.y * 0.09 * strength
            p.z += f * span * 0.065 * strength
        elif family == "Pickups":
            if part not in ("glass", "liquid_shine"):
                bend = (0.04 + math.sin(f * math.pi) * 0.089) * strength
                p.x += delta.x * bend
                p.y += delta.y * bend
        elif family in ("Terrain props", "Landmarks"):
            if name not in ("na_planet", "na_cliff", "oa_rock_arch") and part not in ("grass_top", "grass_side"):
                p.x += (delta.x * 0.085 + f * span * 0.105) * strength
                p.y += delta.y * (0.04 + f * 0.06) * strength
                if name == "na_rock_large":
                    p.z += f * span * 0.16 * strength
            if stage == 4 and name == "na_rock_flat":
                p.z += f * span * 0.15
        elif family == "Creatures":
            if part in ("body", "wool_cap", "head", "spines", "tail_spade"):
                p.x += delta.x * 0.12 * strength
                p.y += delta.y * 0.075 * strength
        vertex.co = inverse @ p
        changed |= (p - before).length > 0.0001
    obj.data.update()
    return changed


def fold_fabric(obj, name):
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    bmesh.ops.subdivide_edges(mesh, edges=list(mesh.edges), cuts=2, use_grid_fill=True)
    bmesh.ops.triangulate(mesh, faces=list(mesh.faces))
    mesh.to_mesh(obj.data)
    mesh.free()
    matrix = obj.matrix_world
    inverse = matrix.inverted()
    points = [matrix @ v.co for v in obj.data.vertices]
    left, right = min(v.x for v in points), max(v.x for v in points)
    assert right > left
    for vertex, point in zip(obj.data.vertices, points):
        along = (point.x - left) / (right - left)
        if name == "sg_flag":
            point.y += 0.15 * along * math.sin(along * math.tau * 1.15)
            point.z += 0.065 * along * math.cos(along * math.tau * 1.2)
        else:
            point.y += 0.055 * math.sin(along * math.pi) * math.sin(along * math.tau * 2.0)
        vertex.co = inverse @ point
    obj.data.update()


def make_variant(row, stage, work):
    started = perf_counter()
    source_meta = row["metadata"]
    asset_name = row["name"]
    name = f"{asset_name}_fit{stage}"
    source = ROOT / "assets" / row["folder"] / asset_name / f"{asset_name}.glb"
    if stage == 4 and asset_name in ("na_flowers", "na_cliff", "na_island", "na_planet"):
        seed = asset_name + "_reference"
        source = source.parent.parent / seed / f"{seed}.glb"
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.gltf(filepath=str(source))
    meshes = [obj for obj in bpy.context.scene.objects if obj.type == "MESH" and len(obj.data.polygons)]
    assert meshes and not any(poly.loop_total != 3 for obj in meshes for poly in obj.data.polygons)
    cache = {image.name: image_array(image) for image in bpy.data.images if image.size[0] and image.size[1]}
    converted = {}
    material_types = set()
    geometry = []
    trims = dict(json.loads(source.with_suffix(".json").read_text(encoding="utf-8-sig"))["parts"])
    for obj in meshes:
        if fit_profile(obj, row, stage):
            geometry.append(obj.name)
        if stage == 4 and asset_name in ("sg_flag", "sg_banner") and obj.name == "cloth":
            fold_fabric(obj, asset_name)
            geometry.append(obj.name)
        if (row["family"] in ("Buildings", "Level kit", "Hazards", "Vehicles", "Cliffs", "Ground", "Water")
                or asset_name.startswith("oa_") or asset_name == "sg_pad" or source.stem.endswith("_reference")):
            material_types.add(finish_mapped(obj, row, stage, cache, converted))
        elif texture_nodes(obj):
            material_types.add(remake_texture(obj, row, stage, cache))
            trims[obj.name] = NEUTRAL
    points = [obj.matrix_world @ vertex.co for obj in meshes for vertex in obj.data.vertices]
    bounds = [round(max(p[i] for p in points) - min(p[i] for p in points), 4) for i in (0, 2, 1)]
    folder = work / "assets" / row["folder"] / name
    folder.mkdir(parents=True, exist_ok=True)
    select(meshes, meshes[0])
    assert bpy.ops.ore_model.export_variant(filepath=str(folder / f"{name}.glb")) == {"FINISHED"}
    if stage >= 3:
        bpy.context.preferences.filepaths.save_version = 0
        bpy.ops.wm.save_as_mainfile(filepath=str(folder / f"{name}.blend"))
    result = dict(source_meta, name=name, path=f"res://assets/{row['folder']}/{name}/{name}.glb",
                  variant_of=source_meta["path"], score=0, size=bounds, parts=trims,
                  triangles=sum(len(obj.data.polygons) for obj in meshes))
    (folder / f"{name}.json").write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    return dict(stage=stage, name=name, elapsed=round(perf_counter() - started, 3),
                geometry=geometry, materials=sorted(material_types), triangles=result["triangles"],
                mesh_source=source.stem)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("catalog", type=Path)
    parser.add_argument("work", type=Path)
    parser.add_argument("--names", nargs="+")
    parser.add_argument("--redo-fourth", action="store_true")
    args = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])
    rows = json.loads(args.catalog.read_text(encoding="utf-8"))
    register()
    args.work.mkdir(parents=True, exist_ok=True)
    for row in rows:
        if args.names and row["name"] not in args.names:
            continue
        checkpoint = args.work / f"{row['name']}.json"
        if args.redo_fourth and checkpoint.is_file():
            results = json.loads(checkpoint.read_text(encoding="utf-8"))
            prior = results[-1]
            current = make_variant(row, 4, args.work)
            current["discarded_edit_seconds"] = round(prior["elapsed"] + prior.get("discarded_edit_seconds", 0), 3)
            results[-1] = current
            checkpoint.write_text(json.dumps(results), encoding="utf-8")
            print(f"Polished {row['name']} in {current['elapsed']:.2f} s", flush=True)
            continue
        if checkpoint.is_file():
            continue
        results = [make_variant(row, stage, args.work) for stage in range(1, 5)]
        checkpoint.write_text(json.dumps(results), encoding="utf-8")
        print(f"Completed {row['name']}: {sum(item['elapsed'] for item in results):.2f} s", flush=True)


if __name__ == "__main__":
    main()
