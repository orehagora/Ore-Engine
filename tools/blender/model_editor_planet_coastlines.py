"""Paint three visible continents and continuous oceans on the small globe."""

import json
import math
import sys
from pathlib import Path
from time import perf_counter

import bpy
import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register, set_uvs
from model_editor_catalogue import image_from_pixels, texture_nodes
from model_editor_chest_ironwork import LEVEL
from model_editor_cliff_grass_lip import COS
from model_editor_sheep_wool import hash_cell
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_planet/na_planet.glb"
NAME = "na_planet_coastlines"
# Longitude and latitude in degrees, centered on the review-facing meridian.
CONTINENTS = (
    ((-111, 37), (-73, 42), (-62, 35), (-52, 30), (-54, 20), (-32, 15), (-37, 4),
     (-15, -1), (-11, -10), (-22, -20), (-37, -24), (-51, -45), (-79, -52),
     (-93, -37), (-112, -28)),
    ((3, 54), (21, 67), (49, 64), (72, 56), (101, 44), (103, 24), (81, 16),
     (67, 1), (61, -10), (54, 1), (44, 16), (26, 22), (24, 30), (7, 33), (11, 43)),
    ((-13, -48), (1, -41), (14, -40), (25, -33), (33, -23), (44, -27), (49, -39),
     (63, -47), (64, -58), (48, -67), (25, -65), (5, -57)),
    ((117, 14), (128, 39), (146, 46), (159, 38), (173, 32), (170, 13), (161, 5),
     (169, -10), (151, -27), (129, -18), (121, -8)),
    ((-174, -6), (-157, -11), (-144, -22), (-137, -36), (-120, -51), (-131, -64),
     (-155, -56), (-163, -42), (-174, -32)),
    ((-54, 65), (-38, 71), (-26, 67), (-20, 60), (-30, 54), (-44, 57)),
    ((-70, -56), (-64, -58), (-60, -66), (-71, -68), (-76, -63)),
    ((44, -15), (48, -13), (51, -18), (48, -24), (45, -23)),
)


def distance_to_continent(x, y, polygon):
    inside = False
    distance = float("inf")
    for (ax, ay), (bx, by) in zip(polygon, polygon[1:] + polygon[:1]):
        dx, dy = bx - ax, by - ay
        t = min(1, max(0, ((x - ax) * dx + (y - ay) * dy) / (dx * dx + dy * dy)))
        distance = min(distance, (x - ax - dx * t) ** 2 + (y - ay - dy * t) ** 2)
        if (ay > y) != (by > y) and x < ax + dx * (y - ay) / dy:
            inside = not inside
    return math.sqrt(distance) if inside else -math.sqrt(distance)


def texel(lon, lat):
    theta, phi = math.radians(lon), math.radians(lat)
    sx, sy, sz = math.cos(phi) * math.cos(theta), math.cos(phi) * math.sin(theta), math.sin(phi)
    patch = hash_cell(math.floor(sx * 17), math.floor(sy * 19), math.floor(sz * 18)) - 0.5
    grain = hash_cell(math.floor(sx * 48), math.floor(sy * 51), math.floor(sz * 47)) - 0.5
    wave = 0.43 * math.sin(sy * 15 + sz * 13) + 0.17 * math.sin(sx * 29 - sy * 21 + sz * 17)
    coast_lon = lon + 3.1 * math.sin(phi * 17 + theta * 5) + 3 * patch
    coast_lat = lat + 2.5 * math.sin(theta * 17 - phi * 7) + 2 * grain
    coast = max(distance_to_continent(coast_lon, coast_lat, polygon) for polygon in CONTINENTS)
    if coast < 0:
        shallows = max(0, 1 + coast / 9)
        sea = max(0.0, 0.093 + 0.059 * wave + 0.102 * patch + 0.041 * grain)
        return (0.028 + 0.41 * sea, 0.064 + 0.86 * sea + shallows * 0.039,
                0.173 + 1.17 * sea + shallows * 0.031, 1)
    if coast < 1.85:
        return 0.31 + patch * 0.14, 0.273 + patch * 0.095, 0.128 + grain * 0.075, 1
    height = 0.5 * math.sin(sx * 14 - sy * 18 + sz * 15) + 0.73 * patch + 0.28 * grain
    amber = max(0, height + 0.04)
    return (0.19 + height * 0.087 + amber * 0.144, 0.296 + height * 0.177,
            0.061 + height * 0.052 + amber * 0.031, 1)


def paint_globe(globe):
    width, height = 144, 72
    pixels = np.empty((height, width, 4), dtype=np.float32)
    for row in range(height):
        lat = (row + 0.5) * 180 / height - 90
        for col in range(width):
            lon = (col + 0.5) * 360 / width - 180
            pixels[row, col] = texel(lon, lat)
    atlas = image_from_pixels("Planet · land, sand and water", pixels)
    for index, node in texture_nodes(globe).items():
        material = globe.data.materials[index].copy()
        globe.data.materials[index] = material
        node = material.node_tree.nodes[node.name]
        node.image = atlas
        node.interpolation = "Closest"
        node.extension = "REPEAT"


def spherical_uv(globe):
    mesh = globe.data
    uv = mesh.uv_layers.active or mesh.uv_layers.new()
    points = []
    for vertex in mesh.vertices:
        x, y, z = globe.matrix_world @ vertex.co
        across, depth = COS * x + 0.5 * y, 0.5 * x - COS * y
        radius = math.hypot(across, depth)
        lat = math.atan2(z - 0.5, radius)
        lon = None if radius < 1e-5 else math.atan2(across, depth) / math.tau + 0.5
        points.append((lon, lat / math.pi + 0.5))
    coordinates = {}
    for face in mesh.polygons:
        corners = [points[index] for index in face.vertices]
        longitudes = [lon for lon, _ in corners if lon is not None]
        seam = max(longitudes) - min(longitudes) > 0.5
        if seam:
            longitudes = [lon + 1 if lon < 0.5 else lon for lon in longitudes]
        pole = sum(longitudes) / len(longitudes)
        for loop, (lon, lat) in zip(face.loop_indices, corners):
            u = pole if lon is None else lon + 1 if seam and lon < 0.5 else lon
            coordinates[loop] = (u, lat)
    set_uvs(uv, coordinates)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    register()
    bpy.ops.import_scene.gltf(filepath=str(SOURCE))
    globe = bpy.data.objects["globe"]
    spherical_uv(globe)
    paint_globe(globe)
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select([globe], globe)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", score=0, variant_of=meta["path"],
                reference="res://library/refs/terrain_ref.png",
                describe="Small planet with irregular continents, narrow sand coasts and dark textured oceans")
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
