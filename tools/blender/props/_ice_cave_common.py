# Shared helpers for the "ice cave" room pieces (ice_cave_shell, ice_cave_throne, ice_cave_desk).
# Same grey pipeline as _room_common (one file per prop, Blender builds, system Python paints with --paint).
#   * O(x, y, z) from _forest_room: a point in Ore room coordinates (x right, y up, z toward the camera)
#   * facets(): triangles between two rings, each dropped at random into one of four panels (<name>0..3) that are
#     painted at different brightness, so the surface reads as cut ice facets (the kit welds verts, so the engine's
#     own lighting is smooth; the facet tones are painted, the PS1 way)
import sys, os, math, random
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # noqa  (O, jring, placement, prop, RC ...)

LEVELS = (.6, .8, 1.0, 1.24)   # brightness of the four facet panels


def made_for(name, what='ice cave streaming room'):
    p = os.path.join(RC.PROJ, 'assets', 'props', name, name + '.json')
    if os.path.exists(p) and '--paint' not in sys.argv and RC.IN_BLENDER:
        d = json.load(open(p)); d['made_for'] = what; json.dump(d, open(p, 'w'), indent=1)


if RC.IN_BLENDER:
    from mathutils import Vector

    def facets(pt, A, B, name, rnd, skip=(), out=None, closed=True):
        """Join ring A to ring B (same corner count) with triangles; column i joins corners i and i+1.
        out(centre) -> a direction into the room (for the painted light only)."""
        n = len(A); last = n if closed else n - 1
        for i in range(last):
            if i in skip: continue
            i2 = (i + 1) % n
            for tri in ((A[i], A[i2], B[i2]), (A[i], B[i2], B[i])):
                c = sum((Vector(q) for q in tri), Vector()) / 3
                pt.poly(tri, '%s%d' % (name, rnd.randrange(4)), out=out(c) if out else None)


def paint_ice(T, part, base=1.0, cracks=True, seed=1):
    """Grey ice on every panel of `part`: cloudy noise, a few bright crack lines, the panel's facet level."""
    np = T.np
    for name in T.parts.get(part, {}):
        c = T(part, name); k = int(name[-1]) if name[-1].isdigit() else 2
        h = sum(map(ord, name)) + seed
        c.a[...] = RC._noise(c.w, c.h, max(2, c.w // 5), max(2, c.h // 5), h, .07) * RC._noise(c.w, c.h, max(2, c.w // 2), max(2, c.h // 2), h + 3, .05) * LEVELS[k] * base
        if cracks:
            r = np.random.RandomState(h)
            for _ in range(3):
                x0, y0 = r.rand(), r.rand(); c.line(x0, y0, min(max(x0 + r.uniform(-.4, .4), 0), 1), min(max(y0 + r.uniform(-.4, .4), 0), 1), 1.12)
        c.grad(1.05, .94)
