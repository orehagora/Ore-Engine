"""Author Vesper Courier with Blender in background mode.

blender --background --python tools/blender/vesper_courier.py -- [preview directory]
"""

import json
import math
import random
import struct
import sys
import zlib
from pathlib import Path

import bpy
from mathutils import Vector


ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'assets/actors/vesper_courier'
NAME = 'vesper_courier'
PALETTE = {
    'skin': 'b97b60', 'skin_light': 'c88b6d', 'skin_half': 'a96a54',
    'skin_dark': '935947', 'ear': '874b42', 'lip': '884b4b',
    'lip_line': '542e32', 'lid': '422c34', 'brow': '3b3239',
    'eye': 'd3c2a7', 'iris': '537f79', 'pupil': '222931',
    'spark': 'e8e6ce', 'mark': '527d7c', 'freckle': '9c5b4b',
    'hair': 'b4c6cb', 'hair_light': 'd8e3df', 'hair_cool': '92aeb8',
    'hair_shadow': '6b8798', 'shave': '465362', 'shave_light': '63717b',
    'teal': '236165', 'teal_light': '377c7e', 'teal_mid': '2a6b70',
    'teal_fold': '1e545a', 'teal_dark': '183a45', 'lining': '244755',
    'binding': '4f8587', 'thread': '7aaba6', 'undersuit': '243641',
    'pants': '25272c', 'pants_light': '36383e', 'pants_dark': '191b20',
    'pants_fold': '2c2e33', 'strap': '202a36',
    'strap_edge': '435668', 'slate': '536479', 'slate_light': '718597',
    'hardware': 'a2adac', 'boot': '222c36', 'boot_cuff': '303e4a',
    'toe': '394954', 'sole': '1c242d', 'midsole': '43525d',
    'cyan': '68c5c2', 'cyan_dark': '40908f', 'screen': '214650',
    'amber': 'd79757', 'glove': '343e49', 'glove_palm': '495766',
}
CELL = 16
SIZE = 128
SWATCH = {key: (index % 8 * CELL, index // 8 * CELL)
          for index, key in enumerate(PALETTE)}
OCTAGON = [(-.64, -1), (.64, -1), (1, -.64), (1, .64),
           (.64, 1), (-.64, 1), (-1, .64), (-1, -.64)]


def make_material():
    """Pack a deterministic nearest-filtered atlas so Ore can load it from the GLB."""
    rng = random.Random(143)
    pixels = bytearray(SIZE * SIZE * 3)
    for key, hex_color in PALETTE.items():
        x, y = SWATCH[key]
        rgb = bytes.fromhex(hex_color)
        woven = key.startswith(('teal', 'pants', 'strap'))
        for row in range(CELL):
            for col in range(CELL):
                wear = rng.choice((-5, -3, -1, 0, 0, 0, 2, 3, 5))
                wear -= 2 if woven and (row + col) % 4 == 0 else 0
                start = ((y + row) * SIZE + x + col) * 3
                pixels[start:start + 3] = bytes(max(0, min(255, c + wear)) for c in rgb)

    def chunk(kind, data):
        return (struct.pack('>I', len(data)) + kind + data
                + struct.pack('>I', zlib.crc32(kind + data)))

    rows = [b'\0' + pixels[row:row + SIZE * 3] for row in range(0, len(pixels), SIZE * 3)]
    encoded = (b'\x89PNG\r\n\x1a\n'
               + chunk(b'IHDR', struct.pack('>2I5B', SIZE, SIZE, 8, 2, 0, 0, 0))
               + chunk(b'IDAT', zlib.compress(b''.join(rows), 9)) + chunk(b'IEND', b''))
    atlas = bpy.data.images.new('vesper_courier_palette.png', width=SIZE, height=SIZE, alpha=False)
    atlas.source = 'FILE'
    atlas.filepath = '//vesper_courier_palette.png'
    atlas.pack(data=encoded, data_len=len(encoded))

    material = bpy.data.materials.new('Vesper Courier | dyed fabric, skin and hardware')
    material.use_nodes = True
    nodes = material.node_tree.nodes
    shader = nodes.get('Principled BSDF')
    shader.inputs['Roughness'].default_value = .87
    texture = nodes.new('ShaderNodeTexImage')
    texture.image = atlas
    texture.interpolation = 'Closest'
    texture.extension = 'EXTEND'
    texture.location = (-330, 220)
    material.node_tree.links.new(texture.outputs['Color'], shader.inputs['Base Color'])
    return material


def collection(name):
    result = bpy.data.collections.new(name)
    bpy.context.scene.collection.children.link(result)
    return result


def mesh(name, group, verts, faces, colors, *, closed=False):
    if closed:
        center = sum((Vector(v) for v in verts), Vector()) / len(verts)
        oriented = []
        for face in faces:
            first, second, third = (Vector(verts[index]) for index in face[:3])
            normal = (second - first).cross(third - first)
            oriented.append(face[::-1] if normal.dot(first - center) < 0 else face)
        faces = oriented
    data = bpy.data.meshes.new(name)
    data.from_pydata(verts, [], faces)
    data.update()
    data.materials.append(MATERIAL)
    uv = data.uv_layers.new(name='Palette atlas')
    for face, color in zip(data.polygons, colors):
        x, y = SWATCH[color]
        if face.loop_total == 3:
            coords = [(2, 13), (13, 13), (7, 2)]
        elif face.loop_total == 4:
            coords = [(2, 13), (13, 13), (13, 2), (2, 2)]
        else:
            coords = [(7.5 + 5.5 * math.cos(2 * math.pi * i / face.loop_total),
                       7.5 + 5.5 * math.sin(2 * math.pi * i / face.loop_total))
                      for i in range(face.loop_total)]
        for loop, (u, v) in zip(face.loop_indices, coords):
            uv.data[loop].uv = ((x + u + .5) / SIZE, 1 - (y + v + .5) / SIZE)
    obj = bpy.data.objects.new(name, data)
    group.objects.link(obj)
    return obj


def shell(name, group, rings, color, bands=None):
    size = len(rings[0])
    vertices = [point for ring in rings for point in ring]
    faces = []
    paints = []
    for row in range(len(rings) - 1):
        for i in range(size):
            j = (i + 1) % size
            faces.append((row * size + i, row * size + j, (row + 1) * size + j, (row + 1) * size + i))
            paints.append(bands[row][i] if bands else color)
    faces.extend([tuple(reversed(range(size))), tuple(range(len(vertices) - size, len(vertices)))])
    paints.extend([color, color])
    return mesh(name, group, vertices, faces, paints, closed=True)


def shape(name, group, layers, color, bands=None, *, outline=OCTAGON, angle=0):
    sine, cosine = math.sin(angle), math.cos(angle)
    rings = [[(x + a * w * cosine - b * d * sine, y + a * w * sine + b * d * cosine, z)
              for a, b in outline] for z, x, y, w, d in layers]
    return shell(name, group, rings, color, bands)


def limb(name, group, sections, color, bands=None, *, outline=OCTAGON):
    stations = [(Vector(point), width, depth) for point, width, depth in sections]
    rings = []
    for index, (point, width, depth) in enumerate(stations):
        start = stations[max(index - 1, 0)][0]
        end = stations[min(index + 1, len(stations) - 1)][0]
        direction = (end - start).normalized()
        axis_x = Vector((0, -1, 0)).cross(direction).normalized()
        axis_y = direction.cross(axis_x).normalized()
        rings.append([point + axis_x * a * width + axis_y * b * depth for a, b in outline])
    return shell(name, group, rings, color, bands)


def front_panel(name, group, points, color, edge, thickness=.008):
    """Beveled face outlines listed around the perimeter as seen from the front."""
    inner_x, inner_y, inner_z = (sum(axis) / len(points) for axis in zip(*points))
    return shell(name, group, [points, [(x * .88 + inner_x * .12, y - thickness,
                                       z * .88 + inner_z * .12) for x, y, z in points]],
                 color, [[edge] * len(points)])


def piping(name, group, points, width, color):
    for index, (first, second) in enumerate(zip(points, points[1:])):
        limb(f'{name} {index + 1}', group, [(first, width, width), (second, width, width)], color,
             outline=[(-1, -1), (1, -1), (1, 1), (-1, 1)])


def build_tabard_tails(group):
    # The shell follows the loaded hip at the waist and flares clear of both
    # thigh footprints. Stations run from the front split to the rear vent.
    top = [(.028, -.113, 1.014), (.110, -.113, 1.014), (.149, -.074, 1.003),
           (.165, .008, .997), (.148, .086, 1.000), (.107, .109, 1.005), (.028, .113, 1.008)]
    front = [(.046, -.145), (.140, -.152), (.188, -.127), (.206, -.037)]
    rear = [(.179, .112), (.146, .159), (.048, .154)]
    for sign in (-1, 1):
        low = .642 if sign < 0 else .697
        hip = [(x, y, .898 + abs(i - 3) * .002) for i, (x, y) in enumerate(front + rear)]
        hem = [(.067, -.147, low + .040), (.114, -.153, low),
               (.202, -.128, low + .052), (.222, -.019, low + .084),
               (.207, .107, low + .055), (.143, .177, low + .020), (.053, .169, low + .043)]
        rows = [[(sign * x - .018, y, z) for x, y, z in row] for row in (top, hip, hem)]
        paints = ['teal', 'teal_mid', 'teal_fold', 'teal_dark', 'teal_fold', 'teal']
        for row in range(2):
            for i, paint in enumerate(paints):
                front_edge = (rows[row][i], rows[row][i + 1])
                back_edge = (rows[row + 1][i + 1], rows[row + 1][i])
                panel = front_edge + back_edge
                lining = [(x - sign * .004, y * .977, z + .002) for x, y, z in panel]
                shell(f'Tabard {sign} tier {row + 1} gore {i + 1}', group,
                      [lining, panel], paint, [['lining'] * 4])
        piping(f'Tabard hem binding {sign}', group, rows[-1], .0029, 'binding')
        piping(f'Front opening binding {sign}', group, [row[0] for row in rows], .0027, 'binding')
        piping(f'Rear vent binding {sign}', group, [row[-1] for row in rows], .0023, 'teal_light')


def build_jacket(group):
    shape('Waist and undersuit', group, [(.899, -.019, .012, .148, .093),
          (1.033, -.018, .009, .134, .093), (1.183, -.011, .009, .156, .093),
          (1.315, .006, .018, .174, .09), (1.409, .002, .022, .072, .059)], 'undersuit')
    shape('Tailored storm jacket', group, [(.989, -.018, .006, .151, .102),
          (1.074, -.018, .006, .142, .105), (1.208, -.009, .012, .163, .106),
          (1.314, .006, .012, .177, .104), (1.365, .006, .018, .190, .081),
          (1.405, .001, .021, .092, .068)], 'teal', [
          ['teal_fold', 'teal_dark', 'teal_dark', 'lining', 'teal_fold', 'lining', 'teal_dark', 'teal_dark'],
          ['teal', 'teal_fold', 'teal_dark', 'teal_dark', 'teal', 'teal_dark', 'teal_dark', 'teal_fold'],
          ['teal_mid', 'teal', 'teal_fold', 'teal_dark', 'teal', 'teal_dark', 'teal_fold', 'teal_mid'],
          ['teal', 'teal_light', 'teal_mid', 'teal_fold', 'teal_mid', 'teal_fold', 'teal_mid', 'teal_light'],
          ['teal_light', 'teal_mid', 'teal', 'teal_mid', 'teal_light', 'teal_mid', 'teal', 'teal_mid']])
    build_tabard_tails(group)

    outer = [(.059, -.065, 1.399), (.075, -.037, 1.401), (.080, .013, 1.399),
             (.071, .063, 1.397), (.040, .077, 1.397), (-.040, .077, 1.397),
             (-.071, .063, 1.397), (-.079, .013, 1.401), (-.072, -.034, 1.402), (-.057, -.064, 1.401)]
    top = [(x * .94, y * .94 + .003, z + height) for (x, y, z), height in zip(
           outer, [.052, .067, .081, .085, .086, .084, .079, .073, .066, .052])]
    for index in range(len(outer) - 1):
        points = [outer[index], outer[index + 1], top[index + 1], top[index]]
        panel = [points, [(x * .94, y * .91, z) for x, y, z in points]]
        shell(f'Collar wall {index + 1}', group, panel, 'teal_dark' if index in (0, 8) else 'teal_mid',
              [['binding'] * 4])
    piping('Collar rim', group, top, .0025, 'binding')

    seam = [(-.052, -.061, 1.401), (-.041, -.095, 1.355), (-.024, -.098, 1.288),
            (-.008, -.101, 1.211), (.006, -.103, 1.074), (.007, -.102, 1.006)]
    piping('Crossed storm flap', group, seam, .0043, 'teal_dark')
    piping('Storm flap binding', group, [(x + .005, y - .001, z) for x, y, z in seam], .0020, 'binding')
    front_panel('Offset zipper pull', group, [(-.042, -.102, 1.326), (-.029, -.102, 1.331),
                (-.026, -.107, 1.303), (-.036, -.107, 1.300)], 'hardware', 'slate', .004)
    piping('Right chest pocket opening', group,
           [(.064, -.101, 1.256), (.083, -.101, 1.259), (.138, -.086, 1.244)], .004, 'teal_dark')
    for index in range(3):
        x = .084 + index * .012
        front_panel(f'Chest repair bar {index + 1}', group,
                    [(x, -.101 + index * .002, 1.261), (x + .006, -.101 + index * .002, 1.260),
                     (x + .008, -.101 + index * .002, 1.275), (x + .002, -.101 + index * .002, 1.276)],
                    'thread', 'teal_light', .0017)
    for sign in (-1, 1):
        piping(f'Shoulder binding {sign}', group,
               [(sign * .133, -.071, 1.346), (sign * .175, -.040, 1.369),
                (sign * .186, .014, 1.370), (sign * .170, .074, 1.351), (sign * .143, .090, 1.317)],
               .0033, 'teal_light')
    piping('Back shoulder yoke', group, [(-.146, .084, 1.320), (-.086, .112, 1.278),
           (.075, .114, 1.282), (.137, .092, 1.313)], .004, 'binding')


def build_belt(group):
    shape('Load belt', group, [(.952, -.018, .005, .164, .112), (.979, -.018, .006, .168, .116),
          (1.011, -.019, .007, .156, .111)], 'strap', [['strap_edge'] * 8, ['strap'] * 8])
    front_panel('Offset belt clasp', group, [(-.055, -.116, .960), (.002, -.116, .957),
                (.011, -.116, .969), (.007, -.115, .989), (-.053, -.113, .994),
                (-.061, -.114, .981)], 'slate', 'hardware', .012)
    front_panel('Recessed clasp lever', group, [(-.047, -.128, .970), (-.005, -.128, .967),
                (-.006, -.128, .982), (-.047, -.128, .985)], 'strap', 'slate_light', .002)
    for sign in (-1, 1):
        piping(f'Belt keeper {sign}', group, [(sign * .107 - .017, -.115, .951),
               (sign * .107 - .017, -.117, 1.010)], .007, 'strap_edge')
    front_panel('Survey unit retaining plate', group,
                [(.082, -.136, .864), (.167, -.114, .860), (.172, -.112, .980), (.084, -.131, .990)],
                'pants_dark', 'strap_edge', .011)
    unit = [(.088, -.150, .879), (.153, -.135, .872), (.172, -.132, .889), (.177, -.131, .957),
            (.165, -.136, .977), (.096, -.152, .987), (.082, -.157, .970), (.077, -.158, .898)]
    front_panel('Survey unit molded housing', group, unit, 'slate', 'slate_light', .019)
    front_panel('Survey unit glass bezel', group, [(.092, -.174, .915), (.158, -.155, .907),
                (.162, -.155, .956), (.098, -.172, .966)], 'screen', 'strap', .003)
    for index in range(3):
        z = .953 - index * .011
        x = .142 - index * .011
        front_panel(f'Survey display sample {index + 1}', group,
                    [(.103, -.177, z + .003), (x, -.161 - index * .003, z - .004),
                     (x, -.161 - index * .003, z - .008), (.103, -.177, z - .001)],
                    'cyan' if index == 0 else 'cyan_dark', 'screen', .0015)
    for index in range(2):
        x = .110 + index * .028
        y = -.172 + index * .008
        front_panel(f'Survey unit key {index + 1}', group,
                    [(x - .008, y, .898), (x + .009, y, .896), (x + .009, y, .908),
                     (x - .008, y, .909)], 'amber' if index == 0 else 'strap', 'strap_edge', .003)
    shape('Back utility pouch', group, [(.863, -.109, .102, .045, .035),
          (.878, -.111, .110, .052, .042), (.948, -.112, .116, .054, .043),
          (.969, -.110, .110, .050, .039)], 'pants_light')
    shape('Back utility pouch flap', group, [(.933, -.112, .129, .055, .036),
          (.966, -.110, .127, .054, .035), (.976, -.110, .121, .049, .030)], 'strap_edge')


def build_legs(group):
    shape('Trousers seat', group, [(.779, -.018, .026, .104, .081), (.841, -.018, .029, .152, .096),
          (.929, -.019, .010, .154, .104), (.960, -.018, .007, .149, .103)], 'pants')
    legs = [(-1, -.091, -.129, -.144, -.156, -.033, .011, -.056, -.085, -.16),
            (1, .067, .108, .132, .150, .045, .056, .076, .076, .19)]
    for sign, hip, thigh, knee, ankle, hip_y, thigh_y, knee_y, ankle_y, angle in legs:
        layers = [(.126, ankle, ankle_y, .049, .048), (.208, ankle - sign * .003, ankle_y + .004, .058, .052),
                  (.297, ankle - sign * .007, (ankle_y + knee_y) * .5 + .022, .066, .060),
                  (.390, knee + sign * .005, knee_y + .013, .065, .063),
                  (.481, knee, knee_y, .062, .072), (.538, knee - sign * .004, knee_y + .008, .067, .069),
                  (.650, thigh, thigh_y, .078, .073), (.755, hip + sign * .011, hip_y + .002, .082, .083),
                  (.866, hip, hip_y, .086, .094), (.907, hip, hip_y, .076, .087)]
        bands = [[['pants_fold', 'pants_light', 'pants_dark', 'pants', 'pants_fold', 'pants', 'pants_dark', 'pants_light'][i]
                  for i in range(8)] for _ in range(len(layers) - 1)]
        bands[3][0] = 'pants_light'
        bands[5][0] = 'pants'
        shape(f'Trouser leg {sign}', group, layers, 'pants', bands, angle=angle)
        piping(f'Ankle gaiter tuck {sign}', group, [(ankle - .034, ankle_y - .051, .228),
               (ankle + .024, ankle_y - .050, .209)], .003, 'pants_light')

        def profile(points):
            return [(z, ankle, ankle_y + offset, w, d) for z, offset, w, d in points]

        boot_outline = [(-.60, -1), (.60, -1), (.98, -.72), (1, .48),
                        (.69, 1), (-.72, 1), (-1, .57), (-.99, -.70)]
        shape(f'Lugged sole {sign}', group, profile([(0, -.037, .072, .118), (.013, -.039, .075, .125),
              (.030, -.041, .074, .125), (.041, -.042, .072, .122)]), 'sole',
              [['sole'] * 8, ['sole'] * 8, ['midsole'] * 8], outline=boot_outline, angle=angle)
        shape(f'Molded boot upper {sign}', group, profile([(.039, -.040, .070, .118),
              (.064, -.043, .071, .115), (.090, -.037, .066, .102), (.118, -.015, .061, .074),
              (.161, -.002, .057, .053), (.214, .003, .058, .050), (.227, .005, .055, .048)]),
              'boot', [['toe', 'toe', 'boot_cuff', 'boot', 'boot', 'boot', 'boot_cuff', 'toe'],
                       ['toe', 'toe', 'boot', 'boot', 'boot', 'boot', 'boot', 'toe'],
                       ['boot_cuff', 'boot_cuff', 'boot', 'boot', 'boot', 'boot', 'boot', 'boot_cuff'],
                       ['boot_cuff'] * 8, ['boot'] * 8, ['boot_cuff'] * 8], outline=boot_outline, angle=angle)
        for index in range(2):
            z, y = (.155 + .028 * index, ankle_y - .059 + .007 * index)
            front_panel(f'Boot strap {sign}.{index + 1}', group,
                        [(ankle - .043, y, z - .010), (ankle + .041, y, z - .005),
                         (ankle + .040, y + .003, z + .010), (ankle - .042, y + .004, z + .007)],
                        'strap_edge', 'boot', .004)
        x_out = ankle + sign * .059
        piping(f'Cyan runner piping {sign}', group, [(x_out, ankle_y - .050, .157),
               (x_out + sign * .005, ankle_y - .016, .166), (x_out, ankle_y + .036, .168)], .0032, 'cyan_dark')
        piping(f'Cyan reflective toe strip {sign}', group, [(ankle - .035, ankle_y - .152, .078),
               (ankle + .031, ankle_y - .150, .078)], .0026, 'cyan_dark')


def build_arms(group):
    for sign, stations, direction in [
        (-1, [((-.166, .012, 1.353), .051, .057), ((-.215, .012, 1.322), .056, .055),
              ((-.251, .027, 1.237), .045, .043), ((-.283, .045, 1.147), .034, .033),
              ((-.278, .012, 1.113), .041, .036), ((-.236, -.050, 1.064), .036, .032),
              ((-.182, -.113, 1.018), .026, .023)], (.65, -.55, -.42)),
        (1, [((.166, .010, 1.357), .047, .058), ((.210, .010, 1.328), .057, .054),
             ((.235, .019, 1.247), .048, .048), ((.252, .021, 1.125), .035, .035),
             ((.261, .006, 1.089), .041, .037), ((.275, -.018, 1.024), .036, .031),
             ((.278, -.027, .935), .026, .023)], (.11, -.09, -.99))]:
        bands = [['skin_light', 'skin_half', 'skin_dark', 'skin_half', 'skin', 'skin_half', 'skin', 'skin_light']
                 for _ in range(len(stations) - 1)]
        limb(f'Arm anatomy {sign}', group, stations, 'skin', bands)
        wrist = Vector(stations[-1][0])
        reach = Vector(direction).normalized()
        cross = Vector((0, -1, 0)).cross(reach).normalized() * sign
        curl = reach.cross(cross).normalized() * sign
        palm = wrist + reach * .045
        knuckles = wrist + reach * .079
        limb(f'Fingerless glove {sign}', group, [(wrist - reach * .031, .028, .025),
             (wrist + reach * .006, .027, .025), (palm, .037, .023),
             (knuckles, .032, .017)], 'glove', [
             ['strap_edge'] * 8, ['glove', 'glove', 'strap', 'glove', 'glove_palm', 'glove', 'strap', 'glove'],
             ['glove_palm', 'glove', 'glove', 'strap', 'glove', 'strap', 'glove', 'glove']])
        for index, length in enumerate((.041, .047, .044, .033)):
            base = knuckles + cross * (-.022 + .0145 * index)
            tip = base + reach * length + curl * (.008 + index * .001)
            limb(f'Finger {sign}.{index + 1}', group,
                 [(base - reach * .009, .0081, .009), (base + reach * .011, .0080, .0083),
                  (base + reach * (length * .71) + curl * .004, .0064, .0071), (tip, .0048, .005)], 'skin')
        base = palm - cross * .024
        limb(f'Thumb {sign}', group, [(base, .014, .013),
             (base - cross * .020 + reach * .012, .012, .011),
             (base - cross * .024 + reach * .033 + curl * .008, .009, .008),
             (base - cross * .020 + reach * .047 + curl * .010, .006, .006)], 'skin_half')
        if sign == -1:
            limb('Survey bracer body', group, [((-.277, .022, 1.124), .045, .039),
                 ((-.265, -.014, 1.092), .048, .042), ((-.215, -.078, 1.048), .040, .034),
                 ((-.196, -.097, 1.029), .032, .029)], 'strap', [['strap_edge'] * 8, ['slate'] * 8, ['strap_edge'] * 8])
            front_panel('Survey bracer dorsal plate', group,
                        [(-.295, -.018, 1.111), (-.269, -.031, 1.123), (-.209, -.114, 1.072),
                         (-.193, -.132, 1.031), (-.226, -.117, 1.036), (-.268, -.057, 1.074)],
                        'slate', 'slate_light', .010)
            piping('Bracer status strip', group, [(-.273, -.048, 1.100), (-.220, -.122, 1.049)], .003, 'cyan')
        else:
            limb('Right wrist wrap', group, [((.275, -.023, .983), .031, .027),
                 ((.277, -.025, .956), .030, .026)], 'teal_dark')
            piping('Wrist wrap linen stitch', group, [(.254, -.046, .977), (.291, -.048, .973)], .002, 'thread')


# Front half-sections run from the facial midline to the ear plane. Keeping
# the controls explicit lets the cheeks, eye sockets and chin share a surface.
FACE_ROWS = [
    (1.486, .036, (-.049, -.049, -.036, -.014, .008), .040),
    (1.502, .055, (-.082, -.079, -.063, -.041, .006), .057),
    (1.527, .075, (-.087, -.086, -.073, -.052, .003), .071),
    (1.554, .083, (-.094, -.088, -.076, -.056, .000), .081),
    (1.583, .095, (-.099, -.090, -.078, -.054, -.001), .085),
    (1.609, .100, (-.096, -.087, -.084, -.064, -.004), .086),
    (1.633, .100, (-.092, -.083, -.076, -.061, -.003), .085),
    (1.660, .103, (-.092, -.090, -.079, -.059, -.002), .083),
    (1.693, .101, (-.088, -.085, -.072, -.050, .000), .084),
    (1.722, .086, (-.070, -.070, -.060, -.037, .004), .074),
    (1.740, .053, (-.046, -.046, -.041, -.025, .004), .053),
]
FACE_X = (0, .24, .51, .77, 1)


def facial_depth(x, height):
    def across(section):
        _, width, depths, _ = section
        t = min(abs(x) / width, 1)
        index = next(i for i in range(1, len(FACE_X)) if t <= FACE_X[i])
        fraction = (t - FACE_X[index - 1]) / (FACE_X[index] - FACE_X[index - 1])
        return depths[index - 1] * (1 - fraction) + depths[index] * fraction

    for first, second in zip(FACE_ROWS, FACE_ROWS[1:]):
        if first[0] <= height <= second[0]:
            fraction = (height - first[0]) / (second[0] - first[0])
            return across(first) * (1 - fraction) + across(second) * fraction
    return across(FACE_ROWS[0] if height < FACE_ROWS[0][0] else FACE_ROWS[-1])


def decal(name, group, profile, paint, offset):
    points = [(x, facial_depth(x, z) - offset, z) for x, z in profile]
    # These color accents sit just above the sculpted skin. One outward face
    # avoids an artificial rim around small marks and the lower eyelids.
    winding = sum(x * z_next - x_next * z for (x, z), (x_next, z_next) in
                  zip(profile, profile[1:] + profile[:1]))
    outline = tuple(range(len(points)))
    mesh(name, group, points, [outline if winding > 0 else outline[::-1]], [paint])


def build_face(group):
    shape('Neck anatomy', group, [(1.383, .005, .018, .058, .049),
          (1.431, .001, .016, .046, .042), (1.489, 0, .012, .043, .045),
          (1.520, .004, .019, .051, .051)], 'skin', [['skin_half'] * 8, ['skin'] * 8, ['skin_half'] * 8])
    rings = []
    for z, width, depth, back in FACE_ROWS:
        right = [(width * x, y, z) for x, y in zip(FACE_X, depth)]
        rear = [(width * .91, back * .58, z), (width * .52, back * .94, z),
                (0, back, z), (-width * .52, back * .94, z), (-width * .91, back * .58, z)]
        rings.append(right + rear + [(-x, y, z) for x, y, z in right[:0:-1]])
    bands = []
    for index in range(len(rings) - 1):
        cheek = 'skin_light' if index == 4 else 'skin'
        temple = 'skin_half' if index < 7 else 'skin'
        bands.append(['skin', 'skin', cheek, temple, 'skin_dark', 'skin_half', 'skin',
                      'skin', 'skin_half', 'skin_dark', temple, cheek, 'skin', 'skin'])
    shell('Angular head and jaw', group, rings, 'skin', bands)

    for sign in (-1, 1):
        shape(f'Ear {sign}', group, [(1.564, sign * .094, -.002, .009, .012),
              (1.580, sign * .101, -.004, .014, .017), (1.610, sign * .101, .000, .016, .017),
              (1.630, sign * .097, .009, .008, .011)], 'skin_half',
              [['skin_half'] * 8, ['skin', 'skin_light', 'skin_half', 'skin_half', 'skin', 'skin_half', 'skin_half', 'skin_light'], ['skin_half'] * 8])
        fold = [(sign * (.102 + x), y, z) for x, y, z in
                [(-.005, -.020, 1.582), (.003, -.021, 1.579), (.009, -.018, 1.607), (-.004, -.019, 1.611)]]
        front_panel(f'Ear inner fold {sign}', group, fold, 'ear', 'skin_half', .0015)
    shape('Gold ear tag', group, [(1.554, -.105, -.008, .004, .004), (1.559, -.108, -.009, .008, .006),
          (1.575, -.109, -.010, .006, .006), (1.580, -.105, -.011, .003, .004)], 'amber')

    contour = [(-.020, -.088, 1.588), (-.016, -.094, 1.616), (-.010, -.091, 1.644),
               (.009, -.092, 1.646), (.015, -.093, 1.617), (.021, -.087, 1.588),
               (.012, -.093, 1.578), (-.010, -.093, 1.578)]
    nose = contour + [(0, -.112, 1.616), (.001, -.126, 1.590), (.002, -.108, 1.581),
                      (-.012, -.108, 1.586), (.014, -.109, 1.586)]
    faces = [(0, 1, 8, 11), (1, 2, 3, 8), (3, 4, 12, 8), (4, 5, 12),
             (8, 9, 11), (8, 12, 9), (9, 10, 11), (9, 12, 10), (11, 7, 0),
             (12, 5, 6), (10, 6, 7), (10, 7, 11), (12, 6, 10)]
    mesh('Sculpted brow bridge and nose', group, nose, faces,
         ['skin_half', 'skin', 'skin_light', 'skin', 'skin', 'skin_light', 'skin_half', 'skin_half',
          'skin_half', 'skin_half', 'skin_dark', 'skin_dark', 'skin_dark'], closed=True)

    for sign in (-1, 1):
        # The sclera is inset in a tapered lid with warm off-white at PS1 scale.
        shift = .0015 if sign == 1 else -.001

        def eye_outline(points):
            return [(x * sign, z + shift) for x, z in points]

        decal(f'Upper and lower eye contour {sign}', group, eye_outline(
              [(.019, 1.624), (.031, 1.639), (.052, 1.641), (.071, 1.637),
               (.080, 1.633), (.065, 1.622), (.039, 1.619)]), 'lid', .0029)
        decal(f'Inset eye sclera {sign}', group, eye_outline(
              [(.025, 1.625), (.034, 1.634), (.053, 1.636), (.072, 1.632),
               (.062, 1.624), (.043, 1.622)]), 'eye', .0043)
        decal(f'Petrol iris {sign}', group, eye_outline(
              [(.037, 1.632), (.042, 1.636), (.052, 1.635), (.054, 1.629),
               (.049, 1.622), (.041, 1.623), (.036, 1.627)]), 'iris', .0061)
        decal(f'Pupil {sign}', group, eye_outline(
              [(.040, 1.631), (.045, 1.635), (.050, 1.632), (.050, 1.627),
               (.046, 1.624), (.041, 1.626)]), 'pupil', .0075)
        decal(f'Catchlight {sign}', group, eye_outline(
              [(.040, 1.633), (.044, 1.634), (.046, 1.631), (.041, 1.630)]), 'spark', .009)
        decal(f'Confident angled brow {sign}', group, eye_outline(
              [(.019, 1.647), (.030, 1.652), (.052, 1.658), (.074, 1.655),
               (.082, 1.650), (.057, 1.652), (.030, 1.645)]), 'brow', .0020)

    decal('Upper lip shape', group, [(-.034, 1.547), (-.018, 1.552), (-.006, 1.556),
          (.002, 1.553), (.009, 1.557), (.022, 1.554), (.039, 1.553), (.019, 1.545),
          (.003, 1.545), (-.019, 1.544)], 'lip', .0025)
    decal('Lower lip edge', group, [(-.028, 1.546), (-.009, 1.544), (.015, 1.545),
          (.033, 1.551), (.020, 1.541), (.003, 1.537), (-.015, 1.539)], 'skin_light', .0036)
    piping('Closed smile line', group, [(x, facial_depth(x, z) - .004, z) for x, z in
           [(-.032, 1.548), (-.014, 1.546), (.004, 1.546), (.022, 1.548), (.037, 1.553)]], .0012, 'lip_line')

    for index, (x, z) in enumerate([(-.059, 1.596), (-.069, 1.592), (-.077, 1.596), (-.076, 1.589),
                                    (-.063, 1.588), (.057, 1.599), (.069, 1.596), (.076, 1.601), (.080, 1.594)]):
        radius = .0012 + index % 3 * .0004
        decal(f'Cheek freckle {index + 1}', group, [(x - radius, z), (x, z - radius), (x + radius, z),
              (x, z + radius)], 'freckle', .0015)
    for index in range(2):
        x, z = .073 + index * .007, 1.606 + index * .003
        decal(f'Ceramic cheek mark {index + 1}', group, [(x - .002, z), (x + .002, z + .006),
              (x + .006, z + .007), (x + .001, z - .001)], 'mark', .0021)


def build_hair(group):
    # The asymmetric rim gives a squared-off silver fringe and a short exposed temple.
    hairline = [1.681, 1.665, 1.662, 1.680, 1.695, 1.700, 1.688, 1.671,
                1.650, 1.621, 1.609, 1.606, 1.612, 1.618, 1.628, 1.644,
                1.645, 1.639, 1.623, 1.617, 1.617, 1.632, 1.645, 1.664]
    rings = []
    for band, radius, adjust_x, level in [(0, 1.005, -.002, 0), (1, 1.027, -.006, .44),
            (2, .93, -.014, .69), (3, .66, -.020, .91), (4, .29, -.011, .99)]:
        ring = []
        for i, rim in enumerate(hairline):
            angle = math.tau * i / len(hairline)
            x = math.sin(angle) * .110 * radius + adjust_x
            y = -math.cos(angle) * (.109 if math.cos(angle) > 0 else .093) * radius + .006
            dome = 1.779 - .014 * (math.sin(angle) * .5 + .5) - (band == 4) * .003
            z = rim * (1 - level) + dome * level
            ring.append((x, y, z))
        rings.append(ring)
    bands = []
    for row in range(4):
        accents = ['hair', 'hair_cool', 'hair', 'hair_light', 'hair_cool', 'hair',
                   'hair_shadow', 'hair_cool', 'hair', 'hair_light', 'hair', 'hair_cool'] * 2
        paints = [accents[(i + row * 2) % len(accents)] for i in range(len(hairline))]
        for i in range(3, 8):
            if row == 0:
                paints[i] = 'shave_light' if i % 2 == 0 else 'shave'
        bands.append(paints)
    shell('Swept undercut silhouette', group, rings, 'hair', bands)
    flares = [
        [(-.108, -.068, 1.677), (-.077, -.099, 1.726), (-.014, -.080, 1.760),
         (.063, -.053, 1.731), (.034, -.077, 1.732), (-.024, -.102, 1.716), (-.073, -.106, 1.674)],
        [(-.084, -.107, 1.669), (-.035, -.112, 1.711), (.012, -.097, 1.738),
         (.059, -.072, 1.726), (.032, -.091, 1.716), (-.013, -.116, 1.696), (-.061, -.115, 1.668)],
        [(-.066, -.114, 1.669), (-.024, -.117, 1.697), (.022, -.100, 1.712),
         (.060, -.077, 1.712), (.040, -.098, 1.695), (.006, -.114, 1.677), (-.027, -.117, 1.674)],
    ]
    for index, points in enumerate(flares):
        front_panel(f'Swept fringe lock {index + 1}', group, points,
                    ('hair', 'hair_light', 'hair_cool')[index], 'hair_shadow', .008)

    # A low folded knot sits across the back of the crown. The visible cuff
    # pinches the gathered base and divides it from the swept undercut.
    def knot_ring(y, x, z, width, height):
        return [(x + a * width, y + a * .009, z + b * height + a * .007)
                for a, b in OCTAGON]

    shell('Dark metallic bun cuff', group,
          [knot_ring(.072, -.017, 1.741, .027, .022),
           knot_ring(.107, -.019, 1.744, .034, .028),
           knot_ring(.121, -.021, 1.746, .030, .025)], 'strap',
          [['slate'] * 8, ['slate_light', 'slate', 'strap', 'strap', 'slate', 'slate', 'strap', 'strap']])
    shape('Low folded silver bun', group,
          [(1.728, -.016, .122, .027, .023), (1.739, -.021, .127, .044, .030),
           (1.759, -.020, .125, .046, .033), (1.777, -.022, .121, .035, .026),
           (1.788, -.031, .115, .019, .017)], 'hair',
          [['hair_shadow'] * 8, ['hair_cool', 'hair', 'hair_shadow', 'hair_cool', 'hair_shadow', 'hair_cool', 'hair', 'hair_cool'],
           ['hair', 'hair_cool', 'hair', 'hair_cool', 'hair', 'hair_light', 'hair', 'hair_cool'],
           ['hair_light', 'hair', 'hair_cool', 'hair', 'hair_light', 'hair', 'hair_light', 'hair']])
    for index, path in enumerate([
        [(-.057, .118, 1.745), (-.052, .145, 1.766), (-.029, .151, 1.773), (.001, .138, 1.767)],
        [(-.034, .105, 1.781), (-.018, .129, 1.784), (.005, .144, 1.770), (.020, .142, 1.751)],
    ]):
        limb(f'Silver bun fold {index + 1}', group,
             [(point, width, width * .58) for point, width in zip(path, (.007, .011, .009, .004))],
             'hair_light' if index == 1 else 'hair_cool')

    braid_path = [(-.086, .029, 1.642), (-.105, .019, 1.604), (-.113, .001, 1.566),
                  (-.109, -.020, 1.529), (-.096, -.036, 1.492)]
    for index, (first, second) in enumerate(zip(braid_path, braid_path[1:])):
        first, second = Vector(first), Vector(second)
        half = (first + second) * .5
        width = .021 - index * .0023
        for side in (-1, 1):
            start = first + Vector((side * width * .40, side * .003, .005))
            middle = half + Vector((side * width * .45, -.004, .003))
            end = second + Vector((-side * width * .43, -side * .002, -.003))
            limb(f'Braid crossing {index + 1}.{side}', group,
                 [(start, width * .55, width * .45), (middle, width * .73, width * .59),
                  (end, width * .52, width * .47)], 'hair_cool' if side == 1 else 'hair',
                 [['hair_light', 'hair', 'hair_cool', 'hair_shadow', 'hair_shadow', 'hair_cool', 'hair_cool', 'hair'],
                  ['hair', 'hair_cool', 'hair_shadow', 'hair_cool', 'hair_shadow', 'hair_cool', 'hair_cool', 'hair']])
    limb('Braid tail wrap', group, [((-.102, -.029, 1.512), .014, .012),
         ((-.098, -.033, 1.500), .013, .011)], 'teal_dark')
    limb('Braid wrap copper keeper', group, [((-.101, -.030, 1.508), .0144, .0128),
         ((-.100, -.032, 1.504), .0140, .0125)], 'amber')


def save_asset(groups):
    OUT.mkdir(parents=True, exist_ok=True)
    bpy.context.preferences.filepaths.save_version = 0
    bpy.context.scene.unit_settings.system = 'METRIC'
    bpy.context.scene['Asset'] = 'Vesper Courier / original Ore character'
    bpy.context.scene['Coordinate axes'] = 'Blender -Y facing, Z up; GLB +Z facing, Y up'
    bpy.context.scene['Pose'] = 'Static asymmetrical survey idle, rear foot taking weight'
    for screen in bpy.data.screens:
        for area in screen.areas:
            if area.type == 'VIEW_3D':
                area.spaces.active.shading.type = 'MATERIAL'
                area.spaces.active.region_3d.view_distance = 2.9
                area.spaces.active.region_3d.view_location = (0, 0, .89)
                area.spaces.active.region_3d.view_rotation = Vector((-.34, 3, -.12)).to_track_quat('-Z', 'Y')
    bpy.ops.wm.save_as_mainfile(filepath=str(OUT / f'{NAME}.blend'), compress=True)

    names = []
    triangles = 0
    height = 0
    for group in groups:
        pieces = list(group.objects)
        bpy.ops.object.select_all(action='DESELECT')
        for piece in pieces:
            piece.select_set(True)
        bpy.context.view_layer.objects.active = pieces[0]
        bpy.ops.object.join()
        obj = bpy.context.object
        obj.name = group.name
        obj.data.name = group.name
        obj.data.calc_loop_triangles()
        triangles += len(obj.data.loop_triangles)
        height = max(height, max(vertex.co.z for vertex in obj.data.vertices))
        names.append(group.name)
    bpy.ops.export_scene.gltf(filepath=str(OUT / f'{NAME}.glb'), export_format='GLB',
                             export_yup=True, export_animations=False, export_extras=False,
                             export_cameras=False, export_lights=False)

    sidecar = {
        'name': NAME, 'kind': 'actor',
        'path': f'res://assets/actors/{NAME}/{NAME}.glb',
        'describe': 'Vesper Courier, silver bun and undercut, teal split tabard, charcoal utility trousers.',
        'made_for': 'Ore', 'asset_id': NAME, 'triangles': triangles,
        'source': 'tools/blender/vesper_courier.py', 'provenance': 'Original geometry and embedded palette authored from the Ore text brief.',
        'source_blend': f'assets/actors/{NAME}/{NAME}.blend', 'texture_size_px': [SIZE, SIZE],
        'parts': {name: '#bcbcbc' for name in names},
        'height': round(height, 2), 'forward': '+Z', 'origin': 'feet', 'rig': 'static',
        'tags': ['human', 'courier', 'survey', 'science-fiction', 'teal'],
    }
    (OUT / f'{NAME}.json').write_text(json.dumps(sidecar, indent=2) + '\n', encoding='utf-8')


def preview(directory):
    directory = directory.resolve()
    directory.mkdir(parents=True, exist_ok=True)
    scene = bpy.context.scene
    scene.render.engine = 'BLENDER_EEVEE'
    scene.render.image_settings.file_format = 'PNG'
    scene.render.resolution_percentage = 100
    scene.render.film_transparent = False
    scene.world = bpy.data.worlds.new('Preview world')
    scene.world.color = (.21, .23, .28)
    scene.view_settings.view_transform = 'AgX'

    def area(name, position, power, size, color):
        data = bpy.data.lights.new(name, 'AREA')
        data.energy = power
        data.shape = 'DISK'
        data.size = size
        data.color = color
        obj = bpy.data.objects.new(name, data)
        scene.collection.objects.link(obj)
        obj.location = position
        obj.rotation_euler = (Vector((0, 0, .93)) - obj.location).to_track_quat('-Z', 'Y').to_euler()

    area('Key softbox', (-2.8, -4, 4.2), 460, 3.3, (1, .82, .72))
    area('Front fill', (2.8, -3.2, 2.23), 230, 3, (.72, .86, 1))
    area('Rear rim', (2, 2.4, 3.1), 390, 2.5, (.80, .91, 1))
    studio = bpy.data.materials.new('Preview floor')
    studio.diffuse_color = (.077, .086, .102, 1)
    bpy.ops.mesh.primitive_plane_add(size=200, location=(0, 0, -.001))
    bpy.context.object.data.materials.append(studio)
    data = bpy.data.cameras.new('Preview camera')
    data.type = 'ORTHO'
    camera = bpy.data.objects.new(data.name, data)
    scene.collection.objects.link(camera)
    scene.camera = camera
    for name, pos, target, scale, size in [
        ('front', (0, -4, .98), (0, 0, .89), 2.04, (620, 760)),
        ('three_quarter', (-2.65, -4, 1.22), (0, 0, .90), 2.05, (620, 760)),
        ('rear', (2.2, 4, 1.16), (0, 0, .90), 2.07, (620, 760)),
        ('face', (-1, -3.3, 1.69), (0, -.010, 1.597), .48, (620, 620)),
    ]:
        camera.location = pos
        camera.rotation_euler = (Vector(target) - camera.location).to_track_quat('-Z', 'Y').to_euler()
        data.ortho_scale = scale
        scene.render.resolution_x, scene.render.resolution_y = size
        scene.render.filepath = str(directory / f'{name}.png')
        bpy.ops.render.render(write_still=True)


if __name__ == '__main__':
    bpy.ops.wm.read_factory_settings(use_empty=True)
    MATERIAL = make_material()
    builders = [('Storm tabard', build_jacket), ('Survey equipment', build_belt),
                ('Utility trousers and boots', build_legs), ('Posed arms and bracer', build_arms),
                ('Head and facial features', build_face), ('Silver bun and undercut', build_hair)]
    groups = []
    for group_name, builder in builders:
        parts = collection(group_name)
        builder(parts)
        groups.append(parts)
    save_asset(groups)
    if '--' in sys.argv and len(sys.argv) > sys.argv.index('--') + 1:
        preview(Path(sys.argv[sys.argv.index('--') + 1]))
