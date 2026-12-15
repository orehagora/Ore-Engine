"""Build text-free loading plates from the PC menu view and the shipped Ore robot meshes."""

from math import cos, hypot, pi, sin
from pathlib import Path

import numpy as np
import trimesh
from PIL import Image, ImageDraw


WIDTH, HEIGHT = 960, 540
OUTPUT = Path(__file__).resolve().parents[2] / "assets" / "menus" / "portal2-transitions"


def backdrop(base, glow, center):
    image = Image.new("RGB", (WIDTH, HEIGHT))
    pixels = image.load()
    for y in range(HEIGHT):
        for x in range(WIDTH):
            spread = max(0.0, 1.0 - hypot((x - center[0]) / 505, (y - center[1]) / 388))
            grain = (x * 43 + y * 59 + x * y * 17) % 7 // 2 - 2
            pixels[x, y] = tuple(max(0, min(255, int(value + light * spread + grain)))
                                 for value, light in zip(base, glow))
    return image


def solo(historical):
    # The modern iris and the older atom mark occupy the same position beside
    # native lettering. Render them on black so the fade can expose the blades.
    image = Image.new("RGB", (WIDTH, HEIGHT), (9, 10, 12))
    draw = ImageDraw.Draw(image)
    center = (371, 270)
    ink = (184, 193, 221) if historical else (172, 207, 233)
    radius = 55
    if historical:
        box = (316, 215, 426, 325)
        for blade in range(8):
            draw.pieslice(box, 45 * blade + 1, 45 * blade + 43, fill=ink)
        draw.ellipse((341, 240, 401, 300), fill=(9, 10, 12))
        for turn in (0, pi / 3, 2 * pi / 3):
            points = []
            for k in range(101):
                t = k * 2 * pi / 100
                x, y = 27 * cos(t), 10 * sin(t)
                points.append((371 + x * cos(turn) - y * sin(turn),
                               270 + x * sin(turn) + y * cos(turn)))
            draw.line(points, fill=ink, width=2)
        draw.ellipse((368, 267, 374, 273), fill=ink)
    else:
        def point(angle, r):
            return (center[0] + r * cos(angle), center[1] + r * sin(angle))
        for i in range(8):
            angle = i * pi / 4
            arc = [point(angle + t * pi / 64, radius) for t in range(16)]
            draw.polygon(arc + [point(angle + pi / 2, 26), point(angle + pi / 4, 26)], fill=ink)
        for i in range(8):
            angle = i * pi / 4
            draw.line((point(angle, radius), point(angle + pi / 4, 26)), fill=(9, 10, 12), width=4)
    return image


def launch():
    # Use the clean laser-room view in the direct PC menu reference. Its top
    # and bottom indicator strips are replaced by live Ore indicators.
    source = OUTPUT.parents[2] / "library/refs/portal_2_clean/images/originals/pc-loading.jpg"
    with Image.open(source) as frame:
        w, h = frame.size
        margin = 0.105
        crop = frame.crop((int(w * margin), int(h * margin),
                           int(w * (1 - margin)), int(h * (1 - margin))))
        return crop.convert("RGB").resize((WIDTH, HEIGHT), Image.Resampling.LANCZOS)


def robot(draw, name, anchor, scale, yaw, exploded=0, technical=False):
    path = OUTPUT.parents[2] / "assets/actors/portal2" / name / (name + ".glb")
    scene = trimesh.load(path, force="scene", process=False)
    triangles = []
    for node in scene.graph.nodes_geometry:
        matrix, mesh_id = scene.graph[node]
        mesh = scene.geometry[mesh_id]
        points = trimesh.transform_points(mesh.vertices, matrix)
        if exploded:
            # Separate the actual shell, optic stack and limb groups in depth.
            center = points.mean(axis=0)
            points += np.array([center[0] * .8, (center[1] - .85) * .16, center[2] * 2.4]) * exploded
        x, y, z = points.T
        horizontal = x * cos(yaw) + z * sin(yaw)
        depth = z * cos(yaw) - x * sin(yaw)
        projected = np.column_stack((anchor[0] + scale * horizontal,
                                     anchor[1] - scale * (y - depth * .09)))
        faces = mesh.faces
        raw = mesh.visual.material.baseColorFactor
        color = np.array(raw[:3], dtype=float)
        for face in faces:
            pts = projected[face]
            ab, ac = pts[1] - pts[0], pts[2] - pts[0]
            normal = ab[0]*ac[1] - ab[1]*ac[0]
            if normal >= 0:
                continue
            zmean = depth[face].mean()
            if technical:
                value = int(60 + min(1, -normal / 90) * 36)
                fill = (value//2, value//2, value)
                edge = (value+21, value+28, value+54)
            else:
                shade = np.clip(.66 + zmean * .4 + .14 * min(1, -normal/70), .45, 1.12)
                fill = tuple(np.clip(color * shade, 0, 255).astype(int))
                edge = None
            triangles.append((zmean, [tuple(v) for v in pts], fill, edge))
    for _, points, fill, edge in sorted(triangles, key=lambda item: item[0]):
        draw.polygon(points, fill=fill, outline=edge)


def hub():
    image = Image.new("RGB", (WIDTH, HEIGHT), (133, 133, 153))
    draw = ImageDraw.Draw(image)
    for x in range(-140, 1100, 154):
        draw.polygon([(x,295),(x+87,240),(x+110,240),(x+23,295),(x+110,350),(x+87,350)], fill=(123,124,145))
    draw.polygon([(12,540),(675,328),(920,357),(322,540)], fill=(58,63,68))
    draw.polygon([(322,540),(920,357),(915,407),(475,540)], fill=(186,188,187))
    for i in range(13):
        x, y = 22+i*53, 538-i*17
        draw.line((x,y,x+141,y+18), fill=(92,96,97),width=3)
    robot(draw,"atlas",(655,357),178,-.65)
    robot(draw,"pbody",(428,436),183,-.65)
    return image


def blueprint(stage):
    image = backdrop((28,22,54),(24,23,44),(478,266))
    draw = ImageDraw.Draw(image)
    for y in (94,172,284,396,460):
        draw.line((239,y,743,y),fill=(69,65,97))
    for x in (322,474,652):
        draw.line((x,72,x,473),fill=(61,58,89))
    angles = (0,pi/2,.95,.95)
    distances = (0,0,.72,1.5)
    robot(draw,"atlas",(480,470),202,angles[stage],distances[stage],True)
    return image


def main():
    OUTPUT.mkdir(parents=True, exist_ok=True)
    plates = {
        "solo-modern": solo(False),
        "solo-historical": solo(True),
        "menu-launch": launch(),
        "coop-hub": hub(),
    }
    for stage in range(4):
        plates[f"coop-course-{stage + 1:02}"] = blueprint(stage)
    for name, image in plates.items():
        image.save(OUTPUT / f"{name}.png", optimize=True)


if __name__ == "__main__":
    main()
