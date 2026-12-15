# The "submarine control room" shell: a cramped riveted steel hull, an arch in section (straight walls to 0.9 m, then a
# low curved ceiling to 2.25 m), three arched ribs, a bundle of pipes along the upper left and two along the upper
# right with red clamp bands, two vertical pipes up the back bulkhead, and a caged lamp hanging from the crown.
# The flat back bulkhead and the grating floor are textured box items in the record. Drawn in Ore room coordinates
# through O(x, y, z); the item stands at the printed PLACE point.
#   blender -b --factory-startup --python tools\blender\props\submarine_control_room_shell.py
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop

XL, XR, CX, A, Y0, B = -2.3, 2.9, 0.3, 2.6, 0.9, 1.35   # hull section: walls at XL / XR up to Y0, half-ellipse (A, B) above
ZS = [2.5, 1.0, -0.7, -1.8, -2.75]                          # hull segments along z (ribs at the last three)
ANG = [180, 135, 90, 45, 0]


def sec(inset=0.0):
    """Section points left floor -> right floor, pushed `inset` metres in toward the middle."""
    pts = [(XL, 0.0)] + [(CX + A * math.cos(math.radians(a)), Y0 + B * math.sin(math.radians(a))) for a in ANG] + [(XR, 0.0)]
    out = []
    for i, (x, y) in enumerate(pts):
        if i in (0, len(pts) - 1): nx, ny = (1 if x < CX else -1), 0.0                  # floor ends: straight in
        elif i in (1, len(pts) - 2): nx, ny = (1 if x < CX else -1), -0.0
        else:
            a = math.radians(ANG[i - 1]); nx, ny = -math.cos(a) * B, -math.sin(a) * A; L = math.hypot(nx, ny); nx, ny = nx / L, ny / L
        out.append((x + nx * inset, y + ny * inset))
    return out


def build(R):
    hull = R.part('hull', '#646c5e', mat='metal'); rib = R.part('rib', '#5e6658', mat='metal')
    pipe = R.part('pipe', '#7e7660', mat='metal'); band = R.part('band', '#7a2a22', mat='metal')
    cage = R.part('cage', '#3e403a', mat='metal'); lamp = R.part('glow_lamp', '#ffd890')
    S = sec()
    # ---------------- hull plates: one riveted plate picture per quad
    hull._panel('hull', 1.3, 1.0)
    for zi in range(len(ZS) - 1):
        za, zb = ZS[zi], ZS[zi + 1]
        for i in range(len(S) - 1):
            (xa, ya), (xb, yb) = S[i], S[i + 1]; mx, my = (xa + xb) / 2, (ya + yb) / 2
            hull.poly([O(xa, ya, za), O(xb, yb, za), O(xb, yb, zb), O(xa, ya, zb)], 'hull', uvs=[(0, 0), (0, 1), (1, 1), (1, 0)],
                      out=O(CX - mx, 1.0 - my, 0))
    # ---------------- ribs: square bars following the section, 8 cm in from the plates
    for z in ZS[2:]:
        zr = z + 0.07 if z == ZS[-1] else z
        rib.tube([(O(x, y, zr), .07, .06) for x, y in sec(.075)], 'rib', n=4, rect=True, face=O(0, 0, 1), caps=(False, False))
    # ---------------- pipes along z: four on the upper left chord, two on the upper right
    (lx0, ly0), (lx1, ly1) = S[1], S[2]; (rx0, ry0), (rx1, ry1) = S[4], S[5]
    def along(x0, y0, x1, y1, t, r):
        x, y = x0 + (x1 - x0) * t, y0 + (y1 - y0) * t; nx, ny = CX - x, 1.0 - y; L = math.hypot(nx, ny)
        return x + nx / L * (r + .17), y + ny / L * (r + .17)
    runs = [(lx0, ly0, lx1, ly1, t, .08) for t in (.3, .52, .74)] + [(rx0, ry0, rx1, ry1, t, .06) for t in (.3, .55)]
    for k, (x0, y0, x1, y1, t, r) in enumerate(runs):
        x, y = along(x0, y0, x1, y1, t, r)
        pipe.tube([(O(x, y, ZS[0]), r, r), (O(x, y, ZS[-1] + .01), r, r)], 'pipe', n=6, caps=(False, False))
        if k < 3:   # red clamp bands, two per pipe
            for zc in (0.3, -1.25):
                band.tube([(O(x, y, zc + .07), r + .025, r + .025), (O(x, y, zc - .07), r + .025, r + .025)], 'band', n=4, caps=(False, False))
    # two vertical pipes up the back bulkhead, left of the door
    for x, r in ((-0.05, .055), (0.22, .045)):
        pipe.tube([(O(x, 0, -2.66), r, r), (O(x, 2.12, -2.66), r, r)], 'vpipe', n=6, caps=(False, False))
    # ---------------- caged lamp from the crown
    lx, lz, top = 0.66, -2.5, 2.37   # the lamp below is drawn at twice size: k = 2 on every size, hanging from the crown
    K = 2.0; top = 2.19
    cage.tube([(O(lx, top, lz), .05 * K, .05 * K), (O(lx, top - .03 * K, lz), .05 * K, .05 * K), (O(lx, top - .05 * K, lz), .1 * K, .1 * K), (O(lx, top - .08 * K, lz), .1 * K, .1 * K)], 'cap', n=6, caps=(False, True))
    lamp.tube([(O(lx, top - .08 * K, lz), .075 * K, .075 * K), (O(lx, top - .18 * K, lz), .085 * K, .085 * K), (O(lx, top - .26 * K, lz), .06 * K, .06 * K), (O(lx, top - .28 * K, lz), 0, 0)], 'bulb', n=6, caps=(False, False))
    for k in range(4):
        a = math.radians(45 + 90 * k); cx, cz = lx + math.cos(a) * .095 * K, lz + math.sin(a) * .095 * K
        cage.tube([(O(cx, top - .08 * K, cz), .012, .012), (O(cx * .7 + lx * .3, top - .28 * K, cz * .7 + lz * .3), .012, .012)], 'bar', n=3, caps=(False, False))
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'hull':   # a riveted plate: rivets round the edge, one seam across with its own row
                c.frame(m=.62, hi=1.12)
                for i in range(1, 12):
                    x = i / 12
                    for y in (.05, .95): c.dot(x, y, 1.3, .62, hi=1.4)
                for j in range(1, 9):
                    y = j / 9
                    for x in (.04, .96): c.dot(x, y, 1.3, .62, hi=1.4)
                c.hline(.5, .7, hi=1.1)
                for i in range(1, 12): c.dot(i / 12, .54, 1.1, .7, hi=1.3)
            elif part == 'rib':
                c.grad(1.1, .85)
                for i in range(1, 16): c.dot(c.fu, i / 16, 1.0, .65, hi=1.4)
            elif part == 'pipe': c.gradx(1.05, .9)
            elif part == 'band': c.grad(1.1, .85)
            elif part == 'cage': c.grad(1.05, .85)
            elif part == 'glow_lamp': c.grad(1.15, .9)


prop('submarine_control_room_shell', build, paint, tex=(256, 128), budget=(200, 520),
     describe='submarine control room shell: riveted steel hull with an arched section (straight walls, low curved ceiling), three arched ribs, a bundle of pipes along the upper left and two along the upper right with clamp bands, two vertical pipes on the back, a caged lamp hanging from the crown',
     tags=['submarine', 'hull', 'room', 'shell', 'pipes', 'ribs', 'steel', 'rivet', 'lamp', 'ceiling', 'industrial'], mount='floor')
