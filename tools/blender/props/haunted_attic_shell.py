# The "haunted attic" room shell: an attic under a pitched plank roof (ridge along z, a shallow left slope down to a
# knee wall, a steeper right slope), heavy rafters, a collar beam and a king post, a back gable of vertical boards with
# a tall window (chamfered top corners, cross bars) showing a full moon and bare branches, and three cobwebs.
# Drawn in Ore room coordinates through O(x, y, z); the item stands at the printed PLACE point. The floor is a box.
#   blender -b --factory-startup --python tools\blender\props\haunted_attic_shell.py
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop (grey pipeline)

X0, X1, ZB, ZF = -2.5, 3.15, -3.6, 2.45      # knee walls (x), gable and front wall (z)
XR, YR, YL, YRT = 0.5, 3.0, 0.9, 1.15       # ridge x and height, left and right eave heights
WX0, WX1, WY0, WY1 = 0.78, 1.58, 0.62, 1.78  # window opening on the gable
CAM = (0.24, 1.34, 1.55)                     # the record camera: cobweb strands face it


def roof(x): return YL + (x - X0) * (YR - YL) / (XR - X0) if x < XR else YR - (x - XR) * (YR - YRT) / (X1 - XR)


def tri(pt, pts, panel, uvs, out):
    """A polygon wound to face `out` (Ore direction), uvs given."""
    from mathutils import Vector
    P = [Vector(p) for p in pts]; o = Vector(O(*out)); n = (P[1] - P[0]).cross(P[2] - P[0])
    if n.dot(o) < 0: pts, uvs = pts[::-1], uvs[::-1]
    pt.poly(pts, panel, uvs=uvs, out=o)


def strand(pt, a, b, w, panel):
    """A thin flat strand from a to b (Ore points), turned to face the camera."""
    import numpy as np
    a, b = np.array(a, float), np.array(b, float); m = (a + b) / 2; d = b - a; c = np.array(CAM) - m
    s = np.cross(d, c); s = s / np.linalg.norm(s) * w / 2
    q = [a - s, b - s, b + s, a + s]
    tri(pt, [O(*p) for p in q], panel, [(0, 0), (1, 0), (1, 1), (0, 1)], tuple(c / np.linalg.norm(c)))


def web(pt, C, E1, E2, w=.035):
    """A corner cobweb: five strands from the corner C to the edge E1-E2, two sagging rings across them."""
    import numpy as np
    C, E1, E2 = np.array(C, float), np.array(E1, float), np.array(E2, float)
    ends = [E1 + (E2 - E1) * t for t in (0, .25, .5, .75, 1)]
    for e in ends: strand(pt, C, e, w, 'web')
    for f in (.45, .82):
        ring_ = [C + (e - C) * f for e in ends]
        for p, q in zip(ring_, ring_[1:]): strand(pt, p, q, w * .8, 'web')


