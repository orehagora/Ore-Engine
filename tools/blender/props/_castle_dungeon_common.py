# Shared pieces for the "castle dungeon" room props (Dec 2026): an outline extruded into a slab, square iron bars,
# crossed-plate chain links and the room's own heraldic emblem (an eagle displayed, drawn here; no existing crest).
# Front = -Y, up = +Z (Blender). Builds on _room_common / _forest_rough.
import sys, os, math
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *  # noqa

# The emblem: an eagle displayed, as convex pieces (x right, z up, about -1..1 wide, -.65..1 tall).
EAGLE_R = [  # right half pieces; the left half is mirrored
    [(.14, .56), (.5, .86), (.96, .92), (.86, .56), (.2, .32)],          # wing
    [(.22, .34), (.86, .56), (.92, .4), (.28, .2)],                       # feather row 1
    [(.26, .2), (.9, .38), (.78, .22), (.24, .08)],                       # feather row 2
    [(.1, -.08), (.2, -.1), (.4, -.3), (.3, -.38)],                       # leg + talon
]
EAGLE_C = [
    [(-.1, .62), (.1, .62), (.13, .8), (0, .92), (-.12, .8)],             # head
    [(.1, .8), (.26, .75), (.1, .69)],                                    # beak (to the viewer's right)
    [(-.19, .62), (.19, .62), (.23, .12), (.12, -.24), (-.12, -.24), (-.23, .12)],  # body
    [(-.12, -.2), (.12, -.2), (.3, -.64), (-.3, -.64)],                   # tail
]


def eagle_pieces():
    out = [list(p) for p in EAGLE_C]
    for p in EAGLE_R:
        out.append(list(p)); out.append([(-x, z) for x, z in reversed(p)])
    return out


if IN_BLENDER:
    def slab(pt, outline, y0, y1, name, at=(0, 0), caps=(True, True), **hints):
        """A convex 2D outline (x, z) extruded from y0 (front) to y1 (back)."""
        ax, az = at
        f = [Vector((ax + x, y0, az + z)) for x, z in outline]; b = [Vector((ax + x, y1, az + z)) for x, z in outline]
        pt.loft([f, b], name, caps=caps, **hints); return pt

    def emblem(pt, cx, cz, size, y, name='emblem'):
        """The eagle as flat front-facing pieces at depth y (proud of whatever is behind it)."""
        for p in eagle_pieces():
            pt.poly([Vector((cx + x * size, y, cz + z * size)) for x, z in p], name, out=(0, -1, 0))
        return pt

    def bar(pt, a, b, hw, name, caps=(True, True), **hints):
        """A square iron bar from a to b, half width hw."""
        pt.tube([(a, hw, hw), (b, hw, hw)], name, n=4, rect=True, caps=caps, **hints); return pt

    def arch(st, A, S, ring_w=.22, n=7, proud=.06, deep=.3, quoins=3):
        """A round stone arch in a wall whose face is y = 0: opening half width A, springing at height S, n wedge
        stones (the middle one a proud keystone) of radial width ring_w running back through the wall to y = deep,
        jamb blocks of alternating width below, and flat spandrels filling the square corners up to the arch's
        outer top (so the wall boxes only need a rectangular hole of half width A + ring_w, height S + A + ring_w)."""
        Ro = A + ring_w
        for k in range(n):
            a0, a1 = math.pi * k / n, math.pi * (k + 1) / n; key = k == n // 2
            ro = Ro + (.05 if key else 0); y0 = -proud - (.025 if key else 0)
            def P(a, r, y): return Vector((math.cos(a) * r, y, S + math.sin(a) * r))
            f = [P(a0, A, y0), P(a1, A, y0), P(a1, ro, y0), P(a0, ro, y0)]; b = [Vector((q.x, deep, q.z)) for q in f]
            st.loft([f, b], 'voussoir', caps=(True, False), skip=(1, 3))   # radial joints are hidden by the neighbours
        hgt = S / quoins
        for s in (-1, 1):
            for k in range(quoins):
                wq = ring_w * (1.0 if k % 2 == 0 else .7)
                x0, x1 = s * A, s * (A + wq); z0, z1 = k * hgt, (k + 1) * hgt
                lo, hi = (min(x0, x1), -proud * .7, z0), (max(x0, x1), deep, z1)
                st.box(lo, hi, 'jamb', faces='lfr')
            st.poly([Vector((s * A, .002, 0)), Vector((s * Ro, .002, 0)), Vector((s * Ro, .002, S)), Vector((s * A, .002, S))], 'jambface', out=(0, -1, 0))
        sp = []   # spandrels: triangles from each top corner to the outer arc, in the wall plane
        for s in (-1, 1):
            corner = Vector((s * Ro, 0, S + Ro)); m = 8
            for k in range(m):
                a0, a1 = (math.pi / 2) * k / m, (math.pi / 2) * (k + 1) / m
                p0 = Vector((s * math.cos(a0) * Ro, 0, S + math.sin(a0) * Ro)); p1 = Vector((s * math.cos(a1) * Ro, 0, S + math.sin(a1) * Ro))
                tri = [corner, p0, p1]
                st.poly(tri, 'spandrel', uvs=[((q.x + Ro) / (2 * Ro), (q.z - S) / Ro) for q in tri], out=(0, -1, 0))
        return st

    def chain(pt, top, bottom, link=.09, w=.028, name='chain', bend=None):
        """Crossed flat plates a quarter turn apart (2 triangles each) from top down to bottom. bend(f): sideways
        offset Vector at fraction f (sagging loops)."""
        top, bottom = Vector(top), Vector(bottom); L = (bottom - top).length; n = max(2, int(L / link))
        for k in range(n):
            f0, f1 = k / n, (k + 1) / n
            p0 = top.lerp(bottom, f0) + (bend(f0) if bend else Vector()); p1 = top.lerp(bottom, f1) + (bend(f1) if bend else Vector())
            d = (p1 - p0).normalized(); side = Vector((1, 0, 0)) if k % 2 == 0 else Vector((0, 1, 0))
            side = (side - d * side.dot(d)).normalized() * w
            pt.poly([p0 - side, p0 + side, p1 + side, p1 - side], name)
        return pt
