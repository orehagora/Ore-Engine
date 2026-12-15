# Submarine watertight door on the back bulkhead: a thick raised frame with rounded corners standing out from the wall,
# the door leaf set a little back inside it, two heavy hinges on the right, two latch dogs on the left and a spoked
# hand wheel on a hub in the middle. Drawn in Ore room coordinates through O() (wall face at z = -2.75); stand it at
# the printed PLACE point.
#   blender -b --factory-startup --python tools\blender\props\submarine_control_room_hatch.py
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop

CX, ZW = 1.84, -2.75


def outline(hw, y0, y1, r, z):
    """Rounded rectangle, 12 corners (three per corner), anticlockwise from the bottom right, as Ore points."""
    pts = []
    for cx, cy, a0 in ((hw - r, y0 + r, -90), (hw - r, y1 - r, 0), (-hw + r, y1 - r, 90), (-hw + r, y0 + r, 180)):
        for k in range(3):
            a = math.radians(a0 + 45 * k); pts.append(O(CX + cx + r * math.cos(a), cy + r * math.sin(a), z))
    return pts


def ring(pt, outer, inner, name, out):
    n = len(outer)
    for i in range(n):
        j = (i + 1) % n; pt.poly([outer[i], outer[j], inner[j], inner[i]], name, uvs=[(i / n, 1), ((i + 1) / n, 1), ((i + 1) / n, 0), (i / n, 0)], out=out)


def build(R):
    st = R.part('metal', '#7a7e74'); wh = R.part('wheel', '#8a2a20')
    zf, zl = ZW + .09, ZW + .05
    fo, fi = outline(.7, .04, 1.8, .3, zf), outline(.56, .18, 1.66, .2, zf)
    ring(st, fo, fi, 'frame', O(0, 0, 1))                                     # frame face
    ring(st, outline(.7, .04, 1.8, .3, ZW), fo, 'frame_side', O(0, 0, 1))     # out to the wall
    ring(st, fi, outline(.56, .18, 1.66, .2, zl), 'frame_in', O(0, 0, 1))      # down to the leaf
    st.poly(outline(.56, .18, 1.66, .2, zl), 'leaf', out=O(0, 0, 1))
    # hinges on the right, latch dogs on the left
    for y in (.45, 1.38):
        st.box(O(CX + .5, y - .09, zf + .05), O(CX + .78, y + .09, zf - .02), 'hinge', faces='lfrbtu')
        st.box(O(CX - .76, y - .05, zf + .04), O(CX - .5, y + .05, zf - .02), 'dog', faces='lfrtu')
    # hand wheel: hub on a shaft, flat rim, three spokes across
    wy, wz, r0, r1 = .92, zl + .1, .2, .25
    wh.tube([(O(CX, wy, zl), .035, .035), (O(CX, wy, wz + .015), .035, .035)], 'hub', n=6, caps=(False, True))
    n = 8; out_ = [O(CX + r1 * math.cos(2 * math.pi * k / n), wy + r1 * math.sin(2 * math.pi * k / n), wz) for k in range(n)]
    in_ = [O(CX + r0 * math.cos(2 * math.pi * k / n), wy + r0 * math.sin(2 * math.pi * k / n), wz) for k in range(n)]
    ring(wh, out_, in_, 'rim', O(0, 0, 1))
    ring(wh, [O(CX + r1 * math.cos(2 * math.pi * k / n), wy + r1 * math.sin(2 * math.pi * k / n), wz - .035) for k in range(n)], out_, 'rim_side', O(0, 0, 1))
    for k in range(3):
        a = math.pi * k / 3 + math.pi / 6; dx, dy = math.cos(a), math.sin(a); px, py = -dy * .018, dx * .018
        wh.quad([O(CX - dx * r0 + px, wy - dy * r0 + py, wz - .005), O(CX - dx * r0 - px, wy - dy * r0 - py, wz - .005),
                 O(CX + dx * r0 - px, wy + dy * r0 - py, wz - .005), O(CX + dx * r0 + px, wy + dy * r0 + py, wz - .005)], 'spoke', out=O(0, 0, 1))
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'metal':
                if name == 'frame':   # a rivet row round the frame
                    for i in range(24): c.dot((i + .5) / 24, .5, 1.3, .55, hi=1.5)
                elif name == 'leaf':
                    c.frame(.04, .04, .96, .96, m=.7, hi=1.1)
                    for x in (.1, .9):
                        for j in range(6): c.dot(x, .1 + j * .16, 1.2, .6, hi=1.4)
                elif name == 'frame_in': c.mul(.72)
                else: c.grad(1.1, .85)
            else: c.grad(1.12, .82)


prop('submarine_control_room_hatch', build, paint, tex=(128, 128), budget=(80, 240),
     describe='watertight bulkhead door: thick raised frame with rounded corners, the leaf set back inside it, two heavy hinges on one side, two latch dogs on the other, a spoked hand wheel on a hub in the middle',
     tags=['door', 'hatch', 'watertight', 'bulkhead', 'wheel', 'submarine', 'steel', 'rivet', 'wall'], mount='wall')