def build(R):
    wood = R.part('wood', '#6a4a40'); beam = R.part('beam', '#5a3a2c'); wall = R.part('wall', '#3e2e34')
    glow = R.part('glow_window', '#6a74c0'); silk = R.part('web', '#a8a8b4')
    # ---------------- roof slopes: three strips along z each, uvs by position so the boards run on
    Ll = math.hypot(XR - X0, YR - YL); Lr = math.hypot(X1 - XR, YR - YRT); D = ZF - ZB
    wood._panel('roof_l', D, Ll, dens=.9); wood._panel('roof_r', D, Lr, dens=.9)
    zs = [ZB, -1.6, 0.4, ZF]
    for z0, z1 in zip(zs, zs[1:]):
        u0, u1 = (z0 - ZB) / D, (z1 - ZB) / D
        tri(wood, [O(X0, YL, z0), O(X0, YL, z1), O(XR, YR, z1), O(XR, YR, z0)], 'roof_l', [(u0, 0), (u1, 0), (u1, 1), (u0, 1)], (.45, -1, 0))
        tri(wood, [O(X1, YRT, z0), O(X1, YRT, z1), O(XR, YR, z1), O(XR, YR, z0)], 'roof_r', [(u0, 0), (u1, 0), (u1, 1), (u0, 1)], (-.6, -1, 0))
    # ---------------- knee walls (vertical boards)
    wood._panel('knee_l', D, YL, dens=.5); wood._panel('knee_r', D, YRT, dens=.5)
    for z0, z1 in ((ZB, -0.6), (-0.6, ZF)):
        u0, u1 = (z0 - ZB) / D, (z1 - ZB) / D
        tri(wood, [O(X0, 0, z0), O(X0, 0, z1), O(X0, YL, z1), O(X0, YL, z0)], 'knee_l', [(u0, 0), (u1, 0), (u1, 1), (u0, 1)], (1, 0, 0))
        tri(wood, [O(X1, 0, z0), O(X1, 0, z1), O(X1, YRT, z1), O(X1, YRT, z0)], 'knee_r', [(u0, 0), (u1, 0), (u1, 1), (u0, 1)], (-1, 0, 0))
    # ---------------- back gable (vertical boards) and the front wall nobody sees
    W = X1 - X0; wall._panel('gable', W, YR, dens=1.2)
    guv = lambda x, y: ((x - X0) / W, y / YR)
    for poly in ([(X0, 0), (XR, 0), (XR, YR), (X0, YL)], [(XR, 0), (X1, 0), (X1, YRT), (XR, YR)]):
        tri(wall, [O(x, y, ZB) for x, y in poly], 'gable', [guv(x, y) for x, y in poly], (0, 0, 1))
    wall._panel('front', 1, 1, dens=.1)
    for poly in ([(X0, 0), (XR, 0), (XR, YR), (X0, YL)], [(XR, 0), (X1, 0), (X1, YRT), (XR, YR)]):
        tri(wall, [O(x, y, ZF) for x, y in poly], 'front', [guv(x, y) for x, y in poly], (0, 0, -1))
    # ---------------- rafters under both slopes, the ridge beam, two collar beams, the king post
    for z in (-3.3, -2.2, -1.1, 0.0, 1.1, 2.2):
        # heavy rafters: 22 cm wide, 30 cm deep, hanging under the boards
        beam.tube([(O(X0 + .12, roof(X0 + .12) - .17, z), .11, .15), (O(XR - .12, roof(XR - .12) - .17, z), .11, .15)], 'rafter', n=4, rect=True, face=O(0, 1, 0), caps=(False, False))
        beam.tube([(O(X1 - .12, roof(X1 - .12) - .17, z), .11, .15), (O(XR + .12, roof(XR + .12) - .17, z), .11, .15)], 'rafter', n=4, rect=True, face=O(0, 1, 0), caps=(False, False))
    beam.tube([(O(XR, YR - .17, ZB + .02), .13, .15), (O(XR, YR - .17, ZF - .02), .13, .15)], 'ridge', n=4, rect=True, face=O(0, 1, 0), caps=(False, False))
    for z, y in ((ZB + .2, 2.15),):
        xl = X0 + (y - YL) * (XR - X0) / (YR - YL); xr = XR + (YR - y) * (X1 - XR) / (YR - YRT)
        beam.tube([(O(xl, y, z), .14, .12), (O(xr, y, z), .14, .12)], 'collar', n=4, rect=True, face=O(0, 0, 1), caps=(True, True))
    beam.tube([(O(.42, 0, ZB + .12), .1, .1), (O(.42, 2.03, ZB + .12), .1, .1)], 'post', n=4, rect=True, face=O(0, 0, 1), caps=(False, False))
    # ---------------- window: a glowing pane 3 cm proud of the gable, a chamfered frame and cross bars 6 cm proud
    ch = .16
    out = [(WX0, WY0), (WX1, WY0), (WX1, WY1 - ch), (WX1 - ch, WY1), (WX0 + ch, WY1), (WX0, WY1 - ch)]
    glow._panel('pane', WX1 - WX0, WY1 - WY0, dens=3)
    tri(glow, [O(x, y, ZB + .03) for x, y in out], 'pane', [((x - WX0) / (WX1 - WX0), (y - WY0) / (WY1 - WY0)) for x, y in out], (0, 0, 1))
    zf = ZB + .07
    path = [(WX0, WY0), (WX0, WY1 - ch), (WX0 + ch, WY1), (WX1 - ch, WY1), (WX1, WY1 - ch), (WX1, WY0), (WX0, WY0)]
    beam.tube([(O(x, y, zf), .05, .04) for x, y in path], 'frame', n=4, rect=True, face=O(0, 0, 1), caps=(False, False))
    xm, ym = (WX0 + WX1) / 2, 1.22
    beam.tube([(O(xm, WY0, zf - .005), .022, .03), (O(xm, WY1, zf - .005), .022, .03)], 'bar', n=4, rect=True, face=O(0, 0, 1), caps=(False, False))
    beam.tube([(O(WX0, ym, zf - .01), .022, .03), (O(WX1, ym, zf - .01), .022, .03)], 'bar', n=4, rect=True, face=O(0, 0, 1), caps=(False, False))
    beam.box(O(WX0 - .1, WY0 - .08, ZB + .14), O(WX1 + .1, WY0 - .02, ZB), 'sill', faces='lfrt')
    # ---------------- cobwebs (worked out from the reference through the record camera)
    web(silk, (-0.9, 1.85, -2.2), (-1.4, 1.6, -2.2), (-1.4, 1.25, -2.2))
    web(silk, (-0.3, 2.03, -3.36), (-0.65, 2.03, -3.36), (-0.6, 1.65, -3.36))
    web(silk, (1.6, 2.03, -3.36), (1.25, 2.0, -3.36), (1.65, 1.6, -3.36))
    placement(R)


