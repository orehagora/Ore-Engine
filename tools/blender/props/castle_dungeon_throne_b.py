import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *

X = .37
PW = .13
PY = .245
TOP = 1.38
AX0, AX1 = .37, .53
LX = .46
LY = -.30

TOWER = [
    ('tower', [(-.08, .0), (.08, .0), (.08, .2), (-.08, .2)]),
    ('crown', [(-.1, .2), (.1, .2), (.1, .235), (-.1, .235)]),
    ('crown', [(-.1, .235), (-.055, .235), (-.055, .29), (-.1, .29)]),
    ('crown', [(-.0225, .235), (.0225, .235), (.0225, .29), (-.0225, .29)]),
    ('crown', [(.055, .235), (.1, .235), (.1, .29), (.055, .29)]),
    ('crown', [(-.12, -.035), (.12, -.035), (.12, .0), (-.12, .0)]),
]


def arch_z(x, lo, rise, half):
    return lo + rise * (1 - (x / half) ** 2)


def build(R):
    w = R.part('wood', '#6e4424')
    for k, s in enumerate((-1, 1)):
        beam(w, (s * X, PY, 0), (s * X, PY, TOP), PW, PW, 'post', 31 + k, stations=2, corners=4, caps=(False, False))
        x0, x1, y0, y1 = s * X - .07, s * X + .07, PY - .07, PY + .07
        x2, x3, y2, y3 = s * X - .058, s * X + .058, PY - .058, PY + .058
        w.loft([rect(x0, y0, x1, y1, TOP), rect(x0, y0, x1, y1, TOP + .05), rect(x2, y2, x3, y3, TOP + .05), [Vector((s * X, PY, TOP + .23))]], 'finial', caps=(True, False))
        beam(w, (s * LX, LY, 0), (s * LX, LY, .64), .12, .12, 'leg', 41 + k, stations=2, corners=4, caps=(False, False))
        a0, a1 = sorted((s * AX0, s * AX1))
        w.loft([[Vector((a0, -.40, .632)), Vector((a0, -.40, .716)), Vector((a1, -.40, .716)), Vector((a1, -.40, .632))],
                [Vector((a0, PY, .645)), Vector((a0, PY, .705)), Vector((a1, PY, .705)), Vector((a1, PY, .645))]], 'arm', caps=(True, False))
    w.loft([rect(-.40, -.30, .40, .20, .26), rect(-.40, -.30, .40, .20, .40)], 'apron', caps=(False, False), skip=(3,))
    half = X - PW / 2 + .004
    xs = [-half, -half * .5, 0, half * .5, half]
    rings = []
    for x in xs:
        zb = arch_z(x, 1.275, .045, half)
        rings.append([Vector((x, .28, zb)), Vector((x, .195, zb)), Vector((x, .195, zb + .085)), Vector((x, .28, zb + .085))])
    w.loft(rings, 'rail', caps=(False, False), skip=(0,))

    c = R.part('cushion', '#7e1a20')
    sec = pillow(.56, .14)
    c.loft([contour((x, -.03, .45), [(a * k, b * k) for a, b in sec], 'x') for x, k in ((-.37, .86), (-.35, 1), (.35, 1), (.37, .86))], 'seat')
    pad = [(-.27, .50), (.27, .50), (.27, 1.245), (.14, 1.275), (0, 1.285), (-.14, 1.275), (-.27, 1.245)]
    slab(c, pad, .205, .25, 'back')

    g = R.part('gold', '#b8862e')
    rim = [(-.30, .48), (.30, .48), (.30, 1.27), (.15, 1.305), (0, 1.315), (-.15, 1.305), (-.30, 1.27)]
    slab(g, rim, .215, .265, 'rim', caps=(True, False))
    for name, pts in TOWER:
        g.poly([Vector((x * 1.25, .19, .80 + z * 1.25)) for x, z in pts], name, out=(0, -1, 0))
    lo = [min(v[i] for pt in R.pts.values() for v in pt.p.verts) for i in range(3)]
    hi = [max(v[i] for pt in R.pts.values() for v in pt.p.verts) for i in range(3)]
    print('BOUNDS', [round(v, 4) for v in lo], [round(v, 4) for v in hi], flush=True)


def paint(T):
    for n in ('post', 'leg', 'arm', 'apron', 'finial', 'rail'):
        if T.has('wood', n):
            p = T('wood', n)
            for x in (.2, .45, .7, .9): p.vline(x, .82)
    if T.has('wood', 'rail'): T('wood', 'rail').hline(.15, 1.15).hline(.85, .7)
    for n in ('seat', 'back'):
        q = T('cushion', n); q.mat('fabric', seed=5 + len(n), level=1.0); q.grad(1.08, .86)
    T('cushion', 'back').frame(.04, .03, .96, .97, m=.8, hi=1.05)
    T('gold', 'tower').rect(.36, .55, .64, 1, .4).rect(.2, .2, .32, .38, .55).rect(.68, .2, .8, .38, .55)
    T('gold', 'rim').grad(1.1, .9)


prop('castle_dungeon_throne_b', build, paint, tex=(128, 128), budget=(120, 350),
     describe='broad wooden throne, thick square back posts with pyramid finials on collars, tall padded back panel inside a border under a gently arched top rail, a tower device on the back, wide flat arms reaching forward on square front legs, boxed seat with a thick cushion',
     tags=['chair', 'throne', 'wooden chair', 'castle', 'dungeon', 'medieval', 'royal', 'seat', 'streamer', 'desk'])
made_for('castle_dungeon_throne_b', 'castle dungeon streaming room')
