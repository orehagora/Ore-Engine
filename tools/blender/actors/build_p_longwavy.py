# p_longwavy: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled), 26 Nov 2026.
# LONG WAVY HAIR TO THE WAIST: a full shell with a slightly off-centre parting, swept back off the forehead with
# volume on top and at the cheeks, cut at the jaw; then thick wavy locks: two on each side falling IN FRONT of the
# shoulders down the chest to the waist (each zig-zags left and right every ~8 cm, so the outline waves), and a broad
# wavy back mass behind the shoulders down to the waist. The locks hug in under the jaw and spread over the shoulders.
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, tube, finish
from mathutils import Vector

K = donor('p_longwavy', woman=True)
HAIR = '#5a3a22'
# try 2 (judge 78: "a thin cap far back, a tall bare forehead under a hard arched edge"): a LOW hairline with volume
# rising straight from it, a side parting with the mass swept up and over to her right, and a thick swept lock
# framing that side of the face
K.hair(front=.7, side=.14, back=.1, fringe=.14, side_len=.08, back_len=.06, flare=.14, clump=2, jitter=.4,
       thick=.22, lift=.12, sweep=-.6, show_brows=True, seed=4, color=HAIR)
P = Vector(K.hair_point(22, .95, -.01))  # the parting, off to her left
tube(K, 'hair_sweep', [(tuple(P), .03, .026), (tuple(Vector(K.hair_point(-20, .84, .008))), .04, .03),
                       (tuple(Vector(K.hair_point(-52, .7, .014))), .04, .03), (tuple(Vector(K.hair_point(-76, .5, .02))), .036, .028),
                       (tuple(Vector(K.hair_point(-84, .3, .02))), .028, .022), (tuple(Vector(K.hair_point(-80, .12, .0))), 0, 0)], n=5)

def wavy(name, root, pts, r, amp, phase=0.0, n=5):
    """A lock from root through pts (world points, root first); every ring after the root is pushed sideways by
    +-amp alternately (a wave), the radius (half width, half depth) tapering to a blunt end."""
    path = [(tuple(root), r[0] * .8, r[1] * .8)]
    for i, p in enumerate(pts):
        t = (i + 1) / len(pts)
        s = amp * math.sin((i + phase) * math.pi / 1.0 + math.pi / 2) * min(1, i / 1.5)
        w = 1.0 - .45 * t ** 2
        path.append((tuple(Vector(p) + Vector((s, 0, 0))), r[0] * w, r[1] * w))
    path.append((tuple(Vector(pts[-1]) + Vector((0, 0, -.05))), 0, 0))
    return tube(K, name, path, n=n)


for sx, side in ((1, 'L'), (-1, 'R')):
    # outer front lock: from the side of the head over the front of the shoulder, down the chest to the waist
    R = Vector(K.hair_point(82 * sx, .32, -.02))
    wavy('hair_front_%s1' % side, R, [(sx * .125, -.07, 1.47), (sx * .145, -.135, 1.39), (sx * .15, -.172, 1.3),
                                      (sx * .145, -.18, 1.2), (sx * .138, -.172, 1.08), (sx * .13, -.158, .96)],
         (.052, .03), .018 * sx, phase=0)
    # inner front lock: from the cheek, closer in, down to the chest, a little shorter, waving the other way
    R = Vector(K.hair_point(62 * sx, .3, -.02))
    wavy('hair_front_%s2' % side, R, [(sx * .09, -.095, 1.45), (sx * .1, -.155, 1.37), (sx * .1, -.183, 1.28),
                                      (sx * .098, -.19, 1.17), (sx * .094, -.18, 1.04)],
         (.046, .027), .018 * sx, phase=0)
    # middle lock between them, so no body shows between the hair and the shoulder
    R = Vector(K.hair_point(72 * sx, .31, -.02))
    wavy('hair_front_%s3' % side, R, [(sx * .108, -.085, 1.46), (sx * .122, -.148, 1.38), (sx * .125, -.18, 1.29),
                                      (sx * .122, -.188, 1.18), (sx * .116, -.178, 1.06), (sx * .11, -.165, .98)],
         (.048, .028), .018 * sx, phase=0)
# the back mass: wide behind the shoulders, waving, down to the waist
B = Vector(K.hair_point(180, .3, -.02))
path = [(tuple(B + Vector((0, -.015, .04))), .1, .05)]
for i, (z, y, w) in enumerate(((1.47, .07, .13), (1.38, .13, .17), (1.28, .155, .175), (1.18, .16, .17), (1.08, .155, .16), (.98, .15, .14))):
    path.append(((.014 * (1 if i % 2 else -1), y, z), w, .04))
path.append(((0, .14, .92), 0, 0))
tube(K, 'hair_back', path, n=6)
finish(K)
