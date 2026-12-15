# Retro arcade room: black racing gaming chair with ONE red centre stripe down the back and over the seat. Seat top
# at 0.5 m; back leaning a little, wide shoulder bolsters, a narrowed neck and a headrest; padded armrests on posts;
# a gas column on a crossed foot. Ore coordinates through O() (front = +z, toward the desk), seat at the origin.
#   blender -b --factory-startup --python tools\blender\props\retro_arcade_chair.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    from mathutils import Vector
    lea = R.part('leather', '#26222c'); acc = R.part('accent', '#a02030'); met = R.part('metal', '#3a3a44')
    lean = lambda y: -.26 - (y - .5) * .16            # back's front face z at height y
    # seat cushion
    lea.box(O(-.32, .41, -.25), O(.32, .5, .25), 'seat', faces='lfrbt', top=(-.31, -.24, .31, .24))
    acc.quad([Vector(O(-.1, .506, .23)), Vector(O(.1, .506, .23)), Vector(O(.1, .506, -.22)), Vector(O(-.1, .506, -.22))], 'seat_stripe', out=(0, 0, 1))
    # back: cross-sections (y, half width, depth) lofted upward; front face at lean(y)
    secs = [(.5, .3, .13), (.8, .35, .12), (1.08, .35, .11), (1.18, .22, .1), (1.24, .21, .1), (1.47, .2, .1)]
    rings = []
    for y, hw, d in secs:
        zf = lean(y); rings.append([Vector(O(-hw, y, zf - d)), Vector(O(-hw, y, zf)), Vector(O(hw, y, zf)), Vector(O(hw, y, zf - d))])
    lea.loft(rings, 'back', caps=(False, True))
    # shoulder bolsters jutting forward at the sides
    for s in (-1, 1):
        x0, x1 = sorted((s * .3, s * .43))
        lea.box(O(x0, .52, lean(.52) - .1), O(x1, 1.14, lean(.52) + .1), 'wing', faces='lfrbt')
    # red centre stripe, 1.5 cm proud of the back's front face, seat to top
    ys = [.52, .8, 1.08, 1.18, 1.24, 1.45]
    for a, b in zip(ys, ys[1:]):
        acc.quad([Vector(O(-.085, a, lean(a) + .015)), Vector(O(.085, a, lean(a) + .015)), Vector(O(.085, b, lean(b) + .015)), Vector(O(-.085, b, lean(b) + .015))], 'stripe', out=(0, 0, 1))
    # armrests: post and pad
    for s in (-1, 1):
        x0, x1 = sorted((s * .35, s * .44))
        met.box(O(x0 + .025, .5, -.04), O(x1 - .025, .68, .03), 'post', faces='lfrb')
        lea.box(O(x0, .68, -.17), O(x1, .74, .17), 'pad', faces='lfrbt')
    # gas column and a crossed foot
    met.box(O(-.03, .06, -.03), O(.03, .41, .03), 'column', faces='lfrb')
    met.box(O(-.3, 0, -.03), O(.3, .06, .03), 'foot', faces='lfrbt')
    met.box(O(-.03, 0, -.3), O(.03, .06, .3), 'foot2', faces='lfrbt')
    placement(R)


def paint(T):
    T('leather', 'back').grad(1.08, .85)
    T('leather', 'seat').grad(1.1, .85)
    for n in ('stripe', 'seat_stripe'): T('accent', n).grad(1.1, .88)


prop('retro_arcade_chair', build, paint, tex=(128, 64), budget=(60, 220),
     describe='racing gaming chair, leaning padded back with wide shoulder bolsters, narrowed neck and headrest, one stripe down the centre of the back and seat, padded armrests on posts, gas column on a crossed foot',
     tags=['gaming chair', 'chair', 'racing chair', 'seat', 'streamer', 'arcade'], mount='floor')
