# Neon cyberpunk apartment chair: a black racing-style gaming chair. Five-star foot and gas column, a seat cushion with
# raised pink side bolsters, a tall back that is wide at the shoulders (pink wings down both outer edges), pinched at the
# waist and narrowing to a headrest, a lumbar and a head pillow, T-shaped arm rests with light pads on posts. Seat top at 0.5 m, top
# 1.37 m, 0.68 m across the wings (fitted to the webcam picture). Blender coordinates, front = -Y.
#   blender -b --factory-startup --python tools\blender\props\neon_cyberpunk_apartment_chair.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *

# back profile: (height, half width); the back leans 12 cm back over its height
PROF = [(.5, .25), (.72, .22), (.98, .31), (1.14, .27), (1.24, .16), (1.37, .15)]


def yb(z): return .2 + (z - .5) * .14   # front face of the back at height z


def build(R):
    lea = R.part('leather', '#1c1a20'); acc = R.part('accent', '#d02a70'); met = R.part('metal', '#3a3a40'); whl = R.part('wheel', '#141418'); pad = R.part('pad', '#8a8490')
    for p in R.pts.values(): p.xf = lambda v: Vector((v[0] * 1.1, v[1], v[2]))   # 10% wider than first built (judge)
    star_base(met, whl, r=.32, top=.42)
    lea.box((-.23, -.26, .42), (.23, .2, .5), 'seat', faces='lfrbt')
    for s in (-1, 1):  # pink seat bolsters, raised over the cushion edges
        acc.box((s * .16, -.27, .44), (s * .245, .2, .56), 'bolster', faces='lfrbt')   # box() sorts its corners
    # back shell: rings along the profile, 13 cm thick
    lea.loft([rect(-w, yb(z), w, yb(z) + .13, z) for z, w in PROF], 'back', caps=(False, 'top'))
    # pink wings down both outer edges, 3 cm proud of the front face
    for s in (-1, 1):
        rings = []
        for z, w in PROF[:4]:
            a, b = sorted((s * (w - .085), s * (w + .012)))
            rings.append(rect(a, yb(z) - .03, b, yb(z) + .1, z))
        acc.loft(rings, 'wing', caps=('wing_c', 'wing_c'))
    # pillows: lumbar and head, proud of the black centre
    lea.box((-.15, yb(.62) - .06, .58), (.15, yb(.62), .74), 'pillow', faces='lfrt')
    lea.box((-.12, yb(1.2) - .05, 1.14), (.12, yb(1.2), 1.27), 'pillow', faces='lfrt')
    # arm rests: posts from under the seat sides, flat pads on top
    for s in (-1, 1):
        met.box((s * .3 - .025, -.02, .44), (s * .3 + .025, .06, .74), 'post', faces='lfrb')
        pad.box((s * .3 - .05, -.2, .74), (s * .3 + .05, .12, .79), 'pad', faces='lfrbt')
        met.box((s * .23, -.02, .44), (s * .28, .06, .47), 'bracket', faces='fbt')


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'leather':
                c.grad(1.1, .85)
                if name == 'back': c.col(1).vline(.5, .8, .1, .9)   # stitched centre seam
            elif part == 'accent': c.grad(1.12, .84)
            else: c.grad(1.1, .85)


prop('neon_cyberpunk_apartment_chair', build, paint, tex=(128, 128), budget=(120, 340),
     describe='racing-style gaming chair, five-star foot, seat with raised side bolsters, tall back wide at the shoulder wings, pinched waist, headrest top, lumbar and head pillows, T-shaped arm rests on posts',
     tags=['gaming chair', 'chair', 'racing chair', 'seat', 'streamer', 'apartment', 'cyberpunk'])