def boards(c, n, vertical=True, seed=0):
    """Planks: n boards across the panel, each its own tone, a dark seam with a light lip, a few knots."""
    np = c.T.np; rs = np.random.RandomState(seed)
    for i in range(n):
        a, b = i / n, (i + 1) / n
        (c.rect(a, 0, b, 1, rs.uniform(.78, 1.12)) if vertical else c.rect(0, a, 1, b, rs.uniform(.78, 1.12)))
        (c.vline(a, .5, hi=1.12) if vertical else c.hline(a, .5, hi=1.12))
        if rs.rand() < .4:
            x, y = (a + b) / 2, rs.rand()
            c.dot(x, y, 1.2, .7) if vertical else c.dot(y, x, 1.2, .7)


def paint(T):
    np = T.np
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name); s = sum(map(ord, part + name))
            if part == 'wood':
                if name.startswith('roof'): boards(c, 26, True, s); c.gradx(1.0, 1.0); c.grad(.8, 1.05)   # darker up at the ridge
                else: boards(c, 22, True, s); c.grad(1.0, .8)
            elif part == 'wall':
                boards(c, 24, True, s); c.grad(.85, 1.05)
                if name == 'gable':   # moonlight round the window, darker corners
                    yy, xx = np.mgrid[0:c.h, 0:c.w]; u = xx / max(c.w - 1, 1); v = yy / max(c.h - 1, 1)
                    wu = ((WX0 + WX1) / 2 - X0) / (X1 - X0); wv = 1 - 1.2 / YR
                    c.mul(np.clip(.85 + .45 * np.exp(-(((u - wu) / .22) ** 2 + ((v - wv) / .35) ** 2)), .8, 1.3))
            elif part == 'beam':
                c.grad(1.1, .85)
                for k in range(3): c.hline((k + .5) / 3, .82)   # grain
            elif part == 'glow_window':   # night sky, clouds, the full moon top right, bare branches at the bottom
                yy, xx = np.mgrid[0:c.h, 0:c.w]; u = xx / max(c.w - 1, 1); v = yy / max(c.h - 1, 1)
                m = .38 + .16 * v
                m = np.where(((u - .64) / .24) ** 2 + ((v - .24) / .2) ** 2 < 1, 1.4, m)   # the moon disc
                m = np.where((((u - .6) / .08) ** 2 + ((v - .17) / .05) ** 2 < 1) & (m > 1.2), 1.12, m)   # a crater
                for cy, cx, rx in ((.12, .2, .25), (.42, .35, .3), (.3, .9, .2)):   # cloud bands
                    m = np.where((((u - cx) / rx) ** 2 + ((v - cy) / .05) ** 2 < 1) & (m < 1.2), .6, m)
                c.a[...] = m
                for x0, y0, pts in ((.25, 1, [(.25, .6), (.15, .48), (.3, .5), (.38, .55)]), (.75, 1, [(.72, .58), (.6, .5), (.8, .48), (.9, .55)])):
                    for dx in (0, .012, -.012):   # thick black bare branches, two reaching across the moon
                        c.line(x0 + dx, y0, pts[0][0] + dx, pts[0][1], .2)
                        for x, y in pts[1:]: c.line(pts[0][0] + dx, pts[0][1], x + dx, y, .25)
                for a in ((.5, .65, .78, .2), (.62, .6, .5, .3)): c.line(*a, .3)
            elif part == 'web':
                c.grad(1.15, .95)


prop('haunted_attic_shell', build, paint, tex=(256, 256), budget=(200, 520),
     describe='attic room shell: pitched plank roof with heavy rafters, ridge beam, collar beams and a king post, vertical board knee walls, a back gable of vertical boards with a tall window with chamfered top corners and cross bars over a moonlit pane, corner cobwebs',
     tags=['attic', 'haunted', 'roof', 'rafters', 'loft', 'room', 'shell', 'gable', 'window', 'cobweb', 'moon'], mount='floor')
