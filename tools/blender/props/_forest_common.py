# Shared pieces for the forest treehouse room props (Dec 2026): hewn planks, uneven log sections, folded ivy leaves,
# spotted toadstools and crystal prisms, all lofted from contours written here (no ready-made shapes).
# Builds on _room_common.py (Room parts, loft, poly, panels painter). Front = -Y, up = +Z.
import sys, os, math, random, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *

if IN_BLENDER:
    from _room_common import _frame

    def ucontour(c, rx, ry, n, rnd, jit=.15, t=(0, 0, 1), phase=.5, face=None):
        """An uneven contour of n corners round c, square to t: every corner pushed in or out a little."""
        c = Vector(c); return [c + (q - c) * (1 + rnd.uniform(-jit, jit)) for q in ring(c, rx, ry, n, t, 1.0, phase, face)]

    def hewn(pt, a, b, hw, hd, name, rnd, segs=2, jit=.012, face=(0, 0, 1), caps=(True, True), **hints):
        """A rough-hewn beam or plank from a to b: 4-corner sections of half width hw (sideways) and half depth hd
        (towards `face`), every corner nudged by up to `jit` metres so it never reads as a machined box."""
        a, b = Vector(a), Vector(b); t = b - a; rings = []
        for k in range(segs + 1):
            c = a + t * (k / segs); side, f = _frame(t, face)
            rings.append([c + side * (sx * hw + rnd.uniform(-jit, jit)) + f * (sy * hd + rnd.uniform(-jit, jit) * .6)
                          for sx, sy in ((-1, -1), (-1, 1), (1, 1), (1, -1))])
        pt.loft(rings, name, caps=caps, **hints); return pt

    def leaf(pt, base, d, L, W, name, lift=.25, fold=.22, tip_drop=0.0, face=None):
        """A pointed ivy/maple leaf from base along d: two convex halves folded up along the vein (reads as a leaf
        from any side, never a flat card). lift: how much the blade rises along +Z per unit length. face: the way
        the blade looks (a leaf lying on bark faces out of the bark); default: up."""
        base = Vector(base); d = Vector(d).normalized(); up = Vector((0, 0, 1)) if face is None else Vector(face).normalized()
        side = d.cross(up); side = side.normalized() if side.length > 1e-6 else Vector((1, 0, 0))
        nrm = side.cross(d).normalized(); up = Vector((0, 0, 1))
        def P(u, w, h=0.0): return base + d * (u * L) + side * (w * W) + nrm * (h * W) + up * (lift * u * L - tip_drop * u * u * L)
        vein = [P(0, 0), P(.55, 0, fold * .4), P(1, 0, -.1)]
        for s in (-1, 1):
            edge = [P(.18, s * .55, -fold), P(.45, s * .5, -fold * .6), P(.75, s * .3, -fold * .3)]
            pts = [vein[0]] + edge + [vein[2], vein[1]]
            pt.poly(pts if s < 0 else pts[::-1], name)
        return pt

    def toadstool(stem, cap, spots, base, h, r, rnd, lean=(0, 0), n=8, name='ts'):
        """A red spotted toadstool: a swelling stem up to a domed cap (rings at even angles) with a pale underside
        and raised spots 1.2 cm proud of the dome."""
        base = Vector(base); top = base + Vector((lean[0], lean[1], h)); sr = r * .32
        st = []
        for k, (f, rr) in enumerate(((0, 1.25), (.3, .95), (.75, .85), (1.0, .9))):
            c = base.lerp(top, f); st.append(ucontour(c, sr * rr, sr * rr, 6, rnd, .08))
        stem.loft(st, name + '_stem', caps=(False, False))
        zc = top.z - r * .18; rings = []; angs = (-12, 10, 38, 64)
        for a in angs:
            k = math.radians(a); rings.append(ucontour(Vector((top.x, top.y, zc + r * .62 * math.sin(k))), r * math.cos(k), r * math.cos(k), n, rnd, .04))
        rings.append([Vector((top.x, top.y, zc + r * .62))])
        cap.loft(rings, name + '_cap', caps=(False, False))
        stem.poly(rings[0], name + '_gill', out=(0, 0, -1))  # pale underside
        for k in range(5 if r > .1 else 3):
            a = 2 * math.pi * (k + rnd.uniform(-.2, .2)) / (5 if r > .1 else 3) + .3; e = math.radians(rnd.uniform(30, 58))
            cn = Vector((math.cos(a) * math.cos(e), math.sin(a) * math.cos(e), math.sin(e) * .62)).normalized()
            c = Vector((top.x, top.y, zc)) + Vector((r * math.cos(e) * math.cos(a), r * math.cos(e) * math.sin(a), r * .62 * math.sin(e))) + cn * .012
            spots.poly(ucontour(c, r * .26, r * .26, 5, rnd, .2, t=cn), name + '_spot', out=cn)
        return top

    def prism(pt, base, d, r, L, rnd, name, n=6):
        """A crystal: an uneven n-sided prism from base along d, closed by a faceted point."""
        base = Vector(base); d = Vector(d).normalized()
        r0 = ucontour(base - d * .03, r, r, n, rnd, .18, t=d); r1 = [q + d * (L * .72) for q in r0]
        r1 = [base + d * (L * .72) + ((q - base - d * (L * .72)) * .92) for q in r1]
        pt.loft([r0, r1, [base + d * L]], name, caps=(False, False)); return pt
